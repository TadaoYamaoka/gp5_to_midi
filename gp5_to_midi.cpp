// Simple GP5 -> MIDI converter using the Kaitai-generated parser.

#include "guitar_pro_5.h"
#include "kaitai/kaitaistream.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

constexpr uint16_t kDivision = 960; // matches alphaTab MidiUtils.QuarterTime
constexpr double kNoteVibratoSlightAmplitude = 0.5;   // alphaTab default
constexpr uint32_t kNoteVibratoSlightLength = 360;    // alphaTab default
constexpr double kBeatVibratoSlightAmplitude = 2.0;   // alphaTab default
constexpr uint32_t kBeatVibratoSlightLength = 480;    // alphaTab default
constexpr uint32_t kVibratoResolution = 16;
constexpr double kPitchBendRangeSemitones = 16.0;
constexpr double kPitchValuePerSemitone = 8192.0 / kPitchBendRangeSemitones;
constexpr double kMinBreakpointsPerSemitone = 6.0;
constexpr double kMillisecondsPerBreakpoint = 150.0;
constexpr int kMaxBarOffsetForSameLineSearch = 3;

struct MidiEvent {
    uint32_t tick = 0;
    int order = 0;
    std::vector<uint8_t> data;
};

struct BendPoint {
    int offset = 0; // 0..60
    int value = 0;  // 1/4 tone steps
};

struct NoteEffectFlags {
    uint8_t flags = 0;
    uint8_t flags2 = 0;
    bool has_flags2 = false;
};

struct BeatEffectFlags {
    uint8_t flags = 0;
    uint8_t flags2 = 0;
    bool has_flags2 = false;
};

BeatEffectFlags get_beat_effect_flags(guitar_pro_5_t::beat_t* beat);
NoteEffectFlags get_note_effect_flags(guitar_pro_5_t::note_t* note);
std::vector<BendPoint> build_bend_points(guitar_pro_5_t::bend_effect_t* bend);
uint32_t compute_beat_ticks(guitar_pro_5_t::beat_t* beat);
guitar_pro_5_t::note_t* get_note_for_string(guitar_pro_5_t::beat_t* beat, size_t string_index);
uint32_t apply_tuplet(uint32_t ticks, uint32_t numerator);
uint32_t apply_dots(uint32_t ticks, bool dotted);

struct NoteDurationInfo {
    uint32_t note_only = 0;
    bool is_dead = false;
    bool is_palm_mute = false;
    bool is_staccato = false;
};

struct GraceInfo {
    uint32_t count = 0;
    bool on_beat = false;
};

struct VoiceTiming {
    std::vector<uint32_t> base_ticks;
    std::vector<uint32_t> play_ticks;
    std::vector<uint32_t> pre_triplet_ticks;
    std::vector<uint32_t> base_start_ticks;
    std::vector<uint32_t> play_start_ticks;
    std::vector<uint32_t> pre_triplet_start_ticks;
    std::vector<uint32_t> grace_total;
    std::vector<uint32_t> grace_count;
    uint32_t total_base_ticks = 0;
};

struct MasterBarInfo {
    bool repeat_start = false;
    int repeat_count = 0;
    int alternate_endings = 0;
};

struct RepeatGroupInfo {
    int opening = -1;
    std::vector<int> closings;
    bool is_closed = false;
};

struct TempoChange {
    uint32_t offset = 0;
    uint32_t bpm = 0;
    int order = 0;
};

struct TempoEventAbs {
    uint32_t tick = 0;
    uint32_t bpm = 0;
    int order = 0;
};

struct BarTiming {
    uint32_t start_tick = 0;
    uint32_t duration = 0;
};

uint64_t make_legato_key(size_t track_index, size_t voice_index, uint32_t voice_tick, size_t string_index) {
    return (static_cast<uint64_t>(track_index) << 48) |
           ((static_cast<uint64_t>(voice_index) & 0x0f) << 44) |
           (static_cast<uint64_t>(voice_tick) << 8) |
           (static_cast<uint64_t>(string_index) & 0xff);
}

std::vector<std::unique_ptr<guitar_pro_5_t::beat_t>>* get_beats_for_playback(
    const std::vector<int>& playback_order,
    size_t playback_index,
    size_t track_index,
    size_t voice_index,
    const std::vector<std::unique_ptr<guitar_pro_5_t::bar_set_t>>* bar_sets,
    const std::vector<std::unique_ptr<guitar_pro_5_t::track_t>>* tracks
) {
    if (!bar_sets || !tracks) return nullptr;
    if (playback_index >= playback_order.size()) return nullptr;
    const int bar_id = playback_order[playback_index];
    if (bar_id < 0 || static_cast<size_t>(bar_id) >= bar_sets->size()) return nullptr;
    auto* bar_set = bar_sets->at(static_cast<size_t>(bar_id)).get();
    if (!bar_set) return nullptr;
    if (track_index >= bar_set->tracks()->size()) return nullptr;
    auto* bar_track = bar_set->tracks()->at(track_index).get();
    if (!bar_track) return nullptr;
    auto* voices = bar_track->voices();
    if (!voices || voice_index >= voices->size()) return nullptr;
    auto* voice = voices->at(voice_index).get();
    if (!voice || voice->_is_null_beats()) return nullptr;
    return voice->beats();
}

std::vector<std::unique_ptr<guitar_pro_5_t::beat_t>>* get_beats_for_bar_index(
    size_t bar_index,
    size_t track_index,
    size_t voice_index,
    const std::vector<std::unique_ptr<guitar_pro_5_t::bar_set_t>>* bar_sets
) {
    if (!bar_sets) return nullptr;
    if (bar_index >= bar_sets->size()) return nullptr;
    auto* bar_set = bar_sets->at(bar_index).get();
    if (!bar_set) return nullptr;
    auto* bar_tracks = bar_set->tracks();
    if (!bar_tracks || track_index >= bar_tracks->size()) return nullptr;
    auto* bar_track = bar_tracks->at(track_index).get();
    if (!bar_track) return nullptr;
    auto* voices = bar_track->voices();
    if (!voices || voice_index >= voices->size()) return nullptr;
    auto* voice = voices->at(voice_index).get();
    if (!voice || voice->_is_null_beats()) return nullptr;
    return voice->beats();
}

bool get_next_beat_in_playback(
    const std::vector<int>& playback_order,
    size_t& playback_index,
    size_t& beat_index,
    size_t track_index,
    size_t voice_index,
    const std::vector<std::unique_ptr<guitar_pro_5_t::bar_set_t>>* bar_sets,
    const std::vector<std::unique_ptr<guitar_pro_5_t::track_t>>* tracks,
    guitar_pro_5_t::beat_t*& out_beat
) {
    size_t pi = playback_index;
    size_t bi = beat_index;
    while (true) {
        auto* beats = get_beats_for_playback(playback_order, pi, track_index, voice_index, bar_sets, tracks);
        if (!beats || beats->empty()) {
            if (pi + 1 >= playback_order.size()) return false;
            pi++;
            bi = 0;
            continue;
        }
        if (bi + 1 < beats->size()) {
            bi++;
        } else {
            if (pi + 1 >= playback_order.size()) return false;
            pi++;
            bi = 0;
            continue;
        }
        beats = get_beats_for_playback(playback_order, pi, track_index, voice_index, bar_sets, tracks);
        if (!beats || beats->empty() || bi >= beats->size()) {
            continue;
        }
        out_beat = beats->at(bi).get();
        if (!out_beat) {
            continue;
        }
        playback_index = pi;
        beat_index = bi;
        return true;
    }
}

bool get_prev_beat_in_playback(
    const std::vector<int>& playback_order,
    size_t& playback_index,
    size_t& beat_index,
    size_t track_index,
    size_t voice_index,
    const std::vector<std::unique_ptr<guitar_pro_5_t::bar_set_t>>* bar_sets,
    const std::vector<std::unique_ptr<guitar_pro_5_t::track_t>>* tracks,
    guitar_pro_5_t::beat_t*& out_beat
) {
    size_t pi = playback_index;
    size_t bi = beat_index;
    while (true) {
        auto* beats = get_beats_for_playback(playback_order, pi, track_index, voice_index, bar_sets, tracks);
        if (!beats || beats->empty()) {
            if (pi == 0) return false;
            pi--;
            bi = 0;
            continue;
        }
        if (bi > 0 && bi <= beats->size() - 1) {
            bi--;
        } else {
            if (pi == 0) return false;
            pi--;
            while (true) {
                auto* prev_beats = get_beats_for_playback(playback_order, pi, track_index, voice_index, bar_sets, tracks);
                if (prev_beats && !prev_beats->empty()) {
                    bi = prev_beats->size() - 1;
                    break;
                }
                if (pi == 0) return false;
                pi--;
            }
        }
        beats = get_beats_for_playback(playback_order, pi, track_index, voice_index, bar_sets, tracks);
        if (!beats || beats->empty() || bi >= beats->size()) {
            if (pi == 0) return false;
            continue;
        }
        out_beat = beats->at(bi).get();
        if (!out_beat) {
            if (pi == 0) return false;
            continue;
        }
        playback_index = pi;
        beat_index = bi;
        return true;
    }
}

GraceInfo get_grace_info(guitar_pro_5_t::beat_t* beat, int version_number) {
    GraceInfo info;
    if (!beat) return info;
    guitar_pro_5_t::note_t* note_ptrs[7] = {
        beat->note_0(), beat->note_1(), beat->note_2(),
        beat->note_3(), beat->note_4(), beat->note_5(),
        beat->note_6()
    };
    for (auto* note : note_ptrs) {
        if (!note || note->_is_null_effects()) continue;
        auto* effects = note->effects();
        if (!effects || effects->_is_null_grace()) continue;
        auto* grace = effects->grace();
        if (!grace) continue;
        info.count++;
        if (version_number >= 500 && !grace->_is_null_flags_gp5()) {
            if ((grace->flags_gp5() & 0x02) != 0) {
                info.on_beat = true;
            }
        }
    }
    return info;
}

uint32_t grace_note_ticks_for_count(uint32_t count) {
    if (count == 0) return 0;
    // alphaTab GP3-5 importer sets grace beat duration to 32nd, Beat.updateDurations
    // converts that to 128th playback for grace beats.
    // alphaTab Beat.finish sets grace beat duration based on number of grace notes:
    // 1 -> 8th, 2 -> 16th, 3+ -> 32nd, then Beat.updateDurations maps to playback
    // 32nd/64th/128th respectively.
    if (count == 1) return std::max<uint32_t>(1, kDivision / 8);  // 32nd playback
    if (count == 2) return std::max<uint32_t>(1, kDivision / 16); // 64th playback
    return std::max<uint32_t>(1, kDivision / 32);                // 128th playback
}

void apply_triplet_feel(uint8_t triplet_feel, std::vector<uint32_t>& start_ticks, std::vector<uint32_t>& play_ticks) {
    if (play_ticks.size() < 2) return;
    uint32_t interval = 0;
    uint32_t first_duration = 0;
    uint32_t second_duration = 0;
    switch (triplet_feel) {
        case 2: // Triplet 8th
            interval = kDivision / 2;
            first_duration = apply_tuplet(kDivision, 3);
            second_duration = apply_tuplet(kDivision / 2, 3);
            break;
        case 1: // Triplet 16th
            interval = kDivision / 4;
            first_duration = apply_tuplet(kDivision / 2, 3);
            second_duration = apply_tuplet(kDivision / 4, 3);
            break;
        case 3: // Dotted 8th
            interval = kDivision / 2;
            first_duration = apply_dots(kDivision / 2, true);
            second_duration = kDivision / 4;
            break;
        case 4: // Dotted 16th
            interval = kDivision / 4;
            first_duration = apply_dots(kDivision / 4, true);
            second_duration = kDivision / 8;
            break;
        case 5: // Scottish 8th
            interval = kDivision / 2;
            first_duration = kDivision / 4;
            second_duration = apply_dots(kDivision / 2, true);
            break;
        case 6: // Scottish 16th
            interval = kDivision / 4;
            first_duration = kDivision / 8;
            second_duration = apply_dots(kDivision / 4, true);
            break;
        default:
            return;
    }

    for (size_t i = 0; i + 1 < play_ticks.size(); ++i) {
        if (play_ticks[i] != interval) continue;
        if (play_ticks[i + 1] != interval) continue;
        if (interval == 0) continue;
        if ((start_ticks[i] % interval) != 0) continue;
        int64_t offset = static_cast<int64_t>(interval) - static_cast<int64_t>(first_duration);
        int64_t new_start = static_cast<int64_t>(start_ticks[i + 1]) - offset;
        if (new_start < 0) new_start = 0;
        start_ticks[i + 1] = static_cast<uint32_t>(new_start);
        play_ticks[i] = first_duration;
        play_ticks[i + 1] = second_duration;
        i++;
    }
}

VoiceTiming compute_voice_timing(
    std::vector<std::unique_ptr<guitar_pro_5_t::beat_t>>* beats,
    uint32_t bar_start_tick,
    uint8_t triplet_feel,
    int version_number
) {
    VoiceTiming timing;
    if (!beats) return timing;
    const size_t count = beats->size();
    timing.base_ticks.resize(count);
    timing.play_ticks.resize(count);
    timing.pre_triplet_ticks.resize(count);
    timing.base_start_ticks.resize(count);
    timing.play_start_ticks.resize(count);
    timing.pre_triplet_start_ticks.resize(count);
    timing.grace_total.resize(count);
    timing.grace_count.resize(count);

    std::vector<uint32_t> on_beat_offset(count, 0);

    for (size_t i = 0; i < count; ++i) {
        auto* beat = beats->at(i).get();
        const uint32_t base = compute_beat_ticks(beat);
        timing.base_ticks[i] = base;
        timing.play_ticks[i] = base;
        const GraceInfo grace = get_grace_info(beat, version_number);
        timing.grace_count[i] = grace.count;
        if (grace.count > 0) {
            const uint32_t grace_note_ticks = grace_note_ticks_for_count(grace.count);
            const uint32_t total = grace.count * grace_note_ticks;
            timing.grace_total[i] = total;
            if (grace.on_beat) {
                on_beat_offset[i] = total;
                timing.play_ticks[i] = (base > total) ? (base - total) : 1;
            } else if (i > 0) {
                timing.play_ticks[i - 1] =
                    (timing.play_ticks[i - 1] > total) ? (timing.play_ticks[i - 1] - total) : 1;
            }
        }
    }

    uint32_t acc_tick = bar_start_tick;
    for (size_t i = 0; i < count; ++i) {
        timing.base_start_ticks[i] = acc_tick;
        timing.play_start_ticks[i] = timing.base_start_ticks[i] + on_beat_offset[i];
        // Advance by the grid duration so grace stealing doesn't shift later beats.
        acc_tick += timing.base_ticks[i];
    }
    timing.total_base_ticks = acc_tick - bar_start_tick;

    timing.pre_triplet_ticks = timing.play_ticks;
    timing.pre_triplet_start_ticks = timing.play_start_ticks;
    apply_triplet_feel(triplet_feel, timing.play_start_ticks, timing.play_ticks);
    return timing;
}

uint32_t tempo_at_tick(const std::vector<TempoEventAbs>& tempo_events, uint32_t tick, uint32_t default_tempo) {
    if (tempo_events.empty()) return default_tempo;
    size_t lo = 0;
    size_t hi = tempo_events.size();
    while (lo < hi) {
        const size_t mid = lo + (hi - lo) / 2;
        if (tempo_events[mid].tick <= tick) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo == 0) return default_tempo;
    return tempo_events[lo - 1].bpm;
}

uint32_t apply_tick_shift(int64_t tick, uint32_t shift) {
    int64_t shifted = tick + static_cast<int64_t>(shift);
    if (shifted < 0) {
        shifted = 0;
    }
    if (shifted > static_cast<int64_t>(std::numeric_limits<uint32_t>::max())) {
        shifted = static_cast<int64_t>(std::numeric_limits<uint32_t>::max());
    }
    return static_cast<uint32_t>(shifted);
}

struct SlideTargetInfo {
    bool found = false;
    int pitch = -1;
    uint32_t offset_ticks = 0;
    uint32_t start_tick = 0;
    uint32_t base_start_tick = 0;
    size_t playback_index = 0;
    size_t beat_index = 0;
    guitar_pro_5_t::note_t* note = nullptr;
    uint32_t beat_ticks = 0;
};

SlideTargetInfo find_slide_target_in_playback(
    const std::vector<int>& playback_order,
    size_t start_playback_index,
    size_t track_index,
    size_t voice_index,
    size_t start_beat_index,
    size_t string_index,
    uint32_t origin_start_tick,
    const std::vector<std::unique_ptr<guitar_pro_5_t::bar_set_t>>* bar_sets,
    const std::vector<std::unique_ptr<guitar_pro_5_t::track_t>>* tracks,
    const std::vector<uint8_t>& bar_triplet_feel,
    const std::vector<BarTiming>& playback_bar_timings,
    int version_number,
    const std::vector<int32_t>& tuning,
    int capo,
    bool is_percussion
) {
    SlideTargetInfo info;
    size_t pi = start_playback_index;
    size_t bi = start_beat_index;
    VoiceTiming timing;
    size_t timing_pi = static_cast<size_t>(-1);
    int current_bar_id =
        (start_playback_index < playback_order.size()) ? playback_order[start_playback_index] : -1;

    while (true) {
        size_t next_pi = pi;
        size_t next_bi = bi + 1;
        guitar_pro_5_t::beat_t* beat = nullptr;
        uint32_t beat_ticks = 0;
        uint32_t beat_start_tick = 0;
        uint32_t beat_start_tick_base = 0;

        while (true) {
            if (next_pi >= playback_order.size()) {
                return info;
            }
            auto* beats = get_beats_for_playback(playback_order, next_pi, track_index, voice_index, bar_sets, tracks);
            if (!beats || beats->empty()) {
                next_pi++;
                next_bi = 0;
                continue;
            }
            if (next_bi >= beats->size()) {
                next_pi++;
                next_bi = 0;
                continue;
            }
            if (timing_pi != next_pi) {
                const int bar_id = playback_order[next_pi];
                if (current_bar_id >= 0 && bar_id >= 0) {
                    if (bar_id != current_bar_id && bar_id != current_bar_id + 1) {
                        return info;
                    }
                    if (bar_id == current_bar_id + 1) {
                        current_bar_id = bar_id;
                    }
                }
                uint32_t bar_start_tick = 0;
                if (next_pi < playback_bar_timings.size()) {
                    bar_start_tick = playback_bar_timings[next_pi].start_tick;
                }
                uint8_t triplet_feel = 0;
                if (bar_id >= 0 && static_cast<size_t>(bar_id) < bar_triplet_feel.size()) {
                    triplet_feel = bar_triplet_feel[static_cast<size_t>(bar_id)];
                }
                timing = compute_voice_timing(beats, bar_start_tick, triplet_feel, version_number);
                timing_pi = next_pi;
            }
            beat = beats->at(next_bi).get();
            if (next_bi < timing.play_ticks.size() &&
                next_bi < timing.pre_triplet_ticks.size() &&
                next_bi < timing.pre_triplet_start_ticks.size()) {
                beat_ticks = timing.pre_triplet_ticks[next_bi];
                beat_start_tick = timing.play_start_ticks[next_bi];
                beat_start_tick_base = timing.pre_triplet_start_ticks[next_bi];
            } else {
                beat_ticks = compute_beat_ticks(beat);
                beat_start_tick = 0;
                beat_start_tick_base = 0;
            }
            break;
        }

        auto* note = get_note_for_string(beat, string_index);
        if (note && !note->_is_null_fret()) {
            const int fret = note->fret();
            if (fret >= 0) {
                int pitch = -1;
                if (is_percussion) {
                    pitch = fret;
                } else if (string_index < tuning.size()) {
                    pitch = static_cast<int>(tuning[string_index]) + capo + fret;
                }
                if (pitch >= 0) {
                    info.found = true;
                    info.pitch = pitch;
                    info.start_tick = beat_start_tick;
                    info.base_start_tick = beat_start_tick_base;
                    info.offset_ticks = (beat_start_tick > origin_start_tick)
                                            ? (beat_start_tick - origin_start_tick)
                                            : 0;
                    info.playback_index = next_pi;
                    info.beat_index = next_bi;
                    info.note = note;
                    info.beat_ticks = beat_ticks;
                    return info;
                }
            }
        }

        pi = next_pi;
        bi = next_bi;
    }
}
uint8_t clamp7bit(int value) {
    if (value < 0) return 0;
    if (value > 127) return 127;
    return static_cast<uint8_t>(value);
}

uint8_t to_channel_short_cc(int value) {
    int v = value * 8 - 1;
    if (v < -32768) v = -32768;
    if (v > 32767) v = 32767;
    const int out = std::max(v, -1) + 1;
    return clamp7bit(out);
}

uint8_t mix_table_value_to_cc(int value) {
    return to_channel_short_cc(value);
}

int map_percussion_articulation_to_midi(int articulation) {
    static const std::unordered_map<int, int> kPercussionMap = {
        {38, 38}, {37, 37}, {91, 38}, {42, 42}, {92, 46}, {46, 46}, {44, 44}, {35, 35},
        {36, 36}, {50, 50}, {48, 48}, {47, 47}, {45, 45}, {43, 43}, {93, 51}, {51, 51},
        {53, 53}, {94, 51}, {55, 55}, {95, 55}, {52, 52}, {96, 52}, {49, 49}, {97, 49},
        {57, 57}, {98, 57}, {99, 56}, {100, 56}, {56, 56}, {101, 56}, {102, 56}, {103, 56},
        {77, 77}, {76, 76}, {60, 60}, {104, 60}, {105, 60}, {61, 61}, {106, 61}, {107, 61},
        {66, 66}, {65, 65}, {68, 68}, {67, 67}, {64, 64}, {108, 64}, {109, 64}, {63, 63},
        {110, 63}, {62, 62}, {72, 72}, {71, 71}, {73, 73}, {74, 74}, {86, 86}, {87, 87},
        {54, 54}, {111, 54}, {112, 54}, {113, 54}, {79, 79}, {78, 78}, {58, 58}, {81, 81},
        {80, 80}, {114, 43}, {115, 49}, {116, 49}, {69, 69}, {117, 69}, {85, 85}, {75, 75},
        {70, 70}, {118, 70}, {119, 70}, {120, 70}, {82, 82}, {122, 82}, {84, 53}, {123, 53},
        {83, 53}, {124, 62}, {125, 62}, {39, 39}, {40, 40}, {31, 40}, {41, 41}, {59, 59},
        {126, 59}, {127, 59}, {29, 59}, {30, 49}, {33, 37}, {34, 38}
    };

    auto it = kPercussionMap.find(articulation);
    if (it != kPercussionMap.end()) {
        return it->second;
    }
    return articulation;
}

void write_u16_be(std::vector<uint8_t>& out, uint16_t value) {
    out.push_back(static_cast<uint8_t>((value >> 8) & 0xff));
    out.push_back(static_cast<uint8_t>(value & 0xff));
}

void write_u32_be(std::vector<uint8_t>& out, uint32_t value) {
    out.push_back(static_cast<uint8_t>((value >> 24) & 0xff));
    out.push_back(static_cast<uint8_t>((value >> 16) & 0xff));
    out.push_back(static_cast<uint8_t>((value >> 8) & 0xff));
    out.push_back(static_cast<uint8_t>(value & 0xff));
}

void write_var_len(std::vector<uint8_t>& out, uint32_t value) {
    uint8_t buffer[5];
    int count = 0;
    buffer[count++] = static_cast<uint8_t>(value & 0x7f);
    while ((value >>= 7) != 0) {
        buffer[count++] = static_cast<uint8_t>(0x80 | (value & 0x7f));
    }
    for (int i = count - 1; i >= 0; --i) {
        out.push_back(buffer[i]);
    }
}

uint32_t base_duration_ticks(int8_t duration_code) {
    switch (duration_code) {
        case -2: return kDivision * 4; // whole
        case -1: return kDivision * 2; // half
        case 0: return kDivision;      // quarter
        case 1: return kDivision / 2;  // eighth
        case 2: return kDivision / 4;  // sixteenth
        case 3: return kDivision / 8;  // 32nd
        case 4: return kDivision / 16; // 64th
        case 5: return kDivision / 32; // 128th
        default: return kDivision;
    }
}

uint32_t apply_dots(uint32_t ticks, bool dotted) {
    if (!dotted) return ticks;
    return ticks + (ticks / 2);
}

uint32_t apply_tuplet(uint32_t ticks, uint32_t numerator) {
    if (numerator == 0 || numerator == 1) {
        return ticks;
    }
    uint32_t denominator = 1;
    switch (numerator) {
        case 3: denominator = 2; break;
        case 5:
        case 6:
        case 7: denominator = 4; break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13: denominator = 8; break;
        case 2:
        case 4:
        case 8: denominator = numerator; break;
        default: denominator = 1; numerator = 1; break;
    }
    return static_cast<uint32_t>((static_cast<uint64_t>(ticks) * denominator) / numerator);
}

uint32_t compute_beat_ticks(guitar_pro_5_t::beat_t* beat) {
    if (!beat) return 0;
    uint32_t beat_ticks = base_duration_ticks(beat->duration());
    const bool dotted = (beat->flags() & 0x01) != 0;
    beat_ticks = apply_dots(beat_ticks, dotted);
    if (!beat->_is_null_tuplet_numerator()) {
        const uint32_t numerator = beat->tuplet_numerator();
        if (numerator != 2 && numerator != 4 && numerator != 8) {
            beat_ticks = apply_tuplet(beat_ticks, numerator);
        }
    }
    if (beat_ticks == 0) {
        beat_ticks = 1;
    }
    return beat_ticks;
}

uint32_t apply_static_duration_ms(uint32_t beat_ticks, uint32_t tempo_bpm, uint32_t duration_ms) {
    if (tempo_bpm == 0) {
        return 0;
    }
    uint32_t ticks = static_cast<uint32_t>((tempo_bpm * duration_ms) / 60);
    if (ticks == 0) {
        ticks = 1;
    }
    return std::min(beat_ticks, ticks);
}

double ticks_to_millis(double ticks, uint32_t tempo_bpm) {
    if (tempo_bpm == 0) {
        return 0.0;
    }
    return (ticks * 60000.0) / (static_cast<double>(tempo_bpm) * static_cast<double>(kDivision));
}

NoteDurationInfo compute_note_duration_with_effects(
    uint32_t beat_ticks,
    guitar_pro_5_t::note_t* note,
    uint32_t tempo_bpm
) {
    NoteDurationInfo info;
    info.note_only = beat_ticks;
    if (!note) return info;
    bool is_dead = false;
    if (!note->_is_null_note_type()) {
        const uint8_t nt = note->note_type();
        if (nt == 3) {
            is_dead = true;
        }
    }
    if (is_dead) {
        info.is_dead = true;
        info.note_only = apply_static_duration_ms(beat_ticks, tempo_bpm, 30);
        return info;
    }
    const NoteEffectFlags flags = get_note_effect_flags(note);
    if (flags.has_flags2 && (flags.flags2 & 0x02) != 0) {
        info.is_palm_mute = true;
        info.note_only = apply_static_duration_ms(beat_ticks, tempo_bpm, 80);
        return info;
    }
    if (flags.has_flags2 && (flags.flags2 & 0x01) != 0) {
        info.is_staccato = true;
        info.note_only = std::max<uint32_t>(1, beat_ticks / 2);
        return info;
    }
    return info;
}

uint8_t apply_velocity_adjustment(uint8_t velocity, int adjustment) {
    int v = static_cast<int>(velocity) + adjustment * 16;
    if (v < 1) v = 1;
    if (v > 127) v = 127;
    return static_cast<uint8_t>(v);
}

uint8_t velocity_from_dynamic(int8_t dyn, int adjustment = 0) {
    constexpr int kMinVelocity = 15;
    constexpr int kVelocityIncrement = 16;

    int dv = static_cast<int>(dyn);
    if (dv >= 1 && dv <= 8) {
        dv = dv - 1; // GP5 dynamics map to alphaTab DynamicValue
    }
    if (dv < 0) {
        dv = 5; // default to F
    }

    int velocity = kMinVelocity + 5 * kVelocityIncrement; // default F
    switch (dv) {
        case 0: velocity = kMinVelocity + 0 * kVelocityIncrement; break; // PPP
        case 1: velocity = kMinVelocity + 1 * kVelocityIncrement; break; // PP
        case 2: velocity = kMinVelocity + 2 * kVelocityIncrement; break; // P
        case 3: velocity = kMinVelocity + 3 * kVelocityIncrement; break; // MP
        case 4: velocity = kMinVelocity + 4 * kVelocityIncrement; break; // MF
        case 5: velocity = kMinVelocity + 5 * kVelocityIncrement; break; // F
        case 6: velocity = kMinVelocity + 6 * kVelocityIncrement; break; // FF
        case 7: velocity = kMinVelocity + 7 * kVelocityIncrement; break; // FFF
        case 8: velocity = 10; break; // PPPP
        case 9: velocity = 5; break; // PPPPP
        case 10: velocity = 3; break; // PPPPPP
        case 11: velocity = kMinVelocity + 8 * kVelocityIncrement; break; // FFFF
        case 12: velocity = kMinVelocity + 9 * kVelocityIncrement; break; // FFFFF
        case 13: velocity = kMinVelocity + 10 * kVelocityIncrement; break; // FFFFFF
        case 14: // SF
        case 15: // SFP
        case 16: // SFPP
        case 20: // SFZ
        case 22: // FZ
        case 25: // SFZP
            velocity = kMinVelocity + 6 * kVelocityIncrement;
            break;
        case 17: // FP
            velocity = kMinVelocity + 5 * kVelocityIncrement;
            break;
        case 18: // RF
        case 19: // RFZ
        case 21: // SFFZ
            velocity = kMinVelocity + 5 * kVelocityIncrement;
            break;
        case 23: // N
            velocity = 1;
            break;
        case 24: // PF
            velocity = kMinVelocity + static_cast<int>(4.5 * kVelocityIncrement);
            break;
        default:
            velocity = kMinVelocity + 5 * kVelocityIncrement;
            break;
    }

    velocity += adjustment * kVelocityIncrement;
    if (velocity < 1) velocity = 1;
    if (velocity > 127) velocity = 127;
    return static_cast<uint8_t>(velocity);
}

int compute_velocity_adjustment(guitar_pro_5_t::note_t* note, const NoteEffectFlags& note_flags, bool is_percussion) {
    if (!note) return 0;
    int adjustment = 0;
    const uint8_t note_flags_raw = note->flags();
    if ((note_flags_raw & 0x04) != 0) { // ghost note
        adjustment -= 1;
    }
    if ((note_flags_raw & 0x02) != 0) { // heavy accent
        adjustment += 2;
    } else if ((note_flags_raw & 0x40) != 0) { // normal accent
        adjustment += 1;
    }
    return adjustment;
}

int time_sig_den_pow2(uint8_t denominator) {
    int pow = 0;
    uint8_t value = denominator;
    if (value == 0) return 2; // default 4
    while ((value & 1) == 0) {
        value >>= 1;
        pow++;
    }
    if (value != 1) {
        return 2; // fallback to 4
    }
    return pow;
}

void add_meta_tempo(std::vector<MidiEvent>& events, uint32_t tick, uint32_t bpm) {
    uint32_t mpqn = 0;
    if (bpm > 0) {
        mpqn = 60000000u / bpm;
    }
    MidiEvent ev;
    ev.tick = tick;
    ev.order = 0;
    ev.data = {0xff, 0x51, 0x03,
               static_cast<uint8_t>((mpqn >> 16) & 0xff),
               static_cast<uint8_t>((mpqn >> 8) & 0xff),
               static_cast<uint8_t>(mpqn & 0xff)};
    events.push_back(std::move(ev));
}

void add_meta_time_sig(std::vector<MidiEvent>& events, uint32_t tick, uint8_t num, uint8_t den) {
    MidiEvent ev;
    ev.tick = tick;
    ev.order = 0;
    const uint8_t dd = static_cast<uint8_t>(time_sig_den_pow2(den));
    ev.data = {0xff, 0x58, 0x04, num, dd, 24, 8};
    events.push_back(std::move(ev));
}

void add_program_change(std::vector<MidiEvent>& events, uint32_t tick, uint8_t channel, uint8_t program) {
    MidiEvent ev;
    ev.tick = tick;
    ev.order = 1;
    ev.data = {static_cast<uint8_t>(0xc0 | (channel & 0x0f)), program};
    events.push_back(std::move(ev));
}

void add_control_change(std::vector<MidiEvent>& events, uint32_t tick, uint8_t channel, uint8_t ctrl, uint8_t value) {
    MidiEvent ev;
    ev.tick = tick;
    ev.order = 1;
    ev.data = {static_cast<uint8_t>(0xb0 | (channel & 0x0f)), ctrl, value};
    events.push_back(std::move(ev));
}

void add_bank_select(std::vector<MidiEvent>& events, uint32_t tick, uint8_t channel, uint8_t bank) {
    const uint8_t lsb = static_cast<uint8_t>(bank & 0x7f);
    const uint8_t msb = static_cast<uint8_t>((bank >> 7) & 0x7f);
    add_control_change(events, tick, channel, 0, msb);
    add_control_change(events, tick, channel, 32, lsb);
}

void add_pitch_bend(std::vector<MidiEvent>& events, uint32_t tick, uint8_t channel, int value, int order = 1) {
    int v = value;
    if (v < 0) v = 0;
    if (v > 16383) v = 16383;
    MidiEvent ev;
    ev.tick = tick;
    ev.order = order;
    ev.data = {
        static_cast<uint8_t>(0xe0 | (channel & 0x0f)),
        static_cast<uint8_t>(v & 0x7f),
        static_cast<uint8_t>((v >> 7) & 0x7f)
    };
    events.push_back(std::move(ev));
}

void add_fade_steps(
    std::vector<MidiEvent>& events,
    uint32_t start_tick,
    uint32_t duration,
    uint8_t channel,
    uint8_t start_volume,
    uint8_t end_volume
) {
    if (duration == 0) {
        add_control_change(events, start_tick, channel, 7, end_volume);
        return;
    }
    const uint32_t tick_step = 120;
    uint32_t scaled = (duration * 8) / 10;
    if (scaled == 0) {
        scaled = 1;
    }
    const double volume_factor =
        static_cast<double>(static_cast<int>(end_volume) - static_cast<int>(start_volume)) /
        static_cast<double>(scaled);
    const uint32_t steps = scaled / tick_step + 1;
    const uint32_t end_tick = start_tick + scaled;
    for (uint32_t i = 0; i < steps; ++i) {
        const bool is_last = (i + 1) == steps;
        const uint32_t tick = is_last ? end_tick : (start_tick + i * tick_step);
        const int vol = is_last
                            ? static_cast<int>(end_volume)
                            : static_cast<int>(std::round(
                                  static_cast<double>(start_volume) +
                                  static_cast<double>(tick - start_tick) * volume_factor));
        add_control_change(events, tick, channel, 7, clamp7bit(vol));
    }
}

void add_note_on(std::vector<MidiEvent>& events, uint32_t tick, uint8_t channel, uint8_t note, uint8_t velocity) {
    MidiEvent ev;
    ev.tick = tick;
    ev.order = 3;
    ev.data = {static_cast<uint8_t>(0x90 | (channel & 0x0f)), note, velocity};
    events.push_back(std::move(ev));
}

void add_note_off(std::vector<MidiEvent>& events, uint32_t tick, uint8_t channel, uint8_t note) {
    MidiEvent ev;
    ev.tick = tick;
    ev.order = 2;
    ev.data = {static_cast<uint8_t>(0x80 | (channel & 0x0f)), note, 0};
    events.push_back(std::move(ev));
}

double delta_fret_to_harmonic_value(int delta_fret) {
    switch (delta_fret) {
        case 2: return 2.4;
        case 3: return 3.2;
        case 4:
        case 5:
        case 7:
        case 9:
        case 12:
        case 16:
        case 17:
        case 19:
        case 24:
            return static_cast<double>(delta_fret);
        case 8: return 8.2;
        case 10: return 9.6;
        case 14:
        case 15: return 14.7;
        case 21:
        case 22: return 21.7;
        default: return 12.0;
    }
}

bool almost_equal(double a, double b) {
    return std::abs(a - b) < 0.01;
}

int harmonic_pitch_from_value(double value) {
    if (almost_equal(value, 2.4)) {
        return 36;
    }
    if (almost_equal(value, 2.7)) {
        return 34;
    }
    if (value < 3.0) {
        return 0;
    }
    if (value <= 3.5) {
        return 31;
    }
    if (value <= 4.0) {
        return 28;
    }
    if (value <= 5.0) {
        return 24;
    }
    if (value <= 6.0) {
        return 34;
    }
    if (value <= 7.0) {
        return 19;
    }
    if (value <= 8.5) {
        return 36;
    }
    if (value <= 9.0) {
        return 28;
    }
    if (value <= 10.0) {
        return 34;
    }
    if (value <= 11.0) {
        return 0;
    }
    if (value <= 12.0) {
        return 12;
    }
    if (value < 14.0) {
        return 0;
    }
    if (value <= 15.0) {
        return 34;
    }
    if (value <= 16.0) {
        return 28;
    }
    if (value <= 17.0) {
        return 36;
    }
    if (value <= 18.0) {
        return 0;
    }
    if (value <= 19.0) {
        return 19;
    }
    if (value <= 21.0) {
        return 0;
    }
    if (value <= 22.0) {
        return 36;
    }
    if (value <= 24.0) {
        return 24;
    }
    return 0;
}

int pitch_wheel_from_bend_value(double bend_value_quarters) {
    // alphaTab: pitch wheel is centered at 8192; bend values are 1/4 tones.
    // pitch bend range is 16 semitones -> 32 quarter steps.
    const double value = 8192.0 + (bend_value_quarters / 2.0) * kPitchValuePerSemitone;
    return static_cast<int>(std::round(value));
}

void add_vibrato(
    std::vector<MidiEvent>& events,
    uint32_t start_tick,
    uint32_t duration,
    uint8_t channel,
    double amplitude_bend_value,
    uint32_t wavelength_ticks,
    int base_bend_value = 0
) {
    if (duration == 0 || wavelength_ticks == 0) return;
    const uint32_t phase_half = wavelength_ticks / 2;
    if (phase_half == 0) {
        return;
    }
    uint32_t note_start = start_tick;
    const uint32_t note_end = start_tick + duration;
    while (note_start < note_end) {
        uint32_t phase = 0;
        const uint32_t phase_duration =
            (note_start + wavelength_ticks < note_end) ? wavelength_ticks : (note_end - note_start);
        while (phase < phase_duration) {
            const double bend =
                static_cast<double>(base_bend_value) +
                amplitude_bend_value * std::sin((static_cast<double>(phase) * 3.14159265358979323846) / phase_half);
            add_pitch_bend(
                events,
                note_start + phase,
                channel,
                pitch_wheel_from_bend_value(bend));
            phase += kVibratoResolution;
        }
        note_start += wavelength_ticks;
    }
    add_pitch_bend(events, note_end, channel, pitch_wheel_from_bend_value(base_bend_value));
}

bool beat_has_vibrato(int version_number, guitar_pro_5_t::beat_t* beat) {
    const BeatEffectFlags bf = get_beat_effect_flags(beat);
    if (version_number < 400) {
        return (bf.flags & 0x01) != 0;
    }
    return (bf.flags & 0x02) != 0;
}

bool beat_has_whammy(guitar_pro_5_t::beat_t* beat) {
    if (!beat || beat->_is_null_beat_effects()) return false;
    auto* be = beat->beat_effects();
    if (!be || be->_is_null_tremolo_bar()) return false;
    auto* trem = be->tremolo_bar();
    if (!trem) return false;
    std::vector<BendPoint> points = build_bend_points(trem);
    return !points.empty();
}

bool note_has_bend(guitar_pro_5_t::note_t* note) {
    if (!note || note->_is_null_effects()) return false;
    auto* effects = note->effects();
    if (!effects || effects->_is_null_bend()) return false;
    auto* bend = effects->bend();
    if (!bend) return false;
    std::vector<BendPoint> points = build_bend_points(bend);
    return !points.empty();
}

std::vector<BendPoint> build_bend_points(guitar_pro_5_t::bend_effect_t* bend) {
    std::vector<BendPoint> result;
    if (!bend || bend->_is_null_points()) {
        return result;
    }
    const auto* points = bend->points();
    if (!points) {
        return result;
    }
    for (const auto& p : *points) {
        if (!p) continue;
        BendPoint bp;
        bp.offset = p->offset();
        bp.value = static_cast<int>(p->value_raw() / 25); // quarter-tone steps
        result.push_back(bp);
    }
    return result;
}

void add_bend_curve(
    std::vector<MidiEvent>& events,
    uint32_t start_tick,
    uint32_t duration,
    uint8_t channel,
    const std::vector<BendPoint>& points,
    uint32_t tempo_bpm
) {
    if (points.empty()) {
        return;
    }
    if (duration == 0) {
        add_pitch_bend(events, start_tick, channel, pitch_wheel_from_bend_value(points.front().value));
        return;
    }
    const int max_pos = 60;
    const double ticks_per_position = static_cast<double>(duration) / static_cast<double>(max_pos);
    for (size_t i = 0; i + 1 < points.size(); ++i) {
        const BendPoint& current = points[i];
        const BendPoint& next = points[i + 1];
        const double ticks_between = ticks_per_position * (next.offset - current.offset);
        const double start = static_cast<double>(start_tick) + ticks_per_position * current.offset;
        const double end = start + ticks_between;

        const double current_bend_value = static_cast<double>(pitch_wheel_from_bend_value(current.value));
        const double next_bend_value = static_cast<double>(pitch_wheel_from_bend_value(next.value));

        if (ticks_between <= 0.0) {
            add_pitch_bend(events, static_cast<uint32_t>(start), channel, static_cast<int>(std::round(next_bend_value)));
            continue;
        }

        const double millis_between =
            ticks_to_millis(ticks_between, tempo_bpm);
        const double semitones =
            std::abs(next_bend_value - current_bend_value) / kPitchValuePerSemitone;
        double steps = std::max(
            kMinBreakpointsPerSemitone * semitones,
            (kMillisecondsPerBreakpoint > 0.0) ? (millis_between / kMillisecondsPerBreakpoint) : 0.0);
        if (steps < 1.0) {
            steps = 1.0;
        }
        const int step_count = static_cast<int>(std::ceil(steps));
        const double ticks_per_step = ticks_between / steps;
        const double pitch_per_step = (next_bend_value - current_bend_value) / steps;

        double tick = start;
        double pitch = current_bend_value;
        for (int s = 0; s < step_count; ++s) {
            add_pitch_bend(
                events,
                static_cast<uint32_t>(tick),
                channel,
                static_cast<int>(std::round(pitch)));
            tick += ticks_per_step;
            pitch += pitch_per_step;
        }
        add_pitch_bend(
            events,
            static_cast<uint32_t>(end),
            channel,
            static_cast<int>(std::round(next_bend_value)));
    }
}

enum class SlideOutType {
    None,
    Shift,
    Legato,
    OutDown,
    OutUp
};

enum class SlideInType {
    None,
    IntoFromBelow,
    IntoFromAbove
};

void parse_slide_type(int version_number, int slide_type, SlideOutType& out_type, SlideInType& in_type) {
    out_type = SlideOutType::None;
    in_type = SlideInType::None;
    if (version_number >= 500) {
        if ((slide_type & 1) != 0) {
            out_type = SlideOutType::Shift;
        } else if ((slide_type & 2) != 0) {
            out_type = SlideOutType::Legato;
        } else if ((slide_type & 4) != 0) {
            out_type = SlideOutType::OutDown;
        } else if ((slide_type & 8) != 0) {
            out_type = SlideOutType::OutUp;
        }
        if ((slide_type & 16) != 0) {
            in_type = SlideInType::IntoFromBelow;
        } else if ((slide_type & 32) != 0) {
            in_type = SlideInType::IntoFromAbove;
        }
    } else {
        switch (slide_type) {
            case 1: out_type = SlideOutType::Shift; break;
            case 2: out_type = SlideOutType::Legato; break;
            case 3: out_type = SlideOutType::OutDown; break;
            case 4: out_type = SlideOutType::OutUp; break;
            case -1: in_type = SlideInType::IntoFromBelow; break;
            case -2: in_type = SlideInType::IntoFromAbove; break;
            default: break;
        }
    }
}

int clamp_bend_value(int value) {
    if (value < -32) return -32;
    if (value > 32) return 32;
    return value;
}

std::vector<BendPoint> build_slide_points(SlideInType in_type, SlideOutType out_type, int current_pitch, int target_pitch) {
    constexpr int simple_slide_pitch_offset = 6; // quarter steps
    constexpr double simple_slide_ratio = 0.25;
    constexpr double shift_slide_ratio = 0.5;
    const int max_pos = 60;
    const int simple_pos = static_cast<int>(max_pos * simple_slide_ratio);
    const int shift_pos = static_cast<int>(max_pos * shift_slide_ratio);

    std::vector<BendPoint> points;
    switch (in_type) {
        case SlideInType::IntoFromAbove:
            points.push_back({0, simple_slide_pitch_offset});
            points.push_back({simple_pos, 0});
            break;
        case SlideInType::IntoFromBelow:
            points.push_back({0, -simple_slide_pitch_offset});
            points.push_back({simple_pos, 0});
            break;
        default:
            break;
    }

    switch (out_type) {
        case SlideOutType::Shift:
        case SlideOutType::Legato: {
            int dy = 0;
            if (target_pitch >= 0) {
                dy = (target_pitch - current_pitch) * 2; // quarter steps
            } else {
                dy = simple_slide_pitch_offset;
            }
            points.push_back({shift_pos, 0});
            points.push_back({max_pos, dy});
            break;
        }
        case SlideOutType::OutDown:
            points.push_back({max_pos - simple_pos, 0});
            points.push_back({max_pos, -simple_slide_pitch_offset});
            break;
        case SlideOutType::OutUp:
            points.push_back({max_pos - simple_pos, 0});
            points.push_back({max_pos, simple_slide_pitch_offset});
            break;
        default:
            break;
    }

    return points;
}

NoteEffectFlags get_note_effect_flags(guitar_pro_5_t::note_t* note) {
    NoteEffectFlags out;
    if (!note || note->_is_null_effects()) return out;
    auto* effects = note->effects();
    if (!effects) return out;
    out.flags = effects->flags();
    if (!effects->_is_null_flags2()) {
        out.flags2 = effects->flags2();
        out.has_flags2 = true;
    }
    return out;
}

BeatEffectFlags get_beat_effect_flags(guitar_pro_5_t::beat_t* beat) {
    BeatEffectFlags out;
    if (!beat || beat->_is_null_beat_effects()) return out;
    auto* effects = beat->beat_effects();
    if (!effects) return out;
    out.flags = effects->flags();
    if (!effects->_is_null_flags2()) {
        out.flags2 = effects->flags2();
        out.has_flags2 = true;
    }
    return out;
}

guitar_pro_5_t::note_t* get_note_for_string(guitar_pro_5_t::beat_t* beat, size_t string_index) {
    if (!beat) return nullptr;
    switch (string_index) {
        case 0: return beat->note_0();
        case 1: return beat->note_1();
        case 2: return beat->note_2();
        case 3: return beat->note_3();
        case 4: return beat->note_4();
        case 5: return beat->note_5();
        case 6: return beat->note_6();
        default: return nullptr;
    }
}

bool beat_has_any_note(guitar_pro_5_t::beat_t* beat) {
    if (!beat) return false;
    guitar_pro_5_t::note_t* notes[7] = {
        beat->note_0(), beat->note_1(), beat->note_2(),
        beat->note_3(), beat->note_4(), beat->note_5(),
        beat->note_6()
    };
    for (auto* note : notes) {
        if (!note) continue;
        if (note->_is_null_fret()) continue;
        return true;
    }
    return false;
}

bool beat_is_rest(guitar_pro_5_t::beat_t* beat) {
    if (!beat) return true;
    bool is_empty = false;
    if (!beat->_is_null_beat_type()) {
        is_empty = (beat->beat_type() & 0x02) == 0;
    }
    if (is_empty) return true;
    return !beat_has_any_note(beat);
}

guitar_pro_5_t::note_t* find_hammer_pull_destination_note(
    size_t bar_index,
    size_t beat_index,
    size_t string_index,
    size_t track_index,
    size_t voice_index,
    const std::vector<std::unique_ptr<guitar_pro_5_t::bar_set_t>>* bar_sets
) {
    if (!bar_sets) return nullptr;
    const int max_bar = std::min<int>(
        static_cast<int>(bar_sets->size()) - 1,
        static_cast<int>(bar_index) + kMaxBarOffsetForSameLineSearch);

    for (int bi = static_cast<int>(bar_index); bi <= max_bar; ++bi) {
        auto* beats = get_beats_for_bar_index(
            static_cast<size_t>(bi), track_index, voice_index, bar_sets);
        if (!beats || beats->empty()) continue;
        size_t start_beat = 0;
        if (bi == static_cast<int>(bar_index)) {
            if (beat_index + 1 >= beats->size()) {
                continue;
            }
            start_beat = beat_index + 1;
        }
        for (size_t bj = start_beat; bj < beats->size(); ++bj) {
            auto* beat = beats->at(bj).get();
            if (!beat) continue;
            auto* note = get_note_for_string(beat, string_index);
            if (!note || note->_is_null_fret() || note->fret() < 0) {
                continue;
            }
            return note;
        }
    }
    return nullptr;
}

bool note_is_hammer_destination(
    size_t bar_index,
    size_t start_index,
    size_t string_index,
    size_t track_index,
    size_t voice_index,
    guitar_pro_5_t::note_t* current_note,
    const std::vector<std::unique_ptr<guitar_pro_5_t::bar_set_t>>* bar_sets
) {
    if (!bar_sets || !current_note) return false;
    const int start_bar = static_cast<int>(bar_index);
    const int min_bar = std::max(0, start_bar - kMaxBarOffsetForSameLineSearch);
    for (int bi = start_bar; bi >= min_bar; --bi) {
        auto* beats = get_beats_for_bar_index(
            static_cast<size_t>(bi), track_index, voice_index, bar_sets);
        if (!beats || beats->empty()) continue;
        int start_beat = static_cast<int>(beats->size()) - 1;
        if (bi == start_bar) {
            start_beat = static_cast<int>(start_index) - 1;
        }
        for (int bj = start_beat; bj >= 0; --bj) {
            auto* beat = beats->at(static_cast<size_t>(bj)).get();
            auto* prev_note = get_note_for_string(beat, string_index);
            if (!prev_note || prev_note->_is_null_fret()) continue;
            if (prev_note->fret() < 0) continue;
            if ((prev_note->flags() & 0x02) != 0) {
                auto* dest = find_hammer_pull_destination_note(
                    static_cast<size_t>(bi),
                    static_cast<size_t>(bj),
                    string_index,
                    track_index,
                    voice_index,
                    bar_sets);
                return dest == current_note;
            }
            return false;
        }
    }
    return false;
}

std::vector<uint32_t> build_brush_offsets(
    const std::vector<bool>& string_used,
    uint32_t segment_duration,
    bool down
) {
    const size_t string_count = string_used.size();
    std::vector<uint32_t> offsets(string_count, 0);
    size_t used_count = 0;
    for (bool used : string_used) {
        if (used) {
            used_count++;
        }
    }
    if (used_count <= 1 || segment_duration == 0) {
        return offsets;
    }
    const double brush_duration =
        (static_cast<double>(segment_duration) * (static_cast<double>(kDivision) / 4.0)) /
        static_cast<double>(kDivision);
    if (brush_duration <= 0.0) {
        return offsets;
    }
    const uint32_t brush_increment =
        static_cast<uint32_t>(brush_duration / static_cast<double>(used_count - 1));
    uint32_t brush_move = 0;
    if (down) {
        for (size_t i = 0; i < string_count; ++i) {
            if (!string_used[i]) continue;
            offsets[i] = brush_move;
            brush_move += brush_increment;
        }
    } else {
        for (size_t i = string_count; i-- > 0;) {
            if (!string_used[i]) continue;
            offsets[i] = brush_move;
            brush_move += brush_increment;
        }
    }
    return offsets;
}

uint32_t stroke_value_to_ticks(uint8_t value) {
    switch (value) {
        case 1: return 30;
        case 2: return 30;
        case 3: return 60;
        case 4: return 120;
        case 5: return 240;
        case 6: return 480;
        default: return 0;
    }
}

std::vector<uint32_t> build_brush_offsets_for_duration(
    const std::vector<bool>& string_used,
    uint32_t brush_duration,
    bool down
) {
    std::vector<uint32_t> offsets(string_used.size(), 0);
    if (brush_duration == 0) {
        return offsets;
    }
    size_t used_count = 0;
    for (bool used : string_used) {
        if (used) {
            ++used_count;
        }
    }
    if (used_count < 2) {
        return offsets;
    }
    const uint32_t brush_increment = brush_duration / static_cast<uint32_t>(used_count - 1);
    uint32_t brush_move = 0;
    const size_t string_count = string_used.size();
    if (down) {
        for (size_t i = 0; i < string_count; ++i) {
            if (!string_used[i]) continue;
            offsets[i] = brush_move;
            brush_move += brush_increment;
        }
    } else {
        for (size_t i = string_count; i-- > 0;) {
            if (!string_used[i]) continue;
            offsets[i] = brush_move;
            brush_move += brush_increment;
        }
    }
    return offsets;
}

guitar_pro_5_t::note_t* find_tie_origin_note(
    std::vector<std::unique_ptr<guitar_pro_5_t::beat_t>>* beats,
    size_t start_index,
    size_t string_index
) {
    if (!beats) return nullptr;
    if (start_index == 0) return nullptr;
    for (size_t i = start_index; i-- > 0;) {
        auto* beat = beats->at(i).get();
        auto* note = get_note_for_string(beat, string_index);
        if (!note || note->_is_null_fret()) continue;
        if (note->fret() < 0) continue;
        if (!note->_is_null_note_type() && note->note_type() == 2) {
            continue;
        }
        return note;
    }
    return nullptr;
}

uint32_t compute_let_ring_extension(
    std::vector<std::unique_ptr<guitar_pro_5_t::beat_t>>* beats,
    const std::vector<uint32_t>& beat_ticks_list,
    const std::vector<uint32_t>& beat_start_ticks,
    size_t start_index,
    size_t string_index,
    uint32_t bar_start_tick,
    uint32_t bar_duration
) {
    if (!beats || start_index >= beats->size()) return 0;
    const uint32_t start_tick = beat_start_ticks[start_index];
    uint32_t end_tick = start_tick + beat_ticks_list[start_index];
    const uint32_t bar_end_tick = bar_start_tick + bar_duration;
    for (size_t i = start_index + 1; i < beats->size(); ++i) {
        auto* beat = beats->at(i).get();
        if (!beat) break;
        if (beat_is_rest(beat)) {
            break;
        }
        auto* note = get_note_for_string(beat, string_index);
        if (note && !note->_is_null_fret() && note->fret() >= 0) {
            break;
        }
        end_tick = beat_start_ticks[i] + beat_ticks_list[i];
        if (end_tick >= bar_end_tick) {
            end_tick = bar_end_tick;
            break;
        }
    }
    if (end_tick <= start_tick) return 0;
    return end_tick - start_tick;
}

int find_slide_target_pitch(
    std::vector<std::unique_ptr<guitar_pro_5_t::beat_t>>* beats,
    size_t start_index,
    size_t string_index,
    const std::vector<int32_t>& tuning,
    int capo,
    bool is_percussion
) {
    if (!beats) return -1;
    for (size_t i = start_index + 1; i < beats->size(); ++i) {
        auto* beat = beats->at(i).get();
        auto* note = get_note_for_string(beat, string_index);
        if (!note || note->_is_null_fret()) continue;
        int fret = note->fret();
        if (fret < 0) continue;
        if (is_percussion) {
            return fret;
        }
        if (string_index >= tuning.size()) {
            return -1;
        }
        return static_cast<int>(tuning[string_index]) + capo + fret;
    }
    return -1;
}

int find_slide_target_index(
    std::vector<std::unique_ptr<guitar_pro_5_t::beat_t>>* beats,
    size_t start_index,
    size_t string_index
) {
    if (!beats) return -1;
    for (size_t i = start_index + 1; i < beats->size(); ++i) {
        auto* beat = beats->at(i).get();
        auto* note = get_note_for_string(beat, string_index);
        if (!note || note->_is_null_fret()) continue;
        if (note->fret() < 0) continue;
        return static_cast<int>(i);
    }
    return -1;
}

bool is_tie_destination(guitar_pro_5_t::note_t* note) {
    if (!note || note->_is_null_note_type()) return false;
    return note->note_type() == 2;
}

bool note_needs_secondary(
    guitar_pro_5_t::note_t* note,
    guitar_pro_5_t::beat_t* beat,
    int version_number
) {
    return note_has_bend(note) || beat_has_whammy(beat) || beat_has_vibrato(version_number, beat);
}

struct TieChainSecondaryInfo {
    bool has_chain = false;
    bool needs_secondary = false;
};

TieChainSecondaryInfo analyze_tie_chain_secondary(
    guitar_pro_5_t::note_t* note,
    guitar_pro_5_t::beat_t* beat,
    size_t start_playback_index,
    size_t start_beat_index,
    size_t track_index,
    size_t voice_index,
    size_t string_index,
    int version_number,
    const std::vector<int>& playback_order,
    const std::vector<std::unique_ptr<guitar_pro_5_t::bar_set_t>>* bar_sets,
    const std::vector<std::unique_ptr<guitar_pro_5_t::track_t>>* tracks
) {
    TieChainSecondaryInfo info;
    if (!note || !beat) return info;
    info.needs_secondary = note_needs_secondary(note, beat, version_number);
    if (is_tie_destination(note)) {
        info.has_chain = true;
    }

    if (is_tie_destination(note)) {
        size_t pi = start_playback_index;
        size_t bi = start_beat_index;
        guitar_pro_5_t::beat_t* prev_beat = beat;
        while (get_prev_beat_in_playback(
            playback_order, pi, bi, track_index, voice_index, bar_sets, tracks, prev_beat)) {
            auto* prev_note = get_note_for_string(prev_beat, string_index);
            if (!prev_note || prev_note->_is_null_fret() || prev_note->fret() < 0) {
                break;
            }
            info.needs_secondary = info.needs_secondary || note_needs_secondary(prev_note, prev_beat, version_number);
            info.has_chain = true;
            if (!is_tie_destination(prev_note)) {
                break;
            }
        }
    }

    size_t pi = start_playback_index;
    size_t bi = start_beat_index;
    guitar_pro_5_t::beat_t* next_beat = beat;
    while (get_next_beat_in_playback(
        playback_order, pi, bi, track_index, voice_index, bar_sets, tracks, next_beat)) {
        auto* next_note = get_note_for_string(next_beat, string_index);
        if (!next_note || next_note->_is_null_fret() || next_note->fret() < 0) {
            break;
        }
        if (!is_tie_destination(next_note)) {
            break;
        }
        info.needs_secondary = info.needs_secondary || note_needs_secondary(next_note, next_beat, version_number);
        info.has_chain = true;
    }

    return info;
}

struct TieExtensionInfo {
    uint32_t extra_ticks = 0;
    bool needs_secondary = false;
};

TieExtensionInfo compute_tie_extension(
    std::vector<std::unique_ptr<guitar_pro_5_t::beat_t>>* beats,
    const std::vector<uint32_t>& beat_ticks_list,
    const std::vector<uint32_t>& beat_play_start_ticks,
    const std::vector<uint32_t>& beat_pre_triplet_start_ticks,
    size_t start_index,
    size_t string_index,
    std::unordered_set<uint64_t>& tie_targets,
    int version_number,
    uint32_t origin_note_ticks,
    const std::vector<int>& playback_order,
    size_t start_playback_index,
    size_t track_index,
    size_t voice_index,
    const std::vector<std::unique_ptr<guitar_pro_5_t::bar_set_t>>* bar_sets,
    const std::vector<std::unique_ptr<guitar_pro_5_t::track_t>>* tracks,
    const std::vector<TempoEventAbs>* tempo_events,
    uint32_t default_tempo,
    const std::vector<uint8_t>& bar_triplet_feel,
    const std::vector<BarTiming>& playback_bar_timings
) {
    if (!beats) {
        return TieExtensionInfo{};
    }
    uint32_t chain_end_tick = beat_play_start_ticks[start_index] + origin_note_ticks;
    bool needs_secondary = false;
    size_t pi = start_playback_index;
    size_t bi = start_index;
    VoiceTiming timing;
    size_t timing_pi = static_cast<size_t>(-1);
    int current_bar_id =
        (start_playback_index < playback_order.size()) ? playback_order[start_playback_index] : -1;

    while (true) {
        size_t next_pi = pi;
        size_t next_bi = bi + 1;
        guitar_pro_5_t::beat_t* beat = nullptr;
        uint32_t beat_ticks = 0;
        uint32_t beat_start_tick = 0;

        while (true) {
            if (next_pi >= playback_order.size()) {
                TieExtensionInfo info;
                const uint32_t origin_end_tick = beat_play_start_ticks[start_index] + origin_note_ticks;
                info.extra_ticks = (chain_end_tick > origin_end_tick) ? (chain_end_tick - origin_end_tick) : 0;
                info.needs_secondary = needs_secondary;
                return info;
            }
            auto* next_beats = get_beats_for_playback(playback_order, next_pi, track_index, voice_index, bar_sets, tracks);
            if (!next_beats || next_beats->empty()) {
                next_pi++;
                next_bi = 0;
                continue;
            }
            if (next_bi >= next_beats->size()) {
                next_pi++;
                next_bi = 0;
                continue;
            }
            if (timing_pi != next_pi) {
                const int bar_id = playback_order[next_pi];
                if (current_bar_id >= 0 && bar_id >= 0) {
                    if (bar_id != current_bar_id && bar_id != current_bar_id + 1) {
                        TieExtensionInfo info;
                        const uint32_t origin_end_tick =
                            beat_play_start_ticks[start_index] + origin_note_ticks;
                        info.extra_ticks =
                            (chain_end_tick > origin_end_tick) ? (chain_end_tick - origin_end_tick) : 0;
                        info.needs_secondary = needs_secondary;
                        return info;
                    }
                    if (bar_id == current_bar_id + 1) {
                        current_bar_id = bar_id;
                    }
                }
                uint32_t bar_start_tick = 0;
                if (next_pi < playback_bar_timings.size()) {
                    bar_start_tick = playback_bar_timings[next_pi].start_tick;
                }
                uint8_t triplet_feel = 0;
                if (bar_id >= 0 && static_cast<size_t>(bar_id) < bar_triplet_feel.size()) {
                    triplet_feel = bar_triplet_feel[static_cast<size_t>(bar_id)];
                }
                timing = compute_voice_timing(next_beats, bar_start_tick, triplet_feel, version_number);
                timing_pi = next_pi;
            }
            beat = next_beats->at(next_bi).get();
            if (next_bi < timing.play_ticks.size() && next_bi < timing.play_start_ticks.size()) {
                beat_ticks = timing.play_ticks[next_bi];
                beat_start_tick = timing.play_start_ticks[next_bi];
            } else {
                beat_ticks = compute_beat_ticks(beat);
                beat_start_tick = 0;
            }
            break;
        }

        auto* note = get_note_for_string(beat, string_index);
        if (!note || !is_tie_destination(note)) {
            break;
        }
        if (next_pi == start_playback_index) {
            const uint64_t tkey = (static_cast<uint64_t>(next_bi) << 3) | static_cast<uint64_t>(string_index);
            tie_targets.insert(tkey);
        }
        uint32_t tempo_bpm = default_tempo;
        if (tempo_events) {
            uint32_t tempo_tick = beat_start_tick;
            if (next_bi < timing.play_start_ticks.size()) {
                tempo_tick = timing.play_start_ticks[next_bi];
            }
            tempo_bpm = tempo_at_tick(*tempo_events, tempo_tick, default_tempo);
        }
        const NoteDurationInfo dest_duration = compute_note_duration_with_effects(beat_ticks, note, tempo_bpm);
        const uint32_t dest_end_tick = beat_start_tick + dest_duration.note_only;
        if (dest_end_tick > chain_end_tick) {
            chain_end_tick = dest_end_tick;
        }
        if (!needs_secondary) {
            if (note_has_bend(note) || beat_has_whammy(beat) || beat_has_vibrato(version_number, beat)) {
                needs_secondary = true;
            }
        }
        pi = next_pi;
        bi = next_bi;
    }
    TieExtensionInfo info;
    const uint32_t origin_end_tick = beat_play_start_ticks[start_index] + origin_note_ticks;
    info.extra_ticks = (chain_end_tick > origin_end_tick) ? (chain_end_tick - origin_end_tick) : 0;
    info.needs_secondary = needs_secondary;
    return info;
}

uint32_t compute_bend_extension_ticks(
    size_t start_playback_index,
    size_t start_beat_index,
    size_t track_index,
    size_t voice_index,
    size_t string_index,
    int version_number,
    uint32_t origin_note_ticks,
    const std::vector<int>& playback_order,
    const std::vector<std::unique_ptr<guitar_pro_5_t::bar_set_t>>* bar_sets,
    const std::vector<std::unique_ptr<guitar_pro_5_t::track_t>>* tracks,
    const std::vector<TempoEventAbs>* tempo_events,
    uint32_t default_tempo,
    const std::vector<uint8_t>& bar_triplet_feel,
    const std::vector<BarTiming>& playback_bar_timings
) {
    if (!bar_sets || !tracks) return 0;
    size_t pi = start_playback_index;
    size_t bi = start_beat_index;
    VoiceTiming timing;
    size_t timing_pi = static_cast<size_t>(-1);
    int current_bar_id =
        (start_playback_index < playback_order.size()) ? playback_order[start_playback_index] : -1;

    uint32_t origin_end_tick = 0;
    uint32_t chain_end_tick = 0;

    while (true) {
        size_t next_pi = pi;
        size_t next_bi = bi + 1;
        guitar_pro_5_t::beat_t* beat = nullptr;
        uint32_t beat_ticks = 0;
        uint32_t beat_start_tick = 0;

        while (true) {
            if (next_pi >= playback_order.size()) {
                return (chain_end_tick > origin_end_tick) ? (chain_end_tick - origin_end_tick) : 0;
            }
            auto* next_beats = get_beats_for_playback(playback_order, next_pi, track_index, voice_index, bar_sets, tracks);
            if (!next_beats || next_beats->empty()) {
                next_pi++;
                next_bi = 0;
                continue;
            }
            if (next_bi >= next_beats->size()) {
                next_pi++;
                next_bi = 0;
                continue;
            }
            if (timing_pi != next_pi) {
                const int bar_id = playback_order[next_pi];
                if (current_bar_id >= 0 && bar_id >= 0) {
                    if (bar_id != current_bar_id && bar_id != current_bar_id + 1) {
                        return (chain_end_tick > origin_end_tick) ? (chain_end_tick - origin_end_tick) : 0;
                    }
                    if (bar_id == current_bar_id + 1) {
                        current_bar_id = bar_id;
                    }
                }
                uint32_t bar_start_tick = 0;
                if (next_pi < playback_bar_timings.size()) {
                    bar_start_tick = playback_bar_timings[next_pi].start_tick;
                }
                uint8_t triplet_feel = 0;
                if (bar_id >= 0 && static_cast<size_t>(bar_id) < bar_triplet_feel.size()) {
                    triplet_feel = bar_triplet_feel[static_cast<size_t>(bar_id)];
                }
                timing = compute_voice_timing(next_beats, bar_start_tick, triplet_feel, version_number);
                timing_pi = next_pi;
            }
            beat = next_beats->at(next_bi).get();
            if (next_bi < timing.play_ticks.size() && next_bi < timing.play_start_ticks.size()) {
                beat_ticks = timing.play_ticks[next_bi];
                beat_start_tick = timing.play_start_ticks[next_bi];
            } else {
                beat_ticks = compute_beat_ticks(beat);
                beat_start_tick = 0;
            }
            break;
        }

        if (origin_end_tick == 0) {
            origin_end_tick = beat_start_tick + origin_note_ticks;
            chain_end_tick = origin_end_tick;
        }

        auto* note = get_note_for_string(beat, string_index);
        if (!note || !is_tie_destination(note)) {
            break;
        }
        if (note->_is_null_fret() || note->fret() < 0) {
            break;
        }

        const NoteEffectFlags nf = get_note_effect_flags(note);
        const bool note_vibrato = (nf.has_flags2 && (nf.flags2 & 0x40) != 0);
        if (note_has_bend(note) || beat_has_whammy(beat) || beat_has_vibrato(version_number, beat) || note_vibrato) {
            break;
        }

        uint32_t tempo_bpm = default_tempo;
        if (tempo_events) {
            tempo_bpm = tempo_at_tick(*tempo_events, beat_start_tick, default_tempo);
        }
        const NoteDurationInfo dest_duration = compute_note_duration_with_effects(beat_ticks, note, tempo_bpm);
        const uint32_t dest_end_tick = beat_start_tick + dest_duration.note_only;
        if (dest_end_tick > chain_end_tick) {
            chain_end_tick = dest_end_tick;
        }

        pi = next_pi;
        bi = next_bi;
    }

    return (chain_end_tick > origin_end_tick) ? (chain_end_tick - origin_end_tick) : 0;
}

std::vector<RepeatGroupInfo> build_repeat_groups(
    const std::vector<MasterBarInfo>& bars,
    std::vector<int>& bar_to_group
) {
    std::vector<RepeatGroupInfo> groups;
    bar_to_group.assign(bars.size(), -1);
    int current_group = -1;
    std::vector<int> opened_groups;
    int properly_opened = 0;

    for (size_t i = 0; i < bars.size(); ++i) {
        const auto& bar = bars[i];
        if (bar.repeat_start) {
            if (current_group >= 0 && groups[current_group].is_closed) {
                if (!opened_groups.empty()) {
                    opened_groups.pop_back();
                    properly_opened--;
                }
                current_group = opened_groups.empty() ? -1 : opened_groups.back();
            }
            RepeatGroupInfo grp;
            groups.push_back(grp);
            current_group = static_cast<int>(groups.size() - 1);
            opened_groups.push_back(current_group);
            properly_opened++;
        } else if (current_group < 0) {
            RepeatGroupInfo grp;
            groups.push_back(grp);
            current_group = static_cast<int>(groups.size() - 1);
            opened_groups.push_back(current_group);
        }

        if (current_group < 0) {
            continue;
        }

        if (groups[current_group].opening < 0) {
            groups[current_group].opening = static_cast<int>(i);
        }
        bar_to_group[i] = current_group;

        if (bar.repeat_count > 0) {
            groups[current_group].closings.push_back(static_cast<int>(i));
            groups[current_group].is_closed = true;
            if (properly_opened > 1) {
                if (!opened_groups.empty()) {
                    opened_groups.pop_back();
                    properly_opened--;
                }
                current_group = opened_groups.empty() ? -1 : opened_groups.back();
            }
        }
    }

    for (auto& g : groups) {
        std::sort(g.closings.begin(), g.closings.end());
    }
    return groups;
}

std::vector<int> build_playback_sequence(
    const std::vector<MasterBarInfo>& bars,
    const std::vector<int>& bar_to_group,
    const std::vector<RepeatGroupInfo>& groups
) {
    struct RepeatState {
        int group_id = -1;
        int opening = -1;
        std::vector<int> closings;
        std::vector<int> iterations;
        int closing_index = 0;
    };

    std::vector<int> sequence;
    std::vector<RepeatState> stack;
    std::unordered_set<int> groups_on_stack;
    int previous_alternate_endings = 0;

    int index = 0;
    const int bar_count = static_cast<int>(bars.size());
    int guard = 0;
    const int max_steps = bar_count * 128 + 16;

    while (index >= 0 && index < bar_count && guard < max_steps) {
        guard++;
        const auto& bar = bars[static_cast<size_t>(index)];
        int alt = bar.alternate_endings;
        if (alt == 0) {
            alt = previous_alternate_endings;
        }

        const int group_id = (index < static_cast<int>(bar_to_group.size())) ? bar_to_group[index] : -1;
        if (group_id >= 0) {
            const auto& group = groups[static_cast<size_t>(group_id)];
            if (index == group.opening && group.is_closed) {
                if (groups_on_stack.find(group_id) == groups_on_stack.end()) {
                    RepeatState state;
                    state.group_id = group_id;
                    state.opening = group.opening;
                    state.closings = group.closings;
                    state.iterations.assign(state.closings.size(), 0);
                    state.closing_index = 0;
                    stack.push_back(state);
                    groups_on_stack.insert(group_id);
                    previous_alternate_endings = 0;
                    alt = bar.alternate_endings;
                }
            }
        }

        bool should_play = true;
        if (!stack.empty() && alt != 0) {
            RepeatState& repeat = stack.back();
            const int iteration = repeat.iterations[repeat.closing_index];
            previous_alternate_endings = alt;
            if ((alt & (1 << iteration)) == 0) {
                should_play = false;
            }
        }

        if (should_play) {
            sequence.push_back(index);
        }

        const int master_repeat_count = bar.repeat_count - 1;
        if (!stack.empty() && master_repeat_count > 0) {
            RepeatState& repeat = stack.back();
            const int iteration = repeat.iterations[repeat.closing_index];
            if (iteration < master_repeat_count) {
                index = repeat.opening;
                repeat.iterations[repeat.closing_index]++;
                for (int i = 0; i < repeat.closing_index; ++i) {
                    repeat.iterations[i] = 0;
                }
                repeat.closing_index = 0;
                previous_alternate_endings = 0;
                continue;
            } else {
                if (repeat.closing_index < static_cast<int>(repeat.closings.size()) - 1) {
                    repeat.closing_index++;
                    index++;
                    continue;
                } else {
                    groups_on_stack.erase(repeat.group_id);
                    stack.pop_back();
                    index++;
                    continue;
                }
            }
        } else {
            index++;
        }
    }

    return sequence;
}

void write_midi_file(const std::string& path, std::vector<MidiEvent> events) {
    std::sort(events.begin(), events.end(), [](const MidiEvent& a, const MidiEvent& b) {
        if (a.tick != b.tick) return a.tick < b.tick;
        return a.order < b.order;
    });

    uint32_t last_tick = 0;
    std::vector<uint8_t> track;
    for (const auto& ev : events) {
        uint32_t delta = ev.tick - last_tick;
        write_var_len(track, delta);
        track.insert(track.end(), ev.data.begin(), ev.data.end());
        last_tick = ev.tick;
    }

    // End of track
    write_var_len(track, 0);
    track.push_back(0xff);
    track.push_back(0x2f);
    track.push_back(0x00);

    std::vector<uint8_t> out;
    // Header
    out.push_back(0x4d);
    out.push_back(0x54);
    out.push_back(0x68);
    out.push_back(0x64);
    write_u32_be(out, 6);
    write_u16_be(out, 0); // format 0
    write_u16_be(out, 1); // single track
    write_u16_be(out, kDivision);

    // Track chunk
    out.push_back(0x4d);
    out.push_back(0x54);
    out.push_back(0x72);
    out.push_back(0x6b);
    write_u32_be(out, static_cast<uint32_t>(track.size()));
    out.insert(out.end(), track.begin(), track.end());

    std::ofstream os(path, std::ios::binary);
    if (!os) {
        throw std::runtime_error("Failed to open output file: " + path);
    }
    os.write(reinterpret_cast<const char*>(out.data()), static_cast<std::streamsize>(out.size()));
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "Usage: gp5_to_midi <input.gp5> <output.mid>\n";
        return 1;
    }

    const std::string input_path = argv[1];
    const std::string output_path = argv[2];

    std::ifstream is(input_path, std::ios::binary);
    if (!is) {
        std::cerr << "Failed to open input file: " << input_path << "\n";
        return 1;
    }

    kaitai::kstream ks(&is);
    guitar_pro_5_t gp5(&ks);
    const int version_number = static_cast<int>(gp5.version()->version_number());

    std::vector<MidiEvent> events;
    const uint32_t default_tempo_bpm = gp5.tempo();

    // Per-track program/volume/pan
    const auto* playback_infos = gp5.playback_infos()->entries();
    const auto* tracks = gp5.tracks();
    if (tracks && playback_infos) {
        for (size_t ti = 0; ti < tracks->size(); ++ti) {
            auto* track = tracks->at(ti).get();
            int channel_index = static_cast<int>(track->channel_index_1_based()) - 1;
            if (channel_index < 0) {
                channel_index = static_cast<int>(ti % 16);
            }
            int secondary_index = static_cast<int>(track->effect_channel_index_1_based()) - 1;
            if (secondary_index < 0) {
                secondary_index = channel_index;
            }
            const bool is_percussion = (track->flags() & 0x01) != 0;
            uint8_t channel = static_cast<uint8_t>(is_percussion ? 9 : (channel_index & 0x0f));
            uint8_t secondary_channel = static_cast<uint8_t>(is_percussion ? 9 : (secondary_index & 0x0f));

            uint32_t program_raw = 0;
            uint8_t volume_raw = 100;
            uint8_t balance_raw = 64;
            uint8_t bank_raw = 0;
            if (channel_index >= 0 && static_cast<size_t>(channel_index) < playback_infos->size()) {
                const auto* info = playback_infos->at(static_cast<size_t>(channel_index)).get();
                program_raw = info->program();
                volume_raw = info->volume();
                balance_raw = info->balance();
            }
            if (!track->_is_null_gp5_extras()) {
                auto* extras = track->gp5_extras();
                if (extras) {
                    bank_raw = extras->bank();
                }
            }
            const uint8_t vol = to_channel_short_cc(volume_raw);
            const uint8_t pan = to_channel_short_cc(balance_raw);

            auto init_channel = [&](uint8_t ch) {
                add_control_change(events, 0, ch, 7, vol);
                add_control_change(events, 0, ch, 10, pan);
                add_control_change(events, 0, ch, 11, 127);
                // Pitch bend range: RPN 0,0 -> 16 semitones (matches alphaTab default)
                add_control_change(events, 0, ch, 101, 0);
                add_control_change(events, 0, ch, 100, 0);
                add_control_change(events, 0, ch, 6, 16);
                add_control_change(events, 0, ch, 38, 0);
                add_bank_select(events, 0, ch, bank_raw);
                add_program_change(events, 0, ch, clamp7bit(static_cast<int>(program_raw)));
                // RPN null
                add_control_change(events, 0, ch, 101, 127);
                add_control_change(events, 0, ch, 100, 127);
            };

            init_channel(channel);
            if (secondary_channel != channel) {
                init_channel(secondary_channel);
            }
        }
    }

    uint8_t current_ts_num = 4;
    uint8_t current_ts_den = 4;
    bool have_time_sig = false;
    uint32_t bar_start_tick = 0;

    const auto* master_bars = gp5.master_bars();
    const auto* bar_sets = gp5.bars();
    const size_t bar_count = master_bars ? master_bars->size() : 0;

    std::vector<MasterBarInfo> master_bar_infos;
    master_bar_infos.reserve(bar_count);
    std::vector<uint8_t> bar_time_sig_num(bar_count, 4);
    std::vector<uint8_t> bar_time_sig_den(bar_count, 4);
    std::vector<uint8_t> bar_triplet_feel(bar_count, 0);
    uint8_t ts_num_acc = 4;
    uint8_t ts_den_acc = 4;
    uint8_t global_triplet_feel = 0;
    if (version_number < 500 &&
        !gp5._is_null_global_triplet_feel_pre_gp5() &&
        gp5.global_triplet_feel_pre_gp5() != 0) {
        global_triplet_feel = 2; // Triplet 8th
    }
    for (size_t bi = 0; bi < bar_count; ++bi) {
        MasterBarInfo info;
        auto* master = master_bars ? master_bars->at(bi).get() : nullptr;
        uint8_t triplet_feel = 0;
        if (master) {
            if (!master->_is_null_time_sig_numerator()) {
                ts_num_acc = master->time_sig_numerator();
            }
            if (!master->_is_null_time_sig_denominator()) {
                ts_den_acc = master->time_sig_denominator();
            }

            info.repeat_start = (master->flags() & 0x04) != 0;
            if (!master->_is_null_repeat_count_raw()) {
                const int raw = static_cast<int>(master->repeat_count_raw());
                info.repeat_count = raw + (version_number >= 500 ? 0 : 1);
            }
            int alt = 0;
            if (version_number >= 500) {
                if (!master->_is_null_alternate_endings_gp5()) {
                    alt = static_cast<int>(master->alternate_endings_gp5());
                }
            } else if (!master->_is_null_alternate_endings_pre_gp5_mask()) {
                int existent_alternatives = 0;
                bool first = true;
                for (int prev = static_cast<int>(bi) - 1; prev >= 0; --prev) {
                    const auto& prev_info = master_bar_infos[static_cast<size_t>(prev)];
                    if (!first && prev_info.repeat_count > 0) {
                        break;
                    }
                    if (prev_info.repeat_start) {
                        break;
                    }
                    existent_alternatives |= prev_info.alternate_endings;
                    first = false;
                }

                int repeat_alternative = 0;
                const int repeat_mask = static_cast<int>(master->alternate_endings_pre_gp5_mask());
                for (int i = 0; i < 8; ++i) {
                    const int repeating = 1 << i;
                    if (repeat_mask > i && (existent_alternatives & repeating) == 0) {
                        repeat_alternative |= repeating;
                    }
                }
                alt = repeat_alternative;
            }
            info.alternate_endings = alt;

            if (version_number >= 500 && !master->_is_null_triplet_feel_gp5()) {
                const uint8_t tf = master->triplet_feel_gp5();
                switch (tf) {
                    case 1: triplet_feel = 2; break; // Triplet 8th
                    case 2: triplet_feel = 1; break; // Triplet 16th
                    default: triplet_feel = 0; break;
                }
            } else {
                triplet_feel = global_triplet_feel;
            }
        }
        bar_time_sig_num[bi] = ts_num_acc;
        bar_time_sig_den[bi] = ts_den_acc;
        bar_triplet_feel[bi] = triplet_feel;
        master_bar_infos.push_back(info);
    }

    std::vector<int> bar_to_group;
    std::vector<RepeatGroupInfo> repeat_groups = build_repeat_groups(master_bar_infos, bar_to_group);
    std::vector<int> playback_order = build_playback_sequence(master_bar_infos, bar_to_group, repeat_groups);
    if (playback_order.empty() && bar_count > 0) {
        playback_order.reserve(bar_count);
        for (size_t bi = 0; bi < bar_count; ++bi) {
            playback_order.push_back(static_cast<int>(bi));
        }
    }

    uint32_t first_bar_end_tick = 0;
    if (!playback_order.empty()) {
        const int first_bar_raw = playback_order[0];
        if (first_bar_raw >= 0 && static_cast<size_t>(first_bar_raw) < bar_count) {
            const size_t bi = static_cast<size_t>(first_bar_raw);
            const uint8_t ts_num = bar_time_sig_num[bi];
            const uint8_t ts_den = bar_time_sig_den[bi];
            uint32_t bar_duration = 0;
            if (ts_den > 0) {
                bar_duration =
                    static_cast<uint32_t>((static_cast<uint64_t>(kDivision) * 4 * ts_num) / ts_den);
            } else {
                bar_duration = kDivision * 4;
            }
            first_bar_end_tick = bar_duration;
            uint32_t bar_content_duration = 0;
            auto* bar_set = (bar_sets && bi < bar_sets->size()) ? bar_sets->at(bi).get() : nullptr;
            if (bar_set && tracks) {
                for (size_t ti = 0; ti < tracks->size(); ++ti) {
                    if (ti >= bar_set->tracks()->size()) continue;
                    auto* bar_track = bar_set->tracks()->at(ti).get();
                    if (!bar_track) continue;
                    const auto* voices = bar_track->voices();
                    if (!voices) continue;
                    for (size_t vi = 0; vi < voices->size(); ++vi) {
                        auto* voice = voices->at(vi).get();
                        if (!voice || voice->_is_null_beats()) continue;
                        auto* beats = voice->beats();
                        if (!beats || beats->empty()) continue;
                        VoiceTiming timing = compute_voice_timing(
                            beats, 0, bar_triplet_feel[bi], version_number);
                        for (size_t bi2 = 0; bi2 < beats->size(); ++bi2) {
                            uint32_t end_tick = 0;
                            if (bi2 < timing.pre_triplet_start_ticks.size() && bi2 < timing.pre_triplet_ticks.size()) {
                                end_tick = timing.pre_triplet_start_ticks[bi2] + timing.pre_triplet_ticks[bi2];
                            }
                            if (end_tick > bar_content_duration) {
                                bar_content_duration = end_tick;
                            }
                        }
                    }
                }
            }
            if (bar_content_duration > 0 && bar_content_duration < bar_duration) {
                first_bar_end_tick = bar_content_duration;
            }
        }
    }

    uint32_t tick_shift = 0;
    if (!playback_order.empty()) {
        const int first_bar_raw = playback_order[0];
        if (first_bar_raw >= 0 && static_cast<size_t>(first_bar_raw) < bar_count) {
            auto* bar_set = (bar_sets && static_cast<size_t>(first_bar_raw) < bar_sets->size())
                                ? bar_sets->at(static_cast<size_t>(first_bar_raw)).get()
                                : nullptr;
            if (bar_set && tracks) {
                for (size_t ti = 0; ti < tracks->size(); ++ti) {
                    if (ti >= bar_set->tracks()->size()) continue;
                    auto* bar_track = bar_set->tracks()->at(ti).get();
                    if (!bar_track) continue;
                    const auto* voices = bar_track->voices();
                    if (!voices) continue;
                    for (size_t vi = 0; vi < voices->size(); ++vi) {
                        auto* voice = voices->at(vi).get();
                        if (!voice || voice->_is_null_beats()) continue;
                        auto* beats = voice->beats();
                        if (!beats || beats->empty()) continue;
                        auto* first_beat = beats->at(0).get();
                        if (!first_beat) continue;
                        const GraceInfo grace = get_grace_info(first_beat, version_number);
                        if (grace.count > 0 && !grace.on_beat) {
                            const uint32_t grace_note_ticks = grace_note_ticks_for_count(grace.count);
                            const uint32_t total = grace.count * grace_note_ticks;
                            if (total > tick_shift) {
                                tick_shift = total;
                            }
                        }
                    }
                }
            }
        }
    }

    std::vector<TempoEventAbs> tempo_events;
    int tempo_event_order = 0;
    auto add_tempo_event = [&](uint32_t tick, uint32_t bpm) {
        for (auto& ev : tempo_events) {
            if (ev.tick == tick && ev.bpm == bpm) {
                return;
            }
        }
        TempoEventAbs ev;
        ev.tick = tick;
        ev.bpm = bpm;
        ev.order = tempo_event_order++;
        tempo_events.push_back(ev);
    };
    add_tempo_event(0, default_tempo_bpm);

    std::vector<BarTiming> playback_bar_timings(playback_order.size());
    uint32_t pre_bar_start_tick = 0;
    for (size_t pi = 0; pi < playback_order.size(); ++pi) {
        const int bi_raw = playback_order[pi];
        if (bi_raw < 0 || static_cast<size_t>(bi_raw) >= bar_count) {
            playback_bar_timings[pi] = {pre_bar_start_tick, 0};
            continue;
        }
        const size_t bi = static_cast<size_t>(bi_raw);
        uint8_t ts_num = bar_time_sig_num[bi];
        uint8_t ts_den = bar_time_sig_den[bi];
        uint32_t bar_duration = 0;
        if (ts_den > 0) {
            bar_duration = static_cast<uint32_t>((static_cast<uint64_t>(kDivision) * 4 * ts_num) / ts_den);
        } else {
            bar_duration = kDivision * 4;
        }
        uint32_t bar_duration_playback = bar_duration;
        if (pi == 0 && first_bar_end_tick > 0 && first_bar_end_tick < bar_duration) {
            bar_duration_playback = first_bar_end_tick;
        }
        auto* bar_set = (bar_sets && bi < bar_sets->size()) ? bar_sets->at(bi).get() : nullptr;
        if (bar_set && tracks) {
            for (size_t ti = 0; ti < tracks->size(); ++ti) {
                if (ti >= bar_set->tracks()->size()) continue;
                auto* bar_track = bar_set->tracks()->at(ti).get();
                if (!bar_track) continue;
                const auto* voices = bar_track->voices();
                if (!voices) continue;
                for (size_t vi = 0; vi < voices->size(); ++vi) {
                    auto* voice = voices->at(vi).get();
                    if (!voice || voice->_is_null_beats()) continue;
                    auto* beats = voice->beats();
                    if (!beats) continue;
                    VoiceTiming timing = compute_voice_timing(
                        beats, pre_bar_start_tick, bar_triplet_feel[bi], version_number);
                    for (size_t bi2 = 0; bi2 < beats->size(); ++bi2) {
                        auto* beat = beats->at(bi2).get();
                        if (!beat || beat->_is_null_mix_table_change()) continue;
                        auto* mix = beat->mix_table_change();
                        if (mix && mix->tempo() >= 0) {
                            add_tempo_event(
                                timing.play_start_ticks[bi2],
                                static_cast<uint32_t>(mix->tempo()));
                        }
                    }
                }
            }
        }
        playback_bar_timings[pi] = {pre_bar_start_tick, bar_duration_playback};
        pre_bar_start_tick += bar_duration_playback;
    }

    std::sort(tempo_events.begin(), tempo_events.end(), [](const TempoEventAbs& a, const TempoEventAbs& b) {
        if (a.tick != b.tick) return a.tick < b.tick;
        return a.order < b.order;
    });
    for (const auto& tempo_event : tempo_events) {
        uint32_t tempo_tick = apply_tick_shift(tempo_event.tick, tick_shift);
        add_meta_tempo(events, tempo_tick, tempo_event.bpm);
    }

    const auto shift_tick = [&](int64_t tick) {
        return apply_tick_shift(tick, tick_shift);
    };

    std::unordered_set<uint64_t> legato_targets_playback;

    for (size_t pi = 0; pi < playback_order.size(); ++pi) {
        const int bi_raw = playback_order[pi];
        if (bi_raw < 0 || static_cast<size_t>(bi_raw) >= bar_count) {
            continue;
        }
        const size_t bi = static_cast<size_t>(bi_raw);
        if (pi < playback_bar_timings.size()) {
            bar_start_tick = playback_bar_timings[pi].start_tick;
        } else {
            bar_start_tick = 0;
        }
        uint8_t next_ts_num = bar_time_sig_num[bi];
        uint8_t next_ts_den = bar_time_sig_den[bi];

        const bool ts_changed =
            !have_time_sig || next_ts_num != current_ts_num || next_ts_den != current_ts_den;
        if (ts_changed) {
            uint32_t ts_tick = apply_tick_shift(bar_start_tick, tick_shift);
            add_meta_time_sig(events, ts_tick, next_ts_num, next_ts_den);
            current_ts_num = next_ts_num;
            current_ts_den = next_ts_den;
            have_time_sig = true;
        }

        uint32_t bar_duration = 0;
        if (current_ts_den > 0) {
            bar_duration = static_cast<uint32_t>((static_cast<uint64_t>(kDivision) * 4 * current_ts_num) / current_ts_den);
        } else {
            bar_duration = kDivision * 4;
        }
        const uint32_t effective_bar_duration =
            (pi < playback_bar_timings.size() && playback_bar_timings[pi].duration > 0)
                ? playback_bar_timings[pi].duration
                : bar_duration;

        auto* bar_set = (bar_sets && bi < bar_sets->size()) ? bar_sets->at(bi).get() : nullptr;
        if (!bar_set || !tracks) {
            continue;
        }

        for (size_t ti = 0; ti < tracks->size(); ++ti) {
            auto* track = tracks->at(ti).get();
            if (!track) continue;
            if (ti >= bar_set->tracks()->size()) continue;

            auto* bar_track = bar_set->tracks()->at(ti).get();
            if (!bar_track) continue;

            int channel_index = static_cast<int>(track->channel_index_1_based()) - 1;
            if (channel_index < 0) {
                channel_index = static_cast<int>(ti % 16);
            }
            int secondary_index = static_cast<int>(track->effect_channel_index_1_based()) - 1;
            if (secondary_index < 0) {
                secondary_index = channel_index;
            }
            const bool is_percussion = (track->flags() & 0x01) != 0;
            const uint8_t primary_channel = static_cast<uint8_t>(is_percussion ? 9 : (channel_index & 0x0f));
            const uint8_t secondary_channel = static_cast<uint8_t>(is_percussion ? 9 : (secondary_index & 0x0f));

            uint8_t track_volume_cc = 100;
            if (playback_infos &&
                channel_index >= 0 &&
                static_cast<size_t>(channel_index) < playback_infos->size()) {
                const auto* info = playback_infos->at(static_cast<size_t>(channel_index)).get();
                if (info) {
                    const uint8_t volume_raw = info->volume();
                    track_volume_cc = to_channel_short_cc(volume_raw);
                }
            }

            std::vector<int32_t> tuning;
            const auto* tunings_all = track->tunings_all();
            if (tunings_all) {
                const uint32_t string_count = track->string_count();
                for (uint32_t si = 0; si < string_count && si < tunings_all->size(); ++si) {
                    tuning.push_back(tunings_all->at(si));
                }
            }

            const int32_t capo = track->capo();

            const auto* voices = bar_track->voices();
            if (!voices) continue;

            for (size_t vi = 0; vi < voices->size(); ++vi) {
                auto* voice = voices->at(vi).get();
                if (!voice || voice->_is_null_beats()) continue;

                auto* beats = voice->beats();
                if (!beats) continue;
                VoiceTiming timing = compute_voice_timing(
                    beats, bar_start_tick, bar_triplet_feel[bi], version_number);
                auto& beat_play_ticks = timing.play_ticks;
                auto& beat_pre_triplet_ticks = timing.pre_triplet_ticks;
                const auto& beat_play_start_ticks = timing.play_start_ticks;
                const auto& beat_pre_triplet_start_ticks = timing.pre_triplet_start_ticks;
                const auto& beat_grace_total = timing.grace_total;
                const auto& beat_grace_count = timing.grace_count;

                uint32_t steal_from_next_bar = 0;
                if (pi + 1 < playback_order.size()) {
                    auto* next_beats = get_beats_for_playback(
                        playback_order, pi + 1, ti, vi, bar_sets, tracks);
                    if (next_beats && !next_beats->empty()) {
                        const GraceInfo next_grace =
                            get_grace_info(next_beats->at(0).get(), version_number);
                        if (next_grace.count > 0 && !next_grace.on_beat) {
                            const uint32_t grace_note_ticks = grace_note_ticks_for_count(next_grace.count);
                            steal_from_next_bar = next_grace.count * grace_note_ticks;
                        }
                    }
                }
                if (steal_from_next_bar > 0 && !beat_play_ticks.empty() && !beat_pre_triplet_ticks.empty()) {
                    const size_t last = beat_play_ticks.size() - 1;
                    const uint32_t stolen = steal_from_next_bar;
                    beat_play_ticks[last] = (beat_play_ticks[last] > stolen) ? (beat_play_ticks[last] - stolen) : 1u;
                    beat_pre_triplet_ticks[last] =
                        (beat_pre_triplet_ticks[last] > stolen) ? (beat_pre_triplet_ticks[last] - stolen) : 1u;
                }

                std::unordered_set<uint64_t> tie_targets;

                for (size_t bi2 = 0; bi2 < beats->size(); ++bi2) {
                    auto* beat = beats->at(bi2).get();
                    if (!beat) continue;

                    const uint32_t beat_ticks = beat_play_ticks[bi2];
                    const uint32_t voice_tick = beat_play_start_ticks[bi2];
                    const uint32_t voice_tick_shifted = shift_tick(voice_tick);
                    const uint32_t tempo_on_beat_start =
                        tempo_at_tick(tempo_events, beat_play_start_ticks[bi2], default_tempo_bpm);
                    const uint32_t base_tick_shifted = shift_tick(beat_pre_triplet_start_ticks[bi2]);
                    const uint32_t beat_ticks_pre =
                        (bi2 < beat_pre_triplet_ticks.size()) ? beat_pre_triplet_ticks[bi2] : beat_ticks;
                    uint32_t grace_cursor = 0;
                    const uint32_t grace_count = beat_grace_count.size() > bi2 ? beat_grace_count[bi2] : 0;
                    const uint32_t grace_total = beat_grace_total.size() > bi2 ? beat_grace_total[bi2] : 0;
                    const uint32_t grace_note_ticks =
                        grace_count > 0 ? std::max<uint32_t>(1, grace_total / grace_count) : 0;

                    if (!beat->_is_null_mix_table_change()) {
                        auto* mix = beat->mix_table_change();
                        if (mix) {
                            if (mix->instrument() >= 0) {
                                const uint8_t program = clamp7bit(static_cast<int>(mix->instrument()));
                                add_program_change(events, base_tick_shifted, primary_channel, program);
                                if (secondary_channel != primary_channel) {
                                    add_program_change(events, base_tick_shifted, secondary_channel, program);
                                }
                            }
                            if (mix->volume() >= 0) {
                                const uint8_t vol = mix_table_value_to_cc(static_cast<int>(mix->volume()));
                                add_control_change(events, base_tick_shifted, primary_channel, 7, vol);
                                if (secondary_channel != primary_channel) {
                                    add_control_change(events, base_tick_shifted, secondary_channel, 7, vol);
                                }
                            }
                            if (mix->balance() >= 0) {
                                const uint8_t pan = mix_table_value_to_cc(static_cast<int>(mix->balance()));
                                add_control_change(events, base_tick_shifted, primary_channel, 10, pan);
                                if (secondary_channel != primary_channel) {
                                    add_control_change(events, base_tick_shifted, secondary_channel, 10, pan);
                                }
                            }
                        }
                    }

                    const BeatEffectFlags beat_flags = get_beat_effect_flags(beat);
                    const bool beat_vibrato = beat_has_vibrato(version_number, beat);
                    const bool beat_has_rasgueado = (beat_flags.has_flags2 && (beat_flags.flags2 & 0x01) != 0);
                    const bool beat_has_note = beat_has_any_note(beat);
                    std::vector<BendPoint> beat_whammy_points;
                    const uint8_t whammy_channel = (is_percussion ? primary_channel : secondary_channel);
                    if (beat_has_note && !beat->_is_null_beat_effects()) {
                        auto* be = beat->beat_effects();
                        if (be && !be->_is_null_tremolo_bar()) {
                            auto* trem = be->tremolo_bar();
                            if (trem) {
                                beat_whammy_points = build_bend_points(trem);
                            }
                        }
                    }
                    const bool beat_whammy = !beat_whammy_points.empty();
                    bool whammy_emitted = false;

                    bool beat_harmonic_natural = false;
                    bool beat_harmonic_artificial = false;
                    if (!beat->_is_null_beat_effects()) {
                        auto* be = beat->beat_effects();
                        if (be) {
                            if (!be->_is_null_pre_gp4_all_notes_harmonic_natural() && be->pre_gp4_all_notes_harmonic_natural()) {
                                beat_harmonic_natural = true;
                            }
                            if (!be->_is_null_pre_gp4_all_notes_harmonic_artificial() && be->pre_gp4_all_notes_harmonic_artificial()) {
                                beat_harmonic_artificial = true;
                            }
                        }
                    }

                    // Collect notes in string order
                    guitar_pro_5_t::note_t* note_ptrs[7] = {
                        beat->note_0(), beat->note_1(), beat->note_2(),
                        beat->note_3(), beat->note_4(), beat->note_5(),
                        beat->note_6()
                    };
                    int beat_dynamic = -1;
                    for (size_t di = 0; di < 7; ++di) {
                        auto* note = note_ptrs[di];
                        if (!note || note->_is_null_dynamic()) continue;
                        beat_dynamic = static_cast<int>(note->dynamic());
                    }

                    bool has_brush = false;
                    bool brush_down = false;
                    uint32_t brush_duration = 0;
                    std::vector<uint32_t> brush_offsets;
                    if (!is_percussion && !beat->_is_null_beat_effects()) {
                        auto* be = beat->beat_effects();
                        if (be) {
                            uint8_t stroke_up = 0;
                            uint8_t stroke_down = 0;
                            if (!be->_is_null_stroke_up()) {
                                stroke_up = be->stroke_up();
                            }
                            if (!be->_is_null_stroke_down()) {
                                stroke_down = be->stroke_down();
                            }
                            if (stroke_up > 0) {
                                has_brush = true;
                                brush_down = false;
                                brush_duration = stroke_value_to_ticks(stroke_up);
                            } else if (stroke_down > 0) {
                                has_brush = true;
                                brush_down = true;
                                brush_duration = stroke_value_to_ticks(stroke_down);
                            }
                        }
                    }
                    if (has_brush && brush_duration > 0 && !tuning.empty()) {
                        std::vector<bool> string_used(tuning.size(), false);
                        for (size_t si = 0; si < 7 && si < tuning.size(); ++si) {
                            auto* note = note_ptrs[si];
                            if (!note || note->_is_null_fret() || note->fret() < 0) continue;
                            if (!note->_is_null_note_type() && note->note_type() == 2) {
                                continue;
                            }
                            string_used[si] = true;
                        }
                        brush_offsets = build_brush_offsets_for_duration(string_used, brush_duration, brush_down);
                    }

                    const bool has_rasgueado = beat_has_rasgueado && !is_percussion;
                    uint32_t rasgueado_dur0 = 0;
                    uint32_t rasgueado_dur1 = 0;
                    std::vector<uint32_t> rasgueado_offsets_down;
                    std::vector<uint32_t> rasgueado_offsets_up;
                    if (has_rasgueado && !tuning.empty()) {
                        std::vector<bool> string_used(tuning.size(), false);
                        for (size_t si = 0; si < 7 && si < tuning.size(); ++si) {
                            auto* note = note_ptrs[si];
                            if (!note || note->_is_null_fret() || note->fret() < 0) continue;
                            if (!note->_is_null_note_type() && note->note_type() == 2) {
                                continue;
                            }
                            string_used[si] = true;
                        }
                        rasgueado_dur0 = beat_ticks / 2;
                        rasgueado_dur1 = beat_ticks - rasgueado_dur0;
                        rasgueado_offsets_down = build_brush_offsets(string_used, rasgueado_dur0, true);
                        rasgueado_offsets_up = build_brush_offsets(string_used, rasgueado_dur1, false);
                    }

                    for (size_t si = 0; si < 7; ++si) {
                        auto* note = note_ptrs[si];
                        if (!note) continue;
                        const uint64_t target_key = (static_cast<uint64_t>(bi2) << 3) | static_cast<uint64_t>(si);
                        const uint32_t base_start_tick =
                            (bi2 < beat_pre_triplet_start_ticks.size()) ? beat_pre_triplet_start_ticks[bi2] : voice_tick;
                        const uint64_t legato_key = make_legato_key(ti, vi, base_start_tick, si);
                        const bool is_legato_target =
                            (legato_targets_playback.find(legato_key) != legato_targets_playback.end());
                        const bool is_tie_target = (tie_targets.find(target_key) != tie_targets.end());
                        bool is_tie_destination_note = false;
                        if (!note->_is_null_note_type()) {
                            const uint8_t nt = note->note_type();
                            if (nt == 2) { // tie destination
                                is_tie_destination_note = true;
                            }
                        }
                        if (note->_is_null_fret()) {
                            continue;
                        }

                        int fret = note->fret();
                        if (fret < 0) {
                            continue;
                        }

                        int base_pitch = 0;
                        int string_tuning = 0;
                        if (is_percussion) {
                            base_pitch = map_percussion_articulation_to_midi(fret);
                        } else {
                            if (si >= tuning.size()) {
                                continue;
                            }
                            string_tuning = static_cast<int>(tuning[si]) + static_cast<int>(capo);
                            base_pitch = string_tuning + fret;
                        }

                        int harmonic_type = 0;
                        double harmonic_value = 0.0;
                        if (beat_harmonic_natural) {
                            harmonic_type = 1; // Natural
                            harmonic_value = delta_fret_to_harmonic_value(fret);
                        } else if (beat_harmonic_artificial) {
                            harmonic_type = 2; // Artificial
                        }

                        if (!note->_is_null_effects()) {
                            auto* effects = note->effects();
                            if (effects && !effects->_is_null_artificial_harmonic()) {
                                auto* harm = effects->artificial_harmonic();
                                if (harm) {
                                    const uint8_t htype = harm->harmonic_type();
                                    harmonic_type = static_cast<int>(htype);
                                    switch (htype) {
                                        case 1: // natural
                                            harmonic_value = delta_fret_to_harmonic_value(fret);
                                            break;
                                        case 3: // tap
                                            if (!harm->_is_null_tap_fret()) {
                                                harmonic_value = delta_fret_to_harmonic_value(harm->tap_fret());
                                            }
                                            break;
                                        case 4: // pinch
                                        case 5: // semi
                                            harmonic_value = 12.0;
                                            break;
                                        default:
                                            break;
                                    }
                                }
                            }
                        }

                        int pitch = base_pitch;
                        if (harmonic_type != 0 && !is_percussion) {
                            int hp = harmonic_pitch_from_value(harmonic_value);
                            if (harmonic_type == 1) {
                                pitch = string_tuning + hp;
                            } else {
                                pitch = base_pitch + hp;
                            }
                        }

                        pitch = std::max(0, std::min(127, pitch));

                        NoteEffectFlags note_flags = get_note_effect_flags(note);
                        int grace_transition = -1;
                        bool grace_dead = false;
                        if (!note->_is_null_effects()) {
                            auto* effects = note->effects();
                            if (effects && !effects->_is_null_grace()) {
                                auto* g = effects->grace();
                                if (g) {
                                    grace_transition = static_cast<int>(g->transition());
                                    if (version_number >= 500 && !g->_is_null_flags_gp5()) {
                                        const uint8_t grace_flags = g->flags_gp5();
                                        grace_dead = (grace_flags & 0x01) != 0;
                                    }
                                }
                            }
                        }
                        const bool grace_legato_target = (grace_transition == 1);
                        const bool is_hammer_destination =
                            (!is_percussion && note_is_hammer_destination(bi, bi2, si, ti, vi, note, bar_sets));
                        const int velocity_adjustment = compute_velocity_adjustment(note, note_flags, is_percussion);
                        uint8_t velocity;
                        if (!note->_is_null_dynamic()) {
                            velocity = velocity_from_dynamic(note->dynamic(), velocity_adjustment);
                        } else if (beat_dynamic >= 0) {
                            velocity = velocity_from_dynamic(static_cast<int8_t>(beat_dynamic), velocity_adjustment);
                        } else {
                            velocity = velocity_from_dynamic(-1, velocity_adjustment);
                        }
                        if (is_hammer_destination) {
                            velocity = apply_velocity_adjustment(velocity, -1);
                        }

                        if (has_rasgueado && si < rasgueado_offsets_down.size()) {
                            if (is_tie_destination_note || is_tie_target || is_legato_target) {
                                continue;
                            }
                            bool ras_has_bend = false;
                            int ras_bend_value = 0;
                            if (!note->_is_null_effects()) {
                                auto* effects = note->effects();
                                if (effects && !effects->_is_null_bend()) {
                                    const std::vector<BendPoint> ras_points = build_bend_points(effects->bend());
                                    if (!ras_points.empty()) {
                                        ras_has_bend = true;
                                        ras_bend_value = ras_points.front().value;
                                    }
                                }
                            }
                            if (!ras_has_bend && !beat_whammy_points.empty()) {
                                ras_bend_value = beat_whammy_points.front().value;
                            }
                            const uint8_t ras_channel =
                                (ras_has_bend || beat_whammy || beat_vibrato) ? secondary_channel : primary_channel;
                            if (!is_percussion) {
                                add_pitch_bend(
                                    events,
                                    shift_tick(voice_tick),
                                    ras_channel,
                                    pitch_wheel_from_bend_value(ras_bend_value),
                                    0);
                            }
                            const uint32_t ras0 = rasgueado_dur0;
                            const uint32_t ras1 = rasgueado_dur1;
                            const uint32_t off0 = rasgueado_offsets_down[si];
                            const uint32_t off1 = rasgueado_offsets_up[si];
                            if (ras0 > off0) {
                                add_note_on(events, shift_tick(static_cast<int64_t>(voice_tick) + off0), ras_channel, static_cast<uint8_t>(pitch), velocity);
                                add_note_off(events, shift_tick(static_cast<int64_t>(voice_tick) + ras0), ras_channel, static_cast<uint8_t>(pitch));
                            }
                            if (ras1 > off1) {
                                const uint32_t seg_start = voice_tick + ras0;
                                add_note_on(events, shift_tick(static_cast<int64_t>(seg_start) + off1), ras_channel, static_cast<uint8_t>(pitch), velocity);
                                add_note_off(events, shift_tick(static_cast<int64_t>(seg_start) + ras1), ras_channel, static_cast<uint8_t>(pitch));
                            }
                            continue;
                        }

                        const NoteDurationInfo note_duration =
                            compute_note_duration_with_effects(beat_ticks, note, tempo_on_beat_start);
                        const NoteDurationInfo note_duration_pre =
                            (beat_ticks_pre == beat_ticks)
                                ? note_duration
                                : compute_note_duration_with_effects(beat_ticks_pre, note, tempo_on_beat_start);
                        uint32_t note_ticks = note_duration.note_only;
                        const uint32_t base_note_ticks_play = note_ticks;
                        const uint32_t base_note_ticks_pre = note_duration_pre.note_only;
                        uint32_t note_start = voice_tick;
                        const bool is_short_articulation =
                            note_duration.is_dead || note_duration.is_palm_mute || note_duration.is_staccato;

                        if (beat_whammy && !whammy_emitted && !is_percussion) {
                            uint32_t whammy_start_tick = voice_tick;
                            bool is_continued_whammy = false;
                            size_t prev_pi = pi;
                            size_t prev_bi = bi2;
                            guitar_pro_5_t::beat_t* prev_beat = beat;
                            if (get_prev_beat_in_playback(
                                playback_order,
                                prev_pi,
                                prev_bi,
                                ti,
                                vi,
                                bar_sets,
                                tracks,
                                prev_beat)) {
                                if (beat_has_whammy(prev_beat)) {
                                    is_continued_whammy = true;
                                }
                            }
                            if (!beat_whammy_points.empty()) {
                                if (beat_whammy_points.front().value > 0 && whammy_start_tick > 0 && !is_continued_whammy) {
                                    whammy_start_tick -= 1;
                                }
                                add_bend_curve(
                                    events,
                                    shift_tick(whammy_start_tick),
                                    note_duration.note_only,
                                    whammy_channel,
                                    beat_whammy_points,
                                    tempo_on_beat_start);
                            }
                            whammy_emitted = true;
                        }

                        std::vector<BendPoint> bend_points;
                        std::vector<BendPoint> slide_points;
                        bool has_bend = false;
                        bool has_slide = false;
                        bool is_legato_origin = false;
                        uint32_t slide_curve_ticks = base_note_ticks_play;
                        uint32_t legato_extended_ticks = base_note_ticks_pre;
                        SlideOutType slide_out = SlideOutType::None;
                        bool has_trill = false;
                        bool has_tremolo_picking = false;
                        bool has_grace = false;
                        guitar_pro_5_t::grace_effect_t* grace = nullptr;
                        guitar_pro_5_t::trill_effect_t* trill = nullptr;
                        guitar_pro_5_t::tremolo_picking_effect_t* tremolo = nullptr;

                        if (!note->_is_null_effects()) {
                            auto* effects = note->effects();
                            if (effects && !effects->_is_null_bend()) {
                                bend_points = build_bend_points(effects->bend());
                                has_bend = !bend_points.empty();
                            }

                            SlideInType slide_in = SlideInType::None;
                            bool slide_from_flag = false;
                            if (effects) {
                                if (!effects->_is_null_slide()) {
                                    auto* slide = effects->slide();
                                    if (slide) {
                                        parse_slide_type(static_cast<int>(gp5.version()->version_number()), slide->slide_type(), slide_out, slide_in);
                                        slide_from_flag = true;
                                    }
                                } else if (!effects->_is_null_pre_gp4_slide_shift_flag() && effects->pre_gp4_slide_shift_flag()) {
                                    slide_out = SlideOutType::Shift;
                                    slide_from_flag = true;
                                }
                            }

                            if (slide_from_flag) {
                                int target_pitch = -1;
                                SlideTargetInfo target_info;
                                if (slide_out == SlideOutType::Shift || slide_out == SlideOutType::Legato) {
                                    target_info = find_slide_target_in_playback(
                                        playback_order, pi, ti, vi, bi2, si, voice_tick,
                                        bar_sets, tracks, bar_triplet_feel, playback_bar_timings, version_number,
                                        tuning, capo, is_percussion);
                                    if (target_info.found) {
                                        target_pitch = target_info.pitch;
                                    } else {
                                        // alphaTab disables shift/legato slide if no target is found.
                                        slide_out = SlideOutType::None;
                                    }
                                }
                                slide_points = build_slide_points(slide_in, slide_out, pitch, target_pitch);
                                has_slide = !slide_points.empty();

                                if (slide_out == SlideOutType::Legato && target_info.found) {
                                    const uint32_t origin_base_tick =
                                        (bi2 < beat_pre_triplet_start_ticks.size()) ? beat_pre_triplet_start_ticks[bi2] : voice_tick;
                                    const uint32_t target_voice_tick = target_info.base_start_tick;
                                    const uint64_t target_legato_key =
                                        make_legato_key(ti, vi, target_voice_tick, si);
                                    legato_targets_playback.insert(target_legato_key);
                                    const uint32_t target_tempo =
                                        tempo_at_tick(tempo_events, target_info.base_start_tick, default_tempo_bpm);
                                    const NoteDurationInfo target_duration =
                                        compute_note_duration_with_effects(
                                            target_info.beat_ticks, target_info.note, target_tempo);
                                    const uint32_t target_note_ticks = target_duration.note_only;
                                    const uint32_t target_end_tick = target_voice_tick + target_note_ticks;
                                    if (target_end_tick > origin_base_tick) {
                                        legato_extended_ticks = target_end_tick - origin_base_tick;
                                        is_legato_origin = true;
                                    }
                                }
                            }

                            if (effects && !effects->_is_null_trill()) {
                                trill = effects->trill();
                                has_trill = (trill != nullptr);
                            }
                            if (effects && !effects->_is_null_tremolo_picking()) {
                                tremolo = effects->tremolo_picking();
                                has_tremolo_picking = (tremolo != nullptr);
                            }
                            if (effects && !effects->_is_null_grace()) {
                                grace = effects->grace();
                                has_grace = (grace != nullptr);
                            }
                        }

                        // tie extension (only for non-tie destinations)
                        TieExtensionInfo tie_info;
                        uint32_t tie_extended_ticks = base_note_ticks_play;
                        uint32_t note_ticks_until_tie_or_slide = base_note_ticks_play;
                        uint32_t note_ticks_effect = base_note_ticks_play;
                        if (!is_short_articulation && !is_tie_destination_note && !is_tie_target && !is_legato_target) {
                            tie_info = compute_tie_extension(
                                beats, beat_play_ticks, beat_play_start_ticks, beat_pre_triplet_start_ticks, bi2, si, tie_targets,
                                version_number, base_note_ticks_play,
                                playback_order, pi, ti, vi, bar_sets, tracks,
                                &tempo_events, default_tempo_bpm, bar_triplet_feel, playback_bar_timings);
                            if (tie_info.extra_ticks > 0) {
                                tie_extended_ticks = base_note_ticks_play + tie_info.extra_ticks;
                                note_ticks_until_tie_or_slide = tie_extended_ticks;
                            }
                        }
                        if (is_legato_origin) {
                            note_ticks_until_tie_or_slide = legato_extended_ticks;
                        }
                        note_ticks = note_ticks_until_tie_or_slide;

                        if (has_bend && !is_short_articulation && !is_tie_destination_note && !is_tie_target && !is_legato_target) {
                            const uint32_t bend_extra_ticks = compute_bend_extension_ticks(
                                pi,
                                bi2,
                                ti,
                                vi,
                                si,
                                version_number,
                                base_note_ticks_play,
                                playback_order,
                                bar_sets,
                                tracks,
                                &tempo_events,
                                default_tempo_bpm,
                                bar_triplet_feel,
                                playback_bar_timings);
                            if (bend_extra_ticks > 0) {
                                const uint32_t extended = base_note_ticks_play + bend_extra_ticks;
                                note_ticks_effect = (extended > note_ticks_until_tie_or_slide)
                                                        ? note_ticks_until_tie_or_slide
                                                        : extended;
                            }
                        }

                        // let ring extension (stringed, non-tie/legato targets)
                        if (!is_short_articulation && (note_flags.flags & 0x08) != 0 && !is_percussion &&
                            !is_tie_destination_note && !is_tie_target && !is_legato_target) {
                            const uint32_t let_ring_ticks = compute_let_ring_extension(
                                beats,
                                beat_play_ticks,
                                beat_play_start_ticks,
                                bi2,
                                si,
                                bar_start_tick,
                                effective_bar_duration);
                            if (let_ring_ticks > note_ticks) {
                                note_ticks = let_ring_ticks;
                            }
                        }
                        if (is_legato_origin && legato_extended_ticks > note_ticks_until_tie_or_slide) {
                            note_ticks_until_tie_or_slide = legato_extended_ticks;
                            if (note_ticks < note_ticks_until_tie_or_slide) {
                                note_ticks = note_ticks_until_tie_or_slide;
                            }
                        }
                        if (has_slide && slide_out != SlideOutType::Legato) {
                            slide_curve_ticks = note_ticks_until_tie_or_slide;
                        }

                        uint32_t brush_offset = 0;
                        if (!is_percussion && !brush_offsets.empty() && si < brush_offsets.size()) {
                            brush_offset = brush_offsets[si];
                        }
                        int64_t note_ticks_signed = static_cast<int64_t>(note_ticks);
                        int64_t note_ticks_until_tie_signed = static_cast<int64_t>(note_ticks_until_tie_or_slide);
                        int64_t base_note_ticks_play_signed = static_cast<int64_t>(base_note_ticks_play);
                        int64_t note_ticks_effect_signed = static_cast<int64_t>(note_ticks_effect);
                        int64_t tie_extended_ticks_signed = static_cast<int64_t>(tie_extended_ticks);
                        int64_t legato_extended_ticks_signed = static_cast<int64_t>(legato_extended_ticks);
                        int64_t slide_curve_ticks_signed = static_cast<int64_t>(slide_curve_ticks);
                        if (brush_offset > 0) {
                            note_start += brush_offset;
                            note_ticks_signed -= static_cast<int64_t>(brush_offset);
                            note_ticks_until_tie_signed -= static_cast<int64_t>(brush_offset);
                            base_note_ticks_play_signed -= static_cast<int64_t>(brush_offset);
                            note_ticks_effect_signed -= static_cast<int64_t>(brush_offset);
                            tie_extended_ticks_signed -= static_cast<int64_t>(brush_offset);
                            legato_extended_ticks_signed -= static_cast<int64_t>(brush_offset);
                            slide_curve_ticks_signed -= static_cast<int64_t>(brush_offset);
                            auto clamp_ticks = [](int64_t value) -> uint32_t {
                                return (value > 0) ? static_cast<uint32_t>(value) : 0u;
                            };
                            note_ticks = clamp_ticks(note_ticks_signed);
                            note_ticks_until_tie_or_slide = clamp_ticks(note_ticks_until_tie_signed);
                            const uint32_t base_note_ticks_play_clamped = clamp_ticks(base_note_ticks_play_signed);
                            note_ticks_effect = clamp_ticks(note_ticks_effect_signed);
                            tie_extended_ticks = clamp_ticks(tie_extended_ticks_signed);
                            legato_extended_ticks = clamp_ticks(legato_extended_ticks_signed);
                            slide_curve_ticks = clamp_ticks(slide_curve_ticks_signed);
                            if (note_ticks < note_ticks_until_tie_or_slide) {
                                note_ticks = note_ticks_until_tie_or_slide;
                            }
                            note_ticks_signed = static_cast<int64_t>(note_ticks);
                            base_note_ticks_play_signed = static_cast<int64_t>(base_note_ticks_play_clamped);
                        }

                        bool needs_secondary = has_bend || beat_whammy || beat_vibrato;
                        if (tie_info.needs_secondary) {
                            needs_secondary = true;
                        }
                        const TieChainSecondaryInfo tie_chain_info =
                            analyze_tie_chain_secondary(
                                note, beat, pi, bi2, ti, vi, si, version_number,
                                playback_order, bar_sets, tracks);
                        if (tie_chain_info.has_chain && tie_chain_info.needs_secondary) {
                            needs_secondary = true;
                        }
                        const uint8_t note_channel = needs_secondary ? secondary_channel : primary_channel;

                        if (!is_percussion && !is_tie_destination_note && !is_legato_target && !grace_legato_target) {
                            int initial_bend_value = 0;
                            if (has_bend && !bend_points.empty()) {
                                initial_bend_value = bend_points.front().value;
                            } else if (!beat_whammy_points.empty()) {
                                initial_bend_value = beat_whammy_points.front().value;
                            }
                            add_pitch_bend(
                                events,
                                shift_tick(note_start),
                                note_channel,
                                pitch_wheel_from_bend_value(initial_bend_value),
                                0);
                        }

                        if (has_grace && grace && !is_percussion) {
                            const int grace_fret = grace->fret();
                            if (grace_fret >= 0 && si < tuning.size()) {
                                const uint32_t grace_ticks =
                                    (grace_note_ticks > 0) ? grace_note_ticks : std::min<uint32_t>(120, beat_ticks / 2);
                                uint32_t grace_ticks_effective = grace_ticks;
                                if (grace_dead) {
                                    grace_ticks_effective =
                                        apply_static_duration_ms(grace_ticks_effective, tempo_on_beat_start, 30);
                                }
                                int64_t grace_start_base = 0;
                                if (grace_total > 0) {
                                    grace_start_base = static_cast<int64_t>(note_start) - static_cast<int64_t>(grace_total);
                                } else if (note_start > grace_ticks_effective) {
                                    grace_start_base =
                                        static_cast<int64_t>(note_start) - static_cast<int64_t>(grace_ticks_effective);
                                }
                                const int64_t grace_start =
                                    grace_start_base + static_cast<int64_t>((grace_note_ticks > 0) ? grace_cursor : 0);
                                if (grace_note_ticks > 0) {
                                    grace_cursor += grace_note_ticks;
                                }
                                int grace_pitch = static_cast<int>(tuning[si]) + static_cast<int>(capo) + grace_fret;
                                grace_pitch = std::max(0, std::min(127, grace_pitch));
                                uint8_t grace_vel = velocity_from_dynamic(grace->dynamic());
                                const int64_t grace_end =
                                    grace_legato_target
                                        ? (static_cast<int64_t>(note_start) + static_cast<int64_t>(note_ticks_until_tie_or_slide))
                                        : static_cast<int64_t>(note_start);
                                add_note_on(events, shift_tick(grace_start), note_channel, static_cast<uint8_t>(grace_pitch), grace_vel);
                                add_note_off(events, shift_tick(grace_end), note_channel, static_cast<uint8_t>(grace_pitch));
                                if (grace_transition == 1) {
                                    std::vector<BendPoint> grace_slide_points =
                                        build_slide_points(SlideInType::None, SlideOutType::Legato, grace_pitch, pitch);
                                    if (!grace_slide_points.empty()) {
                                        add_bend_curve(
                                            events,
                                            shift_tick(grace_start),
                                            grace_ticks_effective,
                                            note_channel,
                                            grace_slide_points,
                                            tempo_on_beat_start);
                                    }
                                }
                            }
                        }

                        if (has_trill && trill && !is_percussion && si < tuning.size()) {
                            int trill_pitch = static_cast<int>(tuning[si]) + static_cast<int>(capo) + trill->trill_fret();
                            trill_pitch = std::max(0, std::min(127, trill_pitch));
                            uint32_t trill_step = 120;
                            if (trill->trill_speed() == 1) {
                                trill_step = kDivision / 4;
                            } else if (trill->trill_speed() == 2) {
                                trill_step = kDivision / 8;
                            } else if (trill->trill_speed() == 3) {
                                trill_step = kDivision / 16;
                            }
                            bool toggle = false;
                            uint32_t t = 0;
                            while (t < note_ticks_until_tie_or_slide) {
                                const uint32_t len = std::min<uint32_t>(trill_step, note_ticks_until_tie_or_slide - t);
                                const uint8_t p = toggle ? static_cast<uint8_t>(trill_pitch) : static_cast<uint8_t>(pitch);
                                add_note_on(events, shift_tick(static_cast<int64_t>(note_start) + t), note_channel, p, velocity);
                                add_note_off(events, shift_tick(static_cast<int64_t>(note_start) + t + len), note_channel, p);
                                toggle = !toggle;
                                t += len;
                            }
                            continue;
                        }

                        if (has_tremolo_picking && tremolo) {
                            int marks = tremolo->marks();
                            if (marks > 0) {
                                uint32_t trem_base = beat_ticks;
                                if (trem_base == 0) {
                                    trem_base = note_ticks;
                                }
                                const uint32_t trem_step = std::max<uint32_t>(1, trem_base >> marks);
                                uint32_t t = 0;
                                while (t < note_ticks_until_tie_or_slide) {
                                    const uint32_t len = std::min<uint32_t>(trem_step, note_ticks_until_tie_or_slide - t);
                                    add_note_on(events, shift_tick(static_cast<int64_t>(note_start) + t), note_channel, static_cast<uint8_t>(pitch), velocity);
                                    add_note_off(events, shift_tick(static_cast<int64_t>(note_start) + t + len), note_channel, static_cast<uint8_t>(pitch));
                                    t += len;
                                }
                                continue;
                            }
                        }

                        if (has_bend) {
                            uint32_t bend_start_tick = note_start;
                            if (!bend_points.empty() && bend_points.front().value > 0 &&
                                !is_tie_destination_note && !is_tie_target && bend_start_tick > 0) {
                                bend_start_tick -= 1;
                            }
                            add_bend_curve(
                                events,
                                shift_tick(bend_start_tick),
                                note_ticks_effect,
                                note_channel,
                                bend_points,
                                tempo_on_beat_start);
                        } else if (has_slide) {
                            add_bend_curve(
                                events,
                                shift_tick(note_start),
                                slide_curve_ticks,
                                note_channel,
                                slide_points,
                                tempo_on_beat_start);
                        } else {
                            bool note_vibrato = (note_flags.has_flags2 && (note_flags.flags2 & 0x40) != 0);
                            int vibrato_base = 0;
                            guitar_pro_5_t::note_t* tie_origin = nullptr;
                            if (is_tie_destination_note) {
                                tie_origin = find_tie_origin_note(beats, bi2, si);
                                if (tie_origin) {
                                    const NoteEffectFlags origin_flags = get_note_effect_flags(tie_origin);
                                    if (origin_flags.has_flags2 && (origin_flags.flags2 & 0x40) != 0) {
                                        note_vibrato = true;
                                    }
                                    auto* origin_effects = tie_origin->effects();
                                    if (origin_effects && !origin_effects->_is_null_bend()) {
                                        std::vector<BendPoint> origin_bend = build_bend_points(origin_effects->bend());
                                        if (!origin_bend.empty()) {
                                            vibrato_base = origin_bend.back().value;
                                        }
                                    }
                                }
                            }
                            if (note_vibrato && !is_percussion) {
                                add_vibrato(
                                    events,
                                    shift_tick(note_start),
                                    note_ticks_effect,
                                    note_channel,
                                    kNoteVibratoSlightAmplitude,
                                    kNoteVibratoSlightLength,
                                    vibrato_base);
                            }
                        }

                        if (!is_tie_destination_note && !is_tie_target && !is_legato_target && !grace_legato_target) {
                            add_note_on(events, shift_tick(note_start), note_channel, static_cast<uint8_t>(pitch), velocity);
                            const int64_t note_off_tick_signed =
                                static_cast<int64_t>(note_start) +
                                (is_legato_origin ? legato_extended_ticks_signed : note_ticks_signed);
                            add_note_off(events, shift_tick(note_off_tick_signed), note_channel, static_cast<uint8_t>(pitch));
                        }
                    }

                    if ((beat_flags.flags & 0x10) != 0) {
                        add_fade_steps(events, voice_tick_shifted, beat_ticks, primary_channel, 0, track_volume_cc);
                        if (secondary_channel != primary_channel) {
                            add_fade_steps(events, voice_tick_shifted, beat_ticks, secondary_channel, 0, track_volume_cc);
                        }
                    }
                    if (beat_vibrato && !is_percussion) {
                        const uint32_t beat_vibrato_ticks = beat_ticks;
                        add_vibrato(
                            events,
                            voice_tick_shifted,
                            beat_vibrato_ticks,
                            secondary_channel,
                            kBeatVibratoSlightAmplitude,
                            kBeatVibratoSlightLength,
                            0);
                    }
                }
            }
        }

    }

    try {
        write_midi_file(output_path, std::move(events));
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << "\n";
        return 1;
    }

    return 0;
}
