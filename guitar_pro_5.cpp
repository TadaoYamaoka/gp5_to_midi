// This is a generated file! Please edit source .ksy file and use kaitai-struct-compiler to rebuild

#include "guitar_pro_5.h"

guitar_pro_5_t::guitar_pro_5_t(kaitai::kstream* p__io, kaitai::kstruct* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root ? p__root : this;
    m_version = nullptr;
    m_score_info = nullptr;
    m_lyrics = nullptr;
    m_page_setup = nullptr;
    m_tempo_label = nullptr;
    m_playback_infos = nullptr;
    m_directions = nullptr;
    m_master_bars = nullptr;
    m_tracks = nullptr;
    m_bars = nullptr;
    _read();
}

void guitar_pro_5_t::_read() {
    m_version = std::unique_ptr<gp_version_t>(new gp_version_t(30, m__io, this, m__root));
    m_score_info = std::unique_ptr<score_information_t>(new score_information_t(m__io, this, m__root));
    n_global_triplet_feel_pre_gp5 = true;
    if (version()->version_number() < 500) {
        n_global_triplet_feel_pre_gp5 = false;
        m_global_triplet_feel_pre_gp5 = m__io->read_u1();
    }
    n_lyrics = true;
    if (version()->version_number() >= 400) {
        n_lyrics = false;
        m_lyrics = std::unique_ptr<lyrics_block_t>(new lyrics_block_t(m__io, this, m__root));
    }
    n_rse_master_settings = true;
    if (version()->version_number() >= 510) {
        n_rse_master_settings = false;
        m_rse_master_settings = m__io->read_bytes(19);
    }
    n_page_setup = true;
    if (version()->version_number() >= 500) {
        n_page_setup = false;
        m_page_setup = std::unique_ptr<page_setup_block_t>(new page_setup_block_t(m__io, this, m__root));
    }
    n_tempo_label = true;
    if (version()->version_number() >= 500) {
        n_tempo_label = false;
        m_tempo_label = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
    }
    m_tempo = m__io->read_u4le();
    n_hide_tempo = true;
    if (version()->version_number() >= 510) {
        n_hide_tempo = false;
        m_hide_tempo = m__io->read_u1();
    }
    m_key_signature_and_octave_raw = m__io->read_u4le();
    n_octave_extra = true;
    if (version()->version_number() >= 400) {
        n_octave_extra = false;
        m_octave_extra = m__io->read_u1();
    }
    m_playback_infos = std::unique_ptr<playback_information_block_t>(new playback_information_block_t(m__io, this, m__root));
    n_directions = true;
    if (version()->version_number() >= 500) {
        n_directions = false;
        m_directions = std::unique_ptr<directions_block_t>(new directions_block_t(m__io, this, m__root));
    }
    m_bar_count = m__io->read_u4le();
    m_track_count = m__io->read_u4le();
    m_master_bars = std::unique_ptr<std::vector<std::unique_ptr<master_bar_t>>>(new std::vector<std::unique_ptr<master_bar_t>>());
    const int l_master_bars = bar_count();
    for (int i = 0; i < l_master_bars; i++) {
        m_master_bars->push_back(std::move(std::unique_ptr<master_bar_t>(new master_bar_t(m__io, this, m__root))));
    }
    m_tracks = std::unique_ptr<std::vector<std::unique_ptr<track_t>>>(new std::vector<std::unique_ptr<track_t>>());
    const int l_tracks = track_count();
    for (int i = 0; i < l_tracks; i++) {
        m_tracks->push_back(std::move(std::unique_ptr<track_t>(new track_t(m__io, this, m__root))));
    }
    m_bars = std::unique_ptr<std::vector<std::unique_ptr<bar_set_t>>>(new std::vector<std::unique_ptr<bar_set_t>>());
    const int l_bars = bar_count();
    for (int i = 0; i < l_bars; i++) {
        m_bars->push_back(std::move(std::unique_ptr<bar_set_t>(new bar_set_t(m__io, this, m__root))));
    }
    m_remaining = m__io->read_bytes_full();
}

guitar_pro_5_t::~guitar_pro_5_t() {
    _clean_up();
}

void guitar_pro_5_t::_clean_up() {
    if (!n_global_triplet_feel_pre_gp5) {
    }
    if (!n_lyrics) {
    }
    if (!n_rse_master_settings) {
    }
    if (!n_page_setup) {
    }
    if (!n_tempo_label) {
    }
    if (!n_hide_tempo) {
    }
    if (!n_octave_extra) {
    }
    if (!n_directions) {
    }
}

guitar_pro_5_t::artificial_harmonic_effect_t::artificial_harmonic_effect_t(kaitai::kstream* p__io, guitar_pro_5_t::note_effects_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    _read();
}

void guitar_pro_5_t::artificial_harmonic_effect_t::_read() {
    m_harmonic_type = m__io->read_u1();
    n_harmonic_tone = true;
    if ( ((_root()->version()->version_number() >= 500) && (harmonic_type() == 2)) ) {
        n_harmonic_tone = false;
        m_harmonic_tone = m__io->read_u1();
    }
    n_harmonic_key = true;
    if ( ((_root()->version()->version_number() >= 500) && (harmonic_type() == 2)) ) {
        n_harmonic_key = false;
        m_harmonic_key = m__io->read_u1();
    }
    n_harmonic_octave_offset = true;
    if ( ((_root()->version()->version_number() >= 500) && (harmonic_type() == 2)) ) {
        n_harmonic_octave_offset = false;
        m_harmonic_octave_offset = m__io->read_u1();
    }
    n_tap_fret = true;
    if ( ((_root()->version()->version_number() >= 500) && (harmonic_type() == 3)) ) {
        n_tap_fret = false;
        m_tap_fret = m__io->read_u1();
    }
}

guitar_pro_5_t::artificial_harmonic_effect_t::~artificial_harmonic_effect_t() {
    _clean_up();
}

void guitar_pro_5_t::artificial_harmonic_effect_t::_clean_up() {
    if (!n_harmonic_tone) {
    }
    if (!n_harmonic_key) {
    }
    if (!n_harmonic_octave_offset) {
    }
    if (!n_tap_fret) {
    }
}

guitar_pro_5_t::bar_for_track_t::bar_for_track_t(track_t* p_track, kaitai::kstream* p__io, guitar_pro_5_t::bar_set_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_track = p_track;
    m_voices = nullptr;
    f_has_both_voices_guess_bits01 = false;
    f_has_voice_1_guess_bit0 = false;
    f_has_voice_2_guess_bit1 = false;
    f_voice_count = false;
    f_voice_header_bit_0 = false;
    f_voice_header_bit_1 = false;
    f_voice_header_bit_2 = false;
    f_voice_header_bit_3 = false;
    f_voice_header_bit_4 = false;
    f_voice_header_bit_5 = false;
    f_voice_header_bit_6 = false;
    f_voice_header_bit_7 = false;
    f_voice_header_high_nibble = false;
    f_voice_header_is_zero = false;
    f_voice_header_low_nibble = false;
    _read();
}

void guitar_pro_5_t::bar_for_track_t::_read() {
    n_voice_header_gp5 = true;
    if (_root()->version()->version_number() >= 500) {
        n_voice_header_gp5 = false;
        m_voice_header_gp5 = m__io->read_u1();
    }
    m_voices = std::unique_ptr<std::vector<std::unique_ptr<voice_t>>>(new std::vector<std::unique_ptr<voice_t>>());
    const int l_voices = voice_count();
    for (int i = 0; i < l_voices; i++) {
        m_voices->push_back(std::move(std::unique_ptr<voice_t>(new voice_t(track(), m__io, this, m__root))));
    }
}

guitar_pro_5_t::bar_for_track_t::~bar_for_track_t() {
    _clean_up();
}

void guitar_pro_5_t::bar_for_track_t::_clean_up() {
    if (!n_voice_header_gp5) {
    }
}

bool guitar_pro_5_t::bar_for_track_t::has_both_voices_guess_bits01() {
    if (f_has_both_voices_guess_bits01)
        return m_has_both_voices_guess_bits01;
    f_has_both_voices_guess_bits01 = true;
    n_has_both_voices_guess_bits01 = true;
    if (_root()->version()->version_number() >= 500) {
        n_has_both_voices_guess_bits01 = false;
        m_has_both_voices_guess_bits01 =  ((has_voice_1_guess_bit0()) && (has_voice_2_guess_bit1())) ;
    }
    return m_has_both_voices_guess_bits01;
}

bool guitar_pro_5_t::bar_for_track_t::has_voice_1_guess_bit0() {
    if (f_has_voice_1_guess_bit0)
        return m_has_voice_1_guess_bit0;
    f_has_voice_1_guess_bit0 = true;
    n_has_voice_1_guess_bit0 = true;
    if (_root()->version()->version_number() >= 500) {
        n_has_voice_1_guess_bit0 = false;
        m_has_voice_1_guess_bit0 = (voice_header_gp5() & 1) != 0;
    }
    return m_has_voice_1_guess_bit0;
}

bool guitar_pro_5_t::bar_for_track_t::has_voice_2_guess_bit1() {
    if (f_has_voice_2_guess_bit1)
        return m_has_voice_2_guess_bit1;
    f_has_voice_2_guess_bit1 = true;
    n_has_voice_2_guess_bit1 = true;
    if (_root()->version()->version_number() >= 500) {
        n_has_voice_2_guess_bit1 = false;
        m_has_voice_2_guess_bit1 = (voice_header_gp5() & 2) != 0;
    }
    return m_has_voice_2_guess_bit1;
}

int8_t guitar_pro_5_t::bar_for_track_t::voice_count() {
    if (f_voice_count)
        return m_voice_count;
    f_voice_count = true;
    m_voice_count = ((_root()->version()->version_number() >= 500) ? (2) : (1));
    return m_voice_count;
}

bool guitar_pro_5_t::bar_for_track_t::voice_header_bit_0() {
    if (f_voice_header_bit_0)
        return m_voice_header_bit_0;
    f_voice_header_bit_0 = true;
    n_voice_header_bit_0 = true;
    if (_root()->version()->version_number() >= 500) {
        n_voice_header_bit_0 = false;
        m_voice_header_bit_0 = (voice_header_gp5() & 1) != 0;
    }
    return m_voice_header_bit_0;
}

bool guitar_pro_5_t::bar_for_track_t::voice_header_bit_1() {
    if (f_voice_header_bit_1)
        return m_voice_header_bit_1;
    f_voice_header_bit_1 = true;
    n_voice_header_bit_1 = true;
    if (_root()->version()->version_number() >= 500) {
        n_voice_header_bit_1 = false;
        m_voice_header_bit_1 = (voice_header_gp5() & 2) != 0;
    }
    return m_voice_header_bit_1;
}

bool guitar_pro_5_t::bar_for_track_t::voice_header_bit_2() {
    if (f_voice_header_bit_2)
        return m_voice_header_bit_2;
    f_voice_header_bit_2 = true;
    n_voice_header_bit_2 = true;
    if (_root()->version()->version_number() >= 500) {
        n_voice_header_bit_2 = false;
        m_voice_header_bit_2 = (voice_header_gp5() & 4) != 0;
    }
    return m_voice_header_bit_2;
}

bool guitar_pro_5_t::bar_for_track_t::voice_header_bit_3() {
    if (f_voice_header_bit_3)
        return m_voice_header_bit_3;
    f_voice_header_bit_3 = true;
    n_voice_header_bit_3 = true;
    if (_root()->version()->version_number() >= 500) {
        n_voice_header_bit_3 = false;
        m_voice_header_bit_3 = (voice_header_gp5() & 8) != 0;
    }
    return m_voice_header_bit_3;
}

bool guitar_pro_5_t::bar_for_track_t::voice_header_bit_4() {
    if (f_voice_header_bit_4)
        return m_voice_header_bit_4;
    f_voice_header_bit_4 = true;
    n_voice_header_bit_4 = true;
    if (_root()->version()->version_number() >= 500) {
        n_voice_header_bit_4 = false;
        m_voice_header_bit_4 = (voice_header_gp5() & 16) != 0;
    }
    return m_voice_header_bit_4;
}

bool guitar_pro_5_t::bar_for_track_t::voice_header_bit_5() {
    if (f_voice_header_bit_5)
        return m_voice_header_bit_5;
    f_voice_header_bit_5 = true;
    n_voice_header_bit_5 = true;
    if (_root()->version()->version_number() >= 500) {
        n_voice_header_bit_5 = false;
        m_voice_header_bit_5 = (voice_header_gp5() & 32) != 0;
    }
    return m_voice_header_bit_5;
}

bool guitar_pro_5_t::bar_for_track_t::voice_header_bit_6() {
    if (f_voice_header_bit_6)
        return m_voice_header_bit_6;
    f_voice_header_bit_6 = true;
    n_voice_header_bit_6 = true;
    if (_root()->version()->version_number() >= 500) {
        n_voice_header_bit_6 = false;
        m_voice_header_bit_6 = (voice_header_gp5() & 64) != 0;
    }
    return m_voice_header_bit_6;
}

bool guitar_pro_5_t::bar_for_track_t::voice_header_bit_7() {
    if (f_voice_header_bit_7)
        return m_voice_header_bit_7;
    f_voice_header_bit_7 = true;
    n_voice_header_bit_7 = true;
    if (_root()->version()->version_number() >= 500) {
        n_voice_header_bit_7 = false;
        m_voice_header_bit_7 = (voice_header_gp5() & 128) != 0;
    }
    return m_voice_header_bit_7;
}

int32_t guitar_pro_5_t::bar_for_track_t::voice_header_high_nibble() {
    if (f_voice_header_high_nibble)
        return m_voice_header_high_nibble;
    f_voice_header_high_nibble = true;
    n_voice_header_high_nibble = true;
    if (_root()->version()->version_number() >= 500) {
        n_voice_header_high_nibble = false;
        m_voice_header_high_nibble = voice_header_gp5() >> 4 & 15;
    }
    return m_voice_header_high_nibble;
}

bool guitar_pro_5_t::bar_for_track_t::voice_header_is_zero() {
    if (f_voice_header_is_zero)
        return m_voice_header_is_zero;
    f_voice_header_is_zero = true;
    n_voice_header_is_zero = true;
    if (_root()->version()->version_number() >= 500) {
        n_voice_header_is_zero = false;
        m_voice_header_is_zero = voice_header_gp5() == 0;
    }
    return m_voice_header_is_zero;
}

int32_t guitar_pro_5_t::bar_for_track_t::voice_header_low_nibble() {
    if (f_voice_header_low_nibble)
        return m_voice_header_low_nibble;
    f_voice_header_low_nibble = true;
    n_voice_header_low_nibble = true;
    if (_root()->version()->version_number() >= 500) {
        n_voice_header_low_nibble = false;
        m_voice_header_low_nibble = voice_header_gp5() & 15;
    }
    return m_voice_header_low_nibble;
}

guitar_pro_5_t::bar_set_t::bar_set_t(kaitai::kstream* p__io, guitar_pro_5_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_tracks = nullptr;
    _read();
}

void guitar_pro_5_t::bar_set_t::_read() {
    m_tracks = std::unique_ptr<std::vector<std::unique_ptr<bar_for_track_t>>>(new std::vector<std::unique_ptr<bar_for_track_t>>());
    const int l_tracks = _root()->track_count();
    for (int i = 0; i < l_tracks; i++) {
        m_tracks->push_back(std::move(std::unique_ptr<bar_for_track_t>(new bar_for_track_t(_root()->tracks()->at(i).get(), m__io, this, m__root))));
    }
}

guitar_pro_5_t::bar_set_t::~bar_set_t() {
    _clean_up();
}

void guitar_pro_5_t::bar_set_t::_clean_up() {
}

guitar_pro_5_t::beat_t::beat_t(track_t* p_track, kaitai::kstream* p__io, guitar_pro_5_t::voice_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_track = p_track;
    m_chord = nullptr;
    m_text = nullptr;
    m_beat_effects = nullptr;
    m_mix_table_change = nullptr;
    m_note_0 = nullptr;
    m_note_1 = nullptr;
    m_note_2 = nullptr;
    m_note_3 = nullptr;
    m_note_4 = nullptr;
    m_note_5 = nullptr;
    m_note_6 = nullptr;
    f_flags2_break_beams = false;
    f_flags2_break_secondary_beams_flag = false;
    f_flags2_force_beams = false;
    f_flags2_force_beams_down = false;
    f_flags2_force_beams_up = false;
    f_flags2_ottava_15ma = false;
    f_flags2_ottava_15mb = false;
    f_flags2_ottava_8va = false;
    f_flags2_ottava_8vb = false;
    f_flags2_unknown_0x0080 = false;
    f_flags2_unknown_0x0200 = false;
    f_flags2_unknown_0x0400 = false;
    f_flags2_unknown_0x1000 = false;
    f_flags2_unknown_0x2000 = false;
    f_flags2_unknown_0x4000 = false;
    f_flags2_unknown_0x8000 = false;
    f_ottava_code = false;
    _read();
}

void guitar_pro_5_t::beat_t::_read() {
    m_flags = m__io->read_u1();
    n_beat_type = true;
    if ((flags() & 64) != 0) {
        n_beat_type = false;
        m_beat_type = m__io->read_u1();
    }
    m_duration = m__io->read_s1();
    n_tuplet_numerator = true;
    if ((flags() & 32) != 0) {
        n_tuplet_numerator = false;
        m_tuplet_numerator = m__io->read_u4le();
    }
    n_chord = true;
    if ((flags() & 2) != 0) {
        n_chord = false;
        m_chord = std::unique_ptr<chord_t>(new chord_t(m__io, this, m__root));
    }
    n_text = true;
    if ((flags() & 4) != 0) {
        n_text = false;
        m_text = std::unique_ptr<gp_string_int_unused_t>(new gp_string_int_unused_t(m__io, this, m__root));
    }
    n_beat_effects = true;
    if ((flags() & 8) != 0) {
        n_beat_effects = false;
        m_beat_effects = std::unique_ptr<beat_effects_t>(new beat_effects_t(m__io, this, m__root));
    }
    n_mix_table_change = true;
    if ((flags() & 16) != 0) {
        n_mix_table_change = false;
        m_mix_table_change = std::unique_ptr<mix_table_change_t>(new mix_table_change_t(m__io, this, m__root));
    }
    m_string_flags = m__io->read_u1();
    n_note_0 = true;
    if ( ((track()->string_count() > 0) && ((string_flags() & 1 << 6) != 0)) ) {
        n_note_0 = false;
        m_note_0 = std::unique_ptr<note_t>(new note_t(m__io, this, m__root));
    }
    n_note_1 = true;
    if ( ((track()->string_count() > 1) && ((string_flags() & 1 << 5) != 0)) ) {
        n_note_1 = false;
        m_note_1 = std::unique_ptr<note_t>(new note_t(m__io, this, m__root));
    }
    n_note_2 = true;
    if ( ((track()->string_count() > 2) && ((string_flags() & 1 << 4) != 0)) ) {
        n_note_2 = false;
        m_note_2 = std::unique_ptr<note_t>(new note_t(m__io, this, m__root));
    }
    n_note_3 = true;
    if ( ((track()->string_count() > 3) && ((string_flags() & 1 << 3) != 0)) ) {
        n_note_3 = false;
        m_note_3 = std::unique_ptr<note_t>(new note_t(m__io, this, m__root));
    }
    n_note_4 = true;
    if ( ((track()->string_count() > 4) && ((string_flags() & 1 << 2) != 0)) ) {
        n_note_4 = false;
        m_note_4 = std::unique_ptr<note_t>(new note_t(m__io, this, m__root));
    }
    n_note_5 = true;
    if ( ((track()->string_count() > 5) && ((string_flags() & 1 << 1) != 0)) ) {
        n_note_5 = false;
        m_note_5 = std::unique_ptr<note_t>(new note_t(m__io, this, m__root));
    }
    n_note_6 = true;
    if ( ((track()->string_count() > 6) && ((string_flags() & 1 << 0) != 0)) ) {
        n_note_6 = false;
        m_note_6 = std::unique_ptr<note_t>(new note_t(m__io, this, m__root));
    }
    n_flags2_gp5 = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_gp5 = false;
        m_flags2_gp5 = m__io->read_u2le();
    }
    n_break_secondary_beams = true;
    if ( ((_root()->version()->version_number() >= 500) && ((flags2_gp5() & 2048) != 0)) ) {
        n_break_secondary_beams = false;
        m_break_secondary_beams = m__io->read_u1();
    }
}

guitar_pro_5_t::beat_t::~beat_t() {
    _clean_up();
}

void guitar_pro_5_t::beat_t::_clean_up() {
    if (!n_beat_type) {
    }
    if (!n_tuplet_numerator) {
    }
    if (!n_chord) {
    }
    if (!n_text) {
    }
    if (!n_beat_effects) {
    }
    if (!n_mix_table_change) {
    }
    if (!n_note_0) {
    }
    if (!n_note_1) {
    }
    if (!n_note_2) {
    }
    if (!n_note_3) {
    }
    if (!n_note_4) {
    }
    if (!n_note_5) {
    }
    if (!n_note_6) {
    }
    if (!n_flags2_gp5) {
    }
    if (!n_break_secondary_beams) {
    }
}

bool guitar_pro_5_t::beat_t::flags2_break_beams() {
    if (f_flags2_break_beams)
        return m_flags2_break_beams;
    f_flags2_break_beams = true;
    n_flags2_break_beams = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_break_beams = false;
        m_flags2_break_beams = (flags2_gp5() & 1) != 0;
    }
    return m_flags2_break_beams;
}

bool guitar_pro_5_t::beat_t::flags2_break_secondary_beams_flag() {
    if (f_flags2_break_secondary_beams_flag)
        return m_flags2_break_secondary_beams_flag;
    f_flags2_break_secondary_beams_flag = true;
    n_flags2_break_secondary_beams_flag = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_break_secondary_beams_flag = false;
        m_flags2_break_secondary_beams_flag = (flags2_gp5() & 2048) != 0;
    }
    return m_flags2_break_secondary_beams_flag;
}

bool guitar_pro_5_t::beat_t::flags2_force_beams() {
    if (f_flags2_force_beams)
        return m_flags2_force_beams;
    f_flags2_force_beams = true;
    n_flags2_force_beams = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_force_beams = false;
        m_flags2_force_beams = (flags2_gp5() & 4) != 0;
    }
    return m_flags2_force_beams;
}

bool guitar_pro_5_t::beat_t::flags2_force_beams_down() {
    if (f_flags2_force_beams_down)
        return m_flags2_force_beams_down;
    f_flags2_force_beams_down = true;
    n_flags2_force_beams_down = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_force_beams_down = false;
        m_flags2_force_beams_down = (flags2_gp5() & 2) != 0;
    }
    return m_flags2_force_beams_down;
}

bool guitar_pro_5_t::beat_t::flags2_force_beams_up() {
    if (f_flags2_force_beams_up)
        return m_flags2_force_beams_up;
    f_flags2_force_beams_up = true;
    n_flags2_force_beams_up = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_force_beams_up = false;
        m_flags2_force_beams_up = (flags2_gp5() & 8) != 0;
    }
    return m_flags2_force_beams_up;
}

bool guitar_pro_5_t::beat_t::flags2_ottava_15ma() {
    if (f_flags2_ottava_15ma)
        return m_flags2_ottava_15ma;
    f_flags2_ottava_15ma = true;
    n_flags2_ottava_15ma = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_ottava_15ma = false;
        m_flags2_ottava_15ma = (flags2_gp5() & 64) != 0;
    }
    return m_flags2_ottava_15ma;
}

bool guitar_pro_5_t::beat_t::flags2_ottava_15mb() {
    if (f_flags2_ottava_15mb)
        return m_flags2_ottava_15mb;
    f_flags2_ottava_15mb = true;
    n_flags2_ottava_15mb = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_ottava_15mb = false;
        m_flags2_ottava_15mb = (flags2_gp5() & 256) != 0;
    }
    return m_flags2_ottava_15mb;
}

bool guitar_pro_5_t::beat_t::flags2_ottava_8va() {
    if (f_flags2_ottava_8va)
        return m_flags2_ottava_8va;
    f_flags2_ottava_8va = true;
    n_flags2_ottava_8va = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_ottava_8va = false;
        m_flags2_ottava_8va = (flags2_gp5() & 16) != 0;
    }
    return m_flags2_ottava_8va;
}

bool guitar_pro_5_t::beat_t::flags2_ottava_8vb() {
    if (f_flags2_ottava_8vb)
        return m_flags2_ottava_8vb;
    f_flags2_ottava_8vb = true;
    n_flags2_ottava_8vb = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_ottava_8vb = false;
        m_flags2_ottava_8vb = (flags2_gp5() & 32) != 0;
    }
    return m_flags2_ottava_8vb;
}

bool guitar_pro_5_t::beat_t::flags2_unknown_0x0080() {
    if (f_flags2_unknown_0x0080)
        return m_flags2_unknown_0x0080;
    f_flags2_unknown_0x0080 = true;
    n_flags2_unknown_0x0080 = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_unknown_0x0080 = false;
        m_flags2_unknown_0x0080 = (flags2_gp5() & 128) != 0;
    }
    return m_flags2_unknown_0x0080;
}

bool guitar_pro_5_t::beat_t::flags2_unknown_0x0200() {
    if (f_flags2_unknown_0x0200)
        return m_flags2_unknown_0x0200;
    f_flags2_unknown_0x0200 = true;
    n_flags2_unknown_0x0200 = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_unknown_0x0200 = false;
        m_flags2_unknown_0x0200 = (flags2_gp5() & 512) != 0;
    }
    return m_flags2_unknown_0x0200;
}

bool guitar_pro_5_t::beat_t::flags2_unknown_0x0400() {
    if (f_flags2_unknown_0x0400)
        return m_flags2_unknown_0x0400;
    f_flags2_unknown_0x0400 = true;
    n_flags2_unknown_0x0400 = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_unknown_0x0400 = false;
        m_flags2_unknown_0x0400 = (flags2_gp5() & 1024) != 0;
    }
    return m_flags2_unknown_0x0400;
}

bool guitar_pro_5_t::beat_t::flags2_unknown_0x1000() {
    if (f_flags2_unknown_0x1000)
        return m_flags2_unknown_0x1000;
    f_flags2_unknown_0x1000 = true;
    n_flags2_unknown_0x1000 = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_unknown_0x1000 = false;
        m_flags2_unknown_0x1000 = (flags2_gp5() & 4096) != 0;
    }
    return m_flags2_unknown_0x1000;
}

bool guitar_pro_5_t::beat_t::flags2_unknown_0x2000() {
    if (f_flags2_unknown_0x2000)
        return m_flags2_unknown_0x2000;
    f_flags2_unknown_0x2000 = true;
    n_flags2_unknown_0x2000 = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_unknown_0x2000 = false;
        m_flags2_unknown_0x2000 = (flags2_gp5() & 8192) != 0;
    }
    return m_flags2_unknown_0x2000;
}

bool guitar_pro_5_t::beat_t::flags2_unknown_0x4000() {
    if (f_flags2_unknown_0x4000)
        return m_flags2_unknown_0x4000;
    f_flags2_unknown_0x4000 = true;
    n_flags2_unknown_0x4000 = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_unknown_0x4000 = false;
        m_flags2_unknown_0x4000 = (flags2_gp5() & 16384) != 0;
    }
    return m_flags2_unknown_0x4000;
}

bool guitar_pro_5_t::beat_t::flags2_unknown_0x8000() {
    if (f_flags2_unknown_0x8000)
        return m_flags2_unknown_0x8000;
    f_flags2_unknown_0x8000 = true;
    n_flags2_unknown_0x8000 = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_unknown_0x8000 = false;
        m_flags2_unknown_0x8000 = (flags2_gp5() & 32768) != 0;
    }
    return m_flags2_unknown_0x8000;
}

std::string guitar_pro_5_t::beat_t::ottava_code() {
    if (f_ottava_code)
        return m_ottava_code;
    f_ottava_code = true;
    n_ottava_code = true;
    if (_root()->version()->version_number() >= 500) {
        n_ottava_code = false;
        m_ottava_code = ((flags2_ottava_8va()) ? (std::string("8va")) : (((flags2_ottava_8vb()) ? (std::string("8vb")) : (((flags2_ottava_15ma()) ? (std::string("15ma")) : (((flags2_ottava_15mb()) ? (std::string("15mb")) : (std::string("")))))))));
    }
    return m_ottava_code;
}

guitar_pro_5_t::beat_effects_t::beat_effects_t(kaitai::kstream* p__io, guitar_pro_5_t::beat_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_tremolo_bar = nullptr;
    f_pre_gp4_all_notes_harmonic_artificial = false;
    f_pre_gp4_all_notes_harmonic_natural = false;
    f_stroke_down = false;
    f_stroke_up = false;
    _read();
}

void guitar_pro_5_t::beat_effects_t::_read() {
    m_flags = m__io->read_u1();
    n_flags2 = true;
    if (_root()->version()->version_number() >= 400) {
        n_flags2 = false;
        m_flags2 = m__io->read_u1();
    }
    n_slap_pop = true;
    if ((flags() & 32) != 0) {
        n_slap_pop = false;
        m_slap_pop = m__io->read_s1();
    }
    n_slap_pop_padding_pre_gp4 = true;
    if ( ((_root()->version()->version_number() < 400) && ((flags() & 32) != 0)) ) {
        n_slap_pop_padding_pre_gp4 = false;
        m_slap_pop_padding_pre_gp4 = m__io->read_bytes(4);
    }
    n_tremolo_bar = true;
    if ( ((_root()->version()->version_number() >= 400) && ((flags2() & 4) != 0)) ) {
        n_tremolo_bar = false;
        m_tremolo_bar = std::unique_ptr<bend_effect_t>(new bend_effect_t(m__io, this, m__root));
    }
    n_stroke_down_pre_gp5 = true;
    if ( ((_root()->version()->version_number() < 500) && ((flags() & 64) != 0)) ) {
        n_stroke_down_pre_gp5 = false;
        m_stroke_down_pre_gp5 = m__io->read_u1();
    }
    n_stroke_up_pre_gp5 = true;
    if ( ((_root()->version()->version_number() < 500) && ((flags() & 64) != 0)) ) {
        n_stroke_up_pre_gp5 = false;
        m_stroke_up_pre_gp5 = m__io->read_u1();
    }
    n_stroke_up_gp5 = true;
    if ( ((_root()->version()->version_number() >= 500) && ((flags() & 64) != 0)) ) {
        n_stroke_up_gp5 = false;
        m_stroke_up_gp5 = m__io->read_u1();
    }
    n_stroke_down_gp5 = true;
    if ( ((_root()->version()->version_number() >= 500) && ((flags() & 64) != 0)) ) {
        n_stroke_down_gp5 = false;
        m_stroke_down_gp5 = m__io->read_u1();
    }
    n_pick_stroke = true;
    if ( ((_root()->version()->version_number() >= 400) && ((flags2() & 2) != 0)) ) {
        n_pick_stroke = false;
        m_pick_stroke = m__io->read_s1();
    }
}

guitar_pro_5_t::beat_effects_t::~beat_effects_t() {
    _clean_up();
}

void guitar_pro_5_t::beat_effects_t::_clean_up() {
    if (!n_flags2) {
    }
    if (!n_slap_pop) {
    }
    if (!n_slap_pop_padding_pre_gp4) {
    }
    if (!n_tremolo_bar) {
    }
    if (!n_stroke_down_pre_gp5) {
    }
    if (!n_stroke_up_pre_gp5) {
    }
    if (!n_stroke_up_gp5) {
    }
    if (!n_stroke_down_gp5) {
    }
    if (!n_pick_stroke) {
    }
}

bool guitar_pro_5_t::beat_effects_t::pre_gp4_all_notes_harmonic_artificial() {
    if (f_pre_gp4_all_notes_harmonic_artificial)
        return m_pre_gp4_all_notes_harmonic_artificial;
    f_pre_gp4_all_notes_harmonic_artificial = true;
    n_pre_gp4_all_notes_harmonic_artificial = true;
    if (_root()->version()->version_number() < 400) {
        n_pre_gp4_all_notes_harmonic_artificial = false;
        m_pre_gp4_all_notes_harmonic_artificial = (flags() & 8) != 0;
    }
    return m_pre_gp4_all_notes_harmonic_artificial;
}

bool guitar_pro_5_t::beat_effects_t::pre_gp4_all_notes_harmonic_natural() {
    if (f_pre_gp4_all_notes_harmonic_natural)
        return m_pre_gp4_all_notes_harmonic_natural;
    f_pre_gp4_all_notes_harmonic_natural = true;
    n_pre_gp4_all_notes_harmonic_natural = true;
    if (_root()->version()->version_number() < 400) {
        n_pre_gp4_all_notes_harmonic_natural = false;
        m_pre_gp4_all_notes_harmonic_natural = (flags() & 4) != 0;
    }
    return m_pre_gp4_all_notes_harmonic_natural;
}

uint8_t guitar_pro_5_t::beat_effects_t::stroke_down() {
    if (f_stroke_down)
        return m_stroke_down;
    f_stroke_down = true;
    n_stroke_down = true;
    if ((flags() & 64) != 0) {
        n_stroke_down = false;
        m_stroke_down = ((_root()->version()->version_number() < 500) ? (stroke_down_pre_gp5()) : (stroke_down_gp5()));
    }
    return m_stroke_down;
}

uint8_t guitar_pro_5_t::beat_effects_t::stroke_up() {
    if (f_stroke_up)
        return m_stroke_up;
    f_stroke_up = true;
    n_stroke_up = true;
    if ((flags() & 64) != 0) {
        n_stroke_up = false;
        m_stroke_up = ((_root()->version()->version_number() < 500) ? (stroke_up_pre_gp5()) : (stroke_up_gp5()));
    }
    return m_stroke_up;
}

guitar_pro_5_t::bend_effect_t::bend_effect_t(kaitai::kstream* p__io, kaitai::kstruct* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_points = nullptr;
    _read();
}

void guitar_pro_5_t::bend_effect_t::_read() {
    m_effect_type = m__io->read_u1();
    m_value = m__io->read_s4le();
    m_point_count = m__io->read_u4le();
    n_points = true;
    if (point_count() > 0) {
        n_points = false;
        m_points = std::unique_ptr<std::vector<std::unique_ptr<bend_point_t>>>(new std::vector<std::unique_ptr<bend_point_t>>());
        const int l_points = point_count();
        for (int i = 0; i < l_points; i++) {
            m_points->push_back(std::move(std::unique_ptr<bend_point_t>(new bend_point_t(m__io, this, m__root))));
        }
    }
}

guitar_pro_5_t::bend_effect_t::~bend_effect_t() {
    _clean_up();
}

void guitar_pro_5_t::bend_effect_t::_clean_up() {
    if (!n_points) {
    }
}

guitar_pro_5_t::bend_point_t::bend_point_t(kaitai::kstream* p__io, guitar_pro_5_t::bend_effect_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_vibrato = nullptr;
    _read();
}

void guitar_pro_5_t::bend_point_t::_read() {
    m_offset = m__io->read_s4le();
    m_value_raw = m__io->read_s4le();
    m_vibrato = std::unique_ptr<gp_bool_t>(new gp_bool_t(m__io, this, m__root));
}

guitar_pro_5_t::bend_point_t::~bend_point_t() {
    _clean_up();
}

void guitar_pro_5_t::bend_point_t::_clean_up() {
}

guitar_pro_5_t::chord_t::chord_t(kaitai::kstream* p__io, guitar_pro_5_t::beat_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_chord_block_gp5 = nullptr;
    m_chord_block_legacy = nullptr;
    _read();
}

void guitar_pro_5_t::chord_t::_read() {
    n_chord_block_gp5 = true;
    if (_root()->version()->version_number() >= 500) {
        n_chord_block_gp5 = false;
        m_chord_block_gp5 = std::unique_ptr<chord_gp5_t>(new chord_gp5_t(m__io, this, m__root));
    }
    n_chord_block_legacy = true;
    if (_root()->version()->version_number() < 500) {
        n_chord_block_legacy = false;
        m_chord_block_legacy = std::unique_ptr<chord_legacy_t>(new chord_legacy_t(m__io, this, m__root));
    }
}

guitar_pro_5_t::chord_t::~chord_t() {
    _clean_up();
}

void guitar_pro_5_t::chord_t::_clean_up() {
    if (!n_chord_block_gp5) {
    }
    if (!n_chord_block_legacy) {
    }
}

guitar_pro_5_t::chord_gp5_t::chord_gp5_t(kaitai::kstream* p__io, guitar_pro_5_t::chord_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_name = nullptr;
    m_frets = nullptr;
    m_barre_frets_raw = nullptr;
    f_barre_fret_0 = false;
    f_barre_fret_1 = false;
    f_barre_fret_2 = false;
    f_barre_fret_3 = false;
    f_barre_fret_4 = false;
    f_name_str = false;
    f_number_of_barres_clamped = false;
    _read();
}

void guitar_pro_5_t::chord_gp5_t::_read() {
    m_header_skip = m__io->read_bytes(17);
    m_name = std::unique_ptr<gp_string_byte_length_t>(new gp_string_byte_length_t(21, m__io, this, m__root));
    m_skip_after_name = m__io->read_bytes(4);
    m_first_fret = m__io->read_s4le();
    m_frets = std::unique_ptr<std::vector<int32_t>>(new std::vector<int32_t>());
    const int l_frets = 7;
    for (int i = 0; i < l_frets; i++) {
        m_frets->push_back(std::move(m__io->read_s4le()));
    }
    m_number_of_barres = m__io->read_u1();
    m_barre_frets_raw = std::unique_ptr<std::vector<uint8_t>>(new std::vector<uint8_t>());
    const int l_barre_frets_raw = 5;
    for (int i = 0; i < l_barre_frets_raw; i++) {
        m_barre_frets_raw->push_back(std::move(m__io->read_u1()));
    }
    m_skip_tail = m__io->read_bytes(26);
}

guitar_pro_5_t::chord_gp5_t::~chord_gp5_t() {
    _clean_up();
}

void guitar_pro_5_t::chord_gp5_t::_clean_up() {
}

uint8_t guitar_pro_5_t::chord_gp5_t::barre_fret_0() {
    if (f_barre_fret_0)
        return m_barre_fret_0;
    f_barre_fret_0 = true;
    n_barre_fret_0 = true;
    if (number_of_barres_clamped() > 0) {
        n_barre_fret_0 = false;
        m_barre_fret_0 = barre_frets_raw()->at(0);
    }
    return m_barre_fret_0;
}

uint8_t guitar_pro_5_t::chord_gp5_t::barre_fret_1() {
    if (f_barre_fret_1)
        return m_barre_fret_1;
    f_barre_fret_1 = true;
    n_barre_fret_1 = true;
    if (number_of_barres_clamped() > 1) {
        n_barre_fret_1 = false;
        m_barre_fret_1 = barre_frets_raw()->at(1);
    }
    return m_barre_fret_1;
}

uint8_t guitar_pro_5_t::chord_gp5_t::barre_fret_2() {
    if (f_barre_fret_2)
        return m_barre_fret_2;
    f_barre_fret_2 = true;
    n_barre_fret_2 = true;
    if (number_of_barres_clamped() > 2) {
        n_barre_fret_2 = false;
        m_barre_fret_2 = barre_frets_raw()->at(2);
    }
    return m_barre_fret_2;
}

uint8_t guitar_pro_5_t::chord_gp5_t::barre_fret_3() {
    if (f_barre_fret_3)
        return m_barre_fret_3;
    f_barre_fret_3 = true;
    n_barre_fret_3 = true;
    if (number_of_barres_clamped() > 3) {
        n_barre_fret_3 = false;
        m_barre_fret_3 = barre_frets_raw()->at(3);
    }
    return m_barre_fret_3;
}

uint8_t guitar_pro_5_t::chord_gp5_t::barre_fret_4() {
    if (f_barre_fret_4)
        return m_barre_fret_4;
    f_barre_fret_4 = true;
    n_barre_fret_4 = true;
    if (number_of_barres_clamped() > 4) {
        n_barre_fret_4 = false;
        m_barre_fret_4 = barre_frets_raw()->at(4);
    }
    return m_barre_fret_4;
}

std::string guitar_pro_5_t::chord_gp5_t::name_str() {
    if (f_name_str)
        return m_name_str;
    f_name_str = true;
    m_name_str = name()->value();
    return m_name_str;
}

uint8_t guitar_pro_5_t::chord_gp5_t::number_of_barres_clamped() {
    if (f_number_of_barres_clamped)
        return m_number_of_barres_clamped;
    f_number_of_barres_clamped = true;
    m_number_of_barres_clamped = ((number_of_barres() > 5) ? (5) : (number_of_barres()));
    return m_number_of_barres_clamped;
}

guitar_pro_5_t::chord_legacy_t::chord_legacy_t(kaitai::kstream* p__io, guitar_pro_5_t::chord_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_gp4_extended = nullptr;
    m_gp3_extended = nullptr;
    m_compact = nullptr;
    _read();
}

void guitar_pro_5_t::chord_legacy_t::_read() {
    m_format_flag = m__io->read_u1();
    n_gp4_extended = true;
    if ( ((format_flag() != 0) && (_root()->version()->version_number() >= 400)) ) {
        n_gp4_extended = false;
        m_gp4_extended = std::unique_ptr<chord_legacy_gp4_t>(new chord_legacy_gp4_t(m__io, this, m__root));
    }
    n_gp3_extended = true;
    if ( ((format_flag() != 0) && (_root()->version()->version_number() < 400)) ) {
        n_gp3_extended = false;
        m_gp3_extended = std::unique_ptr<chord_legacy_gp3_t>(new chord_legacy_gp3_t(m__io, this, m__root));
    }
    n_compact = true;
    if (format_flag() == 0) {
        n_compact = false;
        m_compact = std::unique_ptr<chord_legacy_compact_t>(new chord_legacy_compact_t(m__io, this, m__root));
    }
}

guitar_pro_5_t::chord_legacy_t::~chord_legacy_t() {
    _clean_up();
}

void guitar_pro_5_t::chord_legacy_t::_clean_up() {
    if (!n_gp4_extended) {
    }
    if (!n_gp3_extended) {
    }
    if (!n_compact) {
    }
}

guitar_pro_5_t::chord_legacy_compact_t::chord_legacy_compact_t(kaitai::kstream* p__io, guitar_pro_5_t::chord_legacy_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_name = nullptr;
    m_frets = nullptr;
    f_name_str = false;
    f_string_count_for_version = false;
    _read();
}

void guitar_pro_5_t::chord_legacy_compact_t::_read() {
    m_name = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
    m_first_fret = m__io->read_s4le();
    n_frets = true;
    if (first_fret() > 0) {
        n_frets = false;
        m_frets = std::unique_ptr<std::vector<int32_t>>(new std::vector<int32_t>());
        const int l_frets = string_count_for_version();
        for (int i = 0; i < l_frets; i++) {
            m_frets->push_back(std::move(m__io->read_s4le()));
        }
    }
}

guitar_pro_5_t::chord_legacy_compact_t::~chord_legacy_compact_t() {
    _clean_up();
}

void guitar_pro_5_t::chord_legacy_compact_t::_clean_up() {
    if (!n_frets) {
    }
}

std::string guitar_pro_5_t::chord_legacy_compact_t::name_str() {
    if (f_name_str)
        return m_name_str;
    f_name_str = true;
    m_name_str = name()->value();
    return m_name_str;
}

int8_t guitar_pro_5_t::chord_legacy_compact_t::string_count_for_version() {
    if (f_string_count_for_version)
        return m_string_count_for_version;
    f_string_count_for_version = true;
    m_string_count_for_version = ((_root()->version()->version_number() >= 406) ? (7) : (6));
    return m_string_count_for_version;
}

guitar_pro_5_t::chord_legacy_gp3_t::chord_legacy_gp3_t(kaitai::kstream* p__io, guitar_pro_5_t::chord_legacy_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_name = nullptr;
    m_frets = nullptr;
    f_name_str = false;
    _read();
}

void guitar_pro_5_t::chord_legacy_gp3_t::_read() {
    m_header_skip = m__io->read_bytes(25);
    m_name = std::unique_ptr<gp_string_byte_length_t>(new gp_string_byte_length_t(34, m__io, this, m__root));
    m_first_fret = m__io->read_s4le();
    m_frets = std::unique_ptr<std::vector<int32_t>>(new std::vector<int32_t>());
    const int l_frets = 6;
    for (int i = 0; i < l_frets; i++) {
        m_frets->push_back(std::move(m__io->read_s4le()));
    }
    m_tail_skip = m__io->read_bytes(36);
}

guitar_pro_5_t::chord_legacy_gp3_t::~chord_legacy_gp3_t() {
    _clean_up();
}

void guitar_pro_5_t::chord_legacy_gp3_t::_clean_up() {
}

std::string guitar_pro_5_t::chord_legacy_gp3_t::name_str() {
    if (f_name_str)
        return m_name_str;
    f_name_str = true;
    m_name_str = name()->value();
    return m_name_str;
}

guitar_pro_5_t::chord_legacy_gp4_t::chord_legacy_gp4_t(kaitai::kstream* p__io, guitar_pro_5_t::chord_legacy_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_name = nullptr;
    m_frets = nullptr;
    m_barre_frets_raw = nullptr;
    f_barre_fret_0 = false;
    f_barre_fret_1 = false;
    f_barre_fret_2 = false;
    f_barre_fret_3 = false;
    f_barre_fret_4 = false;
    f_name_str = false;
    f_number_of_barres_clamped = false;
    _read();
}

void guitar_pro_5_t::chord_legacy_gp4_t::_read() {
    m_header_skip = m__io->read_bytes(16);
    m_name = std::unique_ptr<gp_string_byte_length_t>(new gp_string_byte_length_t(21, m__io, this, m__root));
    m_skip_after_name = m__io->read_bytes(4);
    m_first_fret = m__io->read_s4le();
    m_frets = std::unique_ptr<std::vector<int32_t>>(new std::vector<int32_t>());
    const int l_frets = 7;
    for (int i = 0; i < l_frets; i++) {
        m_frets->push_back(std::move(m__io->read_s4le()));
    }
    m_number_of_barres = m__io->read_u1();
    m_barre_frets_raw = std::unique_ptr<std::vector<uint8_t>>(new std::vector<uint8_t>());
    const int l_barre_frets_raw = 5;
    for (int i = 0; i < l_barre_frets_raw; i++) {
        m_barre_frets_raw->push_back(std::move(m__io->read_u1()));
    }
    m_tail_skip = m__io->read_bytes(26);
}

guitar_pro_5_t::chord_legacy_gp4_t::~chord_legacy_gp4_t() {
    _clean_up();
}

void guitar_pro_5_t::chord_legacy_gp4_t::_clean_up() {
}

uint8_t guitar_pro_5_t::chord_legacy_gp4_t::barre_fret_0() {
    if (f_barre_fret_0)
        return m_barre_fret_0;
    f_barre_fret_0 = true;
    n_barre_fret_0 = true;
    if (number_of_barres_clamped() > 0) {
        n_barre_fret_0 = false;
        m_barre_fret_0 = barre_frets_raw()->at(0);
    }
    return m_barre_fret_0;
}

uint8_t guitar_pro_5_t::chord_legacy_gp4_t::barre_fret_1() {
    if (f_barre_fret_1)
        return m_barre_fret_1;
    f_barre_fret_1 = true;
    n_barre_fret_1 = true;
    if (number_of_barres_clamped() > 1) {
        n_barre_fret_1 = false;
        m_barre_fret_1 = barre_frets_raw()->at(1);
    }
    return m_barre_fret_1;
}

uint8_t guitar_pro_5_t::chord_legacy_gp4_t::barre_fret_2() {
    if (f_barre_fret_2)
        return m_barre_fret_2;
    f_barre_fret_2 = true;
    n_barre_fret_2 = true;
    if (number_of_barres_clamped() > 2) {
        n_barre_fret_2 = false;
        m_barre_fret_2 = barre_frets_raw()->at(2);
    }
    return m_barre_fret_2;
}

uint8_t guitar_pro_5_t::chord_legacy_gp4_t::barre_fret_3() {
    if (f_barre_fret_3)
        return m_barre_fret_3;
    f_barre_fret_3 = true;
    n_barre_fret_3 = true;
    if (number_of_barres_clamped() > 3) {
        n_barre_fret_3 = false;
        m_barre_fret_3 = barre_frets_raw()->at(3);
    }
    return m_barre_fret_3;
}

uint8_t guitar_pro_5_t::chord_legacy_gp4_t::barre_fret_4() {
    if (f_barre_fret_4)
        return m_barre_fret_4;
    f_barre_fret_4 = true;
    n_barre_fret_4 = true;
    if (number_of_barres_clamped() > 4) {
        n_barre_fret_4 = false;
        m_barre_fret_4 = barre_frets_raw()->at(4);
    }
    return m_barre_fret_4;
}

std::string guitar_pro_5_t::chord_legacy_gp4_t::name_str() {
    if (f_name_str)
        return m_name_str;
    f_name_str = true;
    m_name_str = name()->value();
    return m_name_str;
}

uint8_t guitar_pro_5_t::chord_legacy_gp4_t::number_of_barres_clamped() {
    if (f_number_of_barres_clamped)
        return m_number_of_barres_clamped;
    f_number_of_barres_clamped = true;
    m_number_of_barres_clamped = ((number_of_barres() > 5) ? (5) : (number_of_barres()));
    return m_number_of_barres_clamped;
}

guitar_pro_5_t::directions_block_t::directions_block_t(kaitai::kstream* p__io, guitar_pro_5_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_direction_indices = nullptr;
    _read();
}

void guitar_pro_5_t::directions_block_t::_read() {
    m_direction_indices = std::unique_ptr<std::vector<int16_t>>(new std::vector<int16_t>());
    const int l_direction_indices = 19;
    for (int i = 0; i < l_direction_indices; i++) {
        m_direction_indices->push_back(std::move(m__io->read_s2le()));
    }
    m_unknown_after_directions = m__io->read_bytes(4);
}

guitar_pro_5_t::directions_block_t::~directions_block_t() {
    _clean_up();
}

void guitar_pro_5_t::directions_block_t::_clean_up() {
}

guitar_pro_5_t::gp_bool_t::gp_bool_t(kaitai::kstream* p__io, guitar_pro_5_t::bend_point_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    f_as_bool = false;
    _read();
}

void guitar_pro_5_t::gp_bool_t::_read() {
    m_value = m__io->read_u1();
}

guitar_pro_5_t::gp_bool_t::~gp_bool_t() {
    _clean_up();
}

void guitar_pro_5_t::gp_bool_t::_clean_up() {
}

bool guitar_pro_5_t::gp_bool_t::as_bool() {
    if (f_as_bool)
        return m_as_bool;
    f_as_bool = true;
    m_as_bool = value() != 0;
    return m_as_bool;
}

guitar_pro_5_t::gp_color_t::gp_color_t(kaitai::kstream* p__io, kaitai::kstruct* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    _read();
}

void guitar_pro_5_t::gp_color_t::_read() {
    m_r = m__io->read_u1();
    m_g = m__io->read_u1();
    m_b = m__io->read_u1();
    m_unused_alpha = m__io->read_u1();
}

guitar_pro_5_t::gp_color_t::~gp_color_t() {
    _clean_up();
}

void guitar_pro_5_t::gp_color_t::_clean_up() {
}

guitar_pro_5_t::gp_string_byte_length_t::gp_string_byte_length_t(uint32_t p_fixed_len, kaitai::kstream* p__io, kaitai::kstruct* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_fixed_len = p_fixed_len;
    f_value = false;
    _read();
}

void guitar_pro_5_t::gp_string_byte_length_t::_read() {
    m_str_len = m__io->read_u1();
    m_raw = m__io->read_bytes(str_len());
    n_padding = true;
    if (fixed_len() > str_len()) {
        n_padding = false;
        m_padding = m__io->read_bytes(fixed_len() - str_len());
    }
}

guitar_pro_5_t::gp_string_byte_length_t::~gp_string_byte_length_t() {
    _clean_up();
}

void guitar_pro_5_t::gp_string_byte_length_t::_clean_up() {
    if (!n_padding) {
    }
}

std::string guitar_pro_5_t::gp_string_byte_length_t::value() {
    if (f_value)
        return m_value;
    f_value = true;
    m_value = kaitai::kstream::bytes_to_str(raw(), "UTF-8");
    return m_value;
}

guitar_pro_5_t::gp_string_int_t::gp_string_int_t(kaitai::kstream* p__io, guitar_pro_5_t::lyrics_line_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    f_value = false;
    _read();
}

void guitar_pro_5_t::gp_string_int_t::_read() {
    m_str_len = m__io->read_u4le();
    m_raw = m__io->read_bytes(str_len());
}

guitar_pro_5_t::gp_string_int_t::~gp_string_int_t() {
    _clean_up();
}

void guitar_pro_5_t::gp_string_int_t::_clean_up() {
}

std::string guitar_pro_5_t::gp_string_int_t::value() {
    if (f_value)
        return m_value;
    f_value = true;
    m_value = kaitai::kstream::bytes_to_str(raw(), "UTF-8");
    return m_value;
}

guitar_pro_5_t::gp_string_int_byte_t::gp_string_int_byte_t(kaitai::kstream* p__io, kaitai::kstruct* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    f_value = false;
    _read();
}

void guitar_pro_5_t::gp_string_int_byte_t::_read() {
    m_str_len_with_byte = m__io->read_u4le();
    m_unused_byte = m__io->read_u1();
    n_raw = true;
    if (str_len_with_byte() > 0) {
        n_raw = false;
        m_raw = m__io->read_bytes(str_len_with_byte() - 1);
    }
}

guitar_pro_5_t::gp_string_int_byte_t::~gp_string_int_byte_t() {
    _clean_up();
}

void guitar_pro_5_t::gp_string_int_byte_t::_clean_up() {
    if (!n_raw) {
    }
}

std::string guitar_pro_5_t::gp_string_int_byte_t::value() {
    if (f_value)
        return m_value;
    f_value = true;
    m_value = kaitai::kstream::bytes_to_str(raw(), "UTF-8");
    return m_value;
}

guitar_pro_5_t::gp_string_int_unused_t::gp_string_int_unused_t(kaitai::kstream* p__io, kaitai::kstruct* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    f_value = false;
    _read();
}

void guitar_pro_5_t::gp_string_int_unused_t::_read() {
    m_unused_len = m__io->read_u4le();
    m_str_len = m__io->read_u1();
    m_raw = m__io->read_bytes(str_len());
}

guitar_pro_5_t::gp_string_int_unused_t::~gp_string_int_unused_t() {
    _clean_up();
}

void guitar_pro_5_t::gp_string_int_unused_t::_clean_up() {
}

std::string guitar_pro_5_t::gp_string_int_unused_t::value() {
    if (f_value)
        return m_value;
    f_value = true;
    m_value = kaitai::kstream::bytes_to_str(raw(), "UTF-8");
    return m_value;
}

guitar_pro_5_t::gp_version_t::gp_version_t(uint32_t p_fixed_len, kaitai::kstream* p__io, guitar_pro_5_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_fixed_len = p_fixed_len;
    m_raw_bytes = nullptr;
    f_version_number = false;
    _read();
}

void guitar_pro_5_t::gp_version_t::_read() {
    m_str_len = m__io->read_u1();
    m_raw_bytes = std::unique_ptr<std::vector<uint8_t>>(new std::vector<uint8_t>());
    const int l_raw_bytes = str_len();
    for (int i = 0; i < l_raw_bytes; i++) {
        m_raw_bytes->push_back(std::move(m__io->read_u1()));
    }
    n_padding = true;
    if (fixed_len() > str_len()) {
        n_padding = false;
        m_padding = m__io->read_bytes(fixed_len() - str_len());
    }
}

guitar_pro_5_t::gp_version_t::~gp_version_t() {
    _clean_up();
}

void guitar_pro_5_t::gp_version_t::_clean_up() {
    if (!n_padding) {
    }
}

int32_t guitar_pro_5_t::gp_version_t::version_number() {
    if (f_version_number)
        return m_version_number;
    f_version_number = true;
    m_version_number = ((str_len() >= 24) ? (((raw_bytes()->at(20) - 48) * 100 + (raw_bytes()->at(22) - 48) * 10) + (raw_bytes()->at(23) - 48)) : (500));
    return m_version_number;
}

guitar_pro_5_t::grace_effect_t::grace_effect_t(kaitai::kstream* p__io, guitar_pro_5_t::note_effects_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    _read();
}

void guitar_pro_5_t::grace_effect_t::_read() {
    m_fret = m__io->read_s1();
    m_dynamic = m__io->read_s1();
    m_transition = m__io->read_s1();
    m_duration_ignored = m__io->read_u1();
    n_flags_gp5 = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags_gp5 = false;
        m_flags_gp5 = m__io->read_u1();
    }
}

guitar_pro_5_t::grace_effect_t::~grace_effect_t() {
    _clean_up();
}

void guitar_pro_5_t::grace_effect_t::_clean_up() {
    if (!n_flags_gp5) {
    }
}

guitar_pro_5_t::lyrics_block_t::lyrics_block_t(kaitai::kstream* p__io, guitar_pro_5_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_lines = nullptr;
    _read();
}

void guitar_pro_5_t::lyrics_block_t::_read() {
    m_lyrics_track_1_based = m__io->read_u4le();
    m_lines = std::unique_ptr<std::vector<std::unique_ptr<lyrics_line_t>>>(new std::vector<std::unique_ptr<lyrics_line_t>>());
    const int l_lines = 5;
    for (int i = 0; i < l_lines; i++) {
        m_lines->push_back(std::move(std::unique_ptr<lyrics_line_t>(new lyrics_line_t(m__io, this, m__root))));
    }
}

guitar_pro_5_t::lyrics_block_t::~lyrics_block_t() {
    _clean_up();
}

void guitar_pro_5_t::lyrics_block_t::_clean_up() {
}

guitar_pro_5_t::lyrics_line_t::lyrics_line_t(kaitai::kstream* p__io, guitar_pro_5_t::lyrics_block_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_text = nullptr;
    _read();
}

void guitar_pro_5_t::lyrics_line_t::_read() {
    m_start_bar_1_based = m__io->read_u4le();
    m_text = std::unique_ptr<gp_string_int_t>(new gp_string_int_t(m__io, this, m__root));
}

guitar_pro_5_t::lyrics_line_t::~lyrics_line_t() {
    _clean_up();
}

void guitar_pro_5_t::lyrics_line_t::_clean_up() {
}

guitar_pro_5_t::master_bar_t::master_bar_t(kaitai::kstream* p__io, guitar_pro_5_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_section = nullptr;
    m_key_signature = nullptr;
    _read();
}

void guitar_pro_5_t::master_bar_t::_read() {
    m_flags = m__io->read_u1();
    n_time_sig_numerator = true;
    if ((flags() & 1) != 0) {
        n_time_sig_numerator = false;
        m_time_sig_numerator = m__io->read_u1();
    }
    n_time_sig_denominator = true;
    if ((flags() & 2) != 0) {
        n_time_sig_denominator = false;
        m_time_sig_denominator = m__io->read_u1();
    }
    n_repeat_count_raw = true;
    if ((flags() & 8) != 0) {
        n_repeat_count_raw = false;
        m_repeat_count_raw = m__io->read_u1();
    }
    n_alternate_endings_pre_gp5_mask = true;
    if ( ((_root()->version()->version_number() < 500) && ((flags() & 16) != 0)) ) {
        n_alternate_endings_pre_gp5_mask = false;
        m_alternate_endings_pre_gp5_mask = m__io->read_u1();
    }
    n_section = true;
    if ((flags() & 32) != 0) {
        n_section = false;
        m_section = std::unique_ptr<master_bar_section_t>(new master_bar_section_t(m__io, this, m__root));
    }
    n_key_signature = true;
    if ((flags() & 64) != 0) {
        n_key_signature = false;
        m_key_signature = std::unique_ptr<master_bar_key_signature_t>(new master_bar_key_signature_t(m__io, this, m__root));
    }
    n_time_sig_padding_gp5 = true;
    if ( ((_root()->version()->version_number() >= 500) && ((flags() & 3) != 0)) ) {
        n_time_sig_padding_gp5 = false;
        m_time_sig_padding_gp5 = m__io->read_bytes(4);
    }
    n_alternate_endings_gp5 = true;
    if (_root()->version()->version_number() >= 500) {
        n_alternate_endings_gp5 = false;
        m_alternate_endings_gp5 = m__io->read_u1();
    }
    n_triplet_feel_gp5 = true;
    if (_root()->version()->version_number() >= 500) {
        n_triplet_feel_gp5 = false;
        m_triplet_feel_gp5 = m__io->read_u1();
    }
    n_unknown_after_triplet_feel_gp5 = true;
    if (_root()->version()->version_number() >= 500) {
        n_unknown_after_triplet_feel_gp5 = false;
        m_unknown_after_triplet_feel_gp5 = m__io->read_u1();
    }
}

guitar_pro_5_t::master_bar_t::~master_bar_t() {
    _clean_up();
}

void guitar_pro_5_t::master_bar_t::_clean_up() {
    if (!n_time_sig_numerator) {
    }
    if (!n_time_sig_denominator) {
    }
    if (!n_repeat_count_raw) {
    }
    if (!n_alternate_endings_pre_gp5_mask) {
    }
    if (!n_section) {
    }
    if (!n_key_signature) {
    }
    if (!n_time_sig_padding_gp5) {
    }
    if (!n_alternate_endings_gp5) {
    }
    if (!n_triplet_feel_gp5) {
    }
    if (!n_unknown_after_triplet_feel_gp5) {
    }
}

guitar_pro_5_t::master_bar_key_signature_t::master_bar_key_signature_t(kaitai::kstream* p__io, guitar_pro_5_t::master_bar_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    _read();
}

void guitar_pro_5_t::master_bar_key_signature_t::_read() {
    m_key_signature = m__io->read_s1();
    m_key_signature_type = m__io->read_u1();
}

guitar_pro_5_t::master_bar_key_signature_t::~master_bar_key_signature_t() {
    _clean_up();
}

void guitar_pro_5_t::master_bar_key_signature_t::_clean_up() {
}

guitar_pro_5_t::master_bar_section_t::master_bar_section_t(kaitai::kstream* p__io, guitar_pro_5_t::master_bar_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_text = nullptr;
    m_color = nullptr;
    _read();
}

void guitar_pro_5_t::master_bar_section_t::_read() {
    m_text = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
    m_color = std::unique_ptr<gp_color_t>(new gp_color_t(m__io, this, m__root));
}

guitar_pro_5_t::master_bar_section_t::~master_bar_section_t() {
    _clean_up();
}

void guitar_pro_5_t::master_bar_section_t::_clean_up() {
}

guitar_pro_5_t::mix_table_change_t::mix_table_change_t(kaitai::kstream* p__io, guitar_pro_5_t::beat_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_rse_bank = nullptr;
    m_tempo_name = nullptr;
    m_unknown_gp51_a = nullptr;
    m_unknown_gp51_b = nullptr;
    _read();
}

void guitar_pro_5_t::mix_table_change_t::_read() {
    m_instrument = m__io->read_s1();
    n_rse_bank = true;
    if (_root()->version()->version_number() >= 500) {
        n_rse_bank = false;
        m_rse_bank = std::unique_ptr<rse_bank_t>(new rse_bank_t(m__io, this, m__root));
    }
    m_volume = m__io->read_s1();
    m_balance = m__io->read_s1();
    m_chorus = m__io->read_s1();
    m_reverb = m__io->read_s1();
    m_phaser = m__io->read_s1();
    m_tremolo = m__io->read_s1();
    n_tempo_name = true;
    if (_root()->version()->version_number() >= 500) {
        n_tempo_name = false;
        m_tempo_name = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
    }
    m_tempo = m__io->read_s4le();
    n_duration_volume = true;
    if (volume() >= 0) {
        n_duration_volume = false;
        m_duration_volume = m__io->read_u1();
    }
    n_duration_balance = true;
    if (balance() >= 0) {
        n_duration_balance = false;
        m_duration_balance = m__io->read_u1();
    }
    n_duration_chorus = true;
    if (chorus() >= 0) {
        n_duration_chorus = false;
        m_duration_chorus = m__io->read_u1();
    }
    n_duration_reverb = true;
    if (reverb() >= 0) {
        n_duration_reverb = false;
        m_duration_reverb = m__io->read_u1();
    }
    n_duration_phaser = true;
    if (phaser() >= 0) {
        n_duration_phaser = false;
        m_duration_phaser = m__io->read_u1();
    }
    n_duration_tremolo = true;
    if (tremolo() >= 0) {
        n_duration_tremolo = false;
        m_duration_tremolo = m__io->read_u1();
    }
    n_tempo_duration = true;
    if (tempo() >= 0) {
        n_tempo_duration = false;
        m_tempo_duration = m__io->read_s1();
    }
    n_tempo_hide = true;
    if ( ((_root()->version()->version_number() >= 510) && (tempo() >= 0)) ) {
        n_tempo_hide = false;
        m_tempo_hide = m__io->read_u1();
    }
    n_mix_table_flags = true;
    if (_root()->version()->version_number() >= 400) {
        n_mix_table_flags = false;
        m_mix_table_flags = m__io->read_u1();
    }
    n_wah_type = true;
    if (_root()->version()->version_number() >= 500) {
        n_wah_type = false;
        m_wah_type = m__io->read_s1();
    }
    n_unknown_gp51_a = true;
    if (_root()->version()->version_number() >= 510) {
        n_unknown_gp51_a = false;
        m_unknown_gp51_a = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
    }
    n_unknown_gp51_b = true;
    if (_root()->version()->version_number() >= 510) {
        n_unknown_gp51_b = false;
        m_unknown_gp51_b = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
    }
}

guitar_pro_5_t::mix_table_change_t::~mix_table_change_t() {
    _clean_up();
}

void guitar_pro_5_t::mix_table_change_t::_clean_up() {
    if (!n_rse_bank) {
    }
    if (!n_tempo_name) {
    }
    if (!n_duration_volume) {
    }
    if (!n_duration_balance) {
    }
    if (!n_duration_chorus) {
    }
    if (!n_duration_reverb) {
    }
    if (!n_duration_phaser) {
    }
    if (!n_duration_tremolo) {
    }
    if (!n_tempo_duration) {
    }
    if (!n_tempo_hide) {
    }
    if (!n_mix_table_flags) {
    }
    if (!n_wah_type) {
    }
    if (!n_unknown_gp51_a) {
    }
    if (!n_unknown_gp51_b) {
    }
}

guitar_pro_5_t::note_t::note_t(kaitai::kstream* p__io, guitar_pro_5_t::beat_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_effects = nullptr;
    _read();
}

void guitar_pro_5_t::note_t::_read() {
    m_flags = m__io->read_u1();
    n_note_type = true;
    if ((flags() & 32) != 0) {
        n_note_type = false;
        m_note_type = m__io->read_u1();
    }
    n_duration_pre_gp5 = true;
    if ( ((_root()->version()->version_number() < 500) && ((flags() & 1) != 0)) ) {
        n_duration_pre_gp5 = false;
        m_duration_pre_gp5 = m__io->read_u1();
    }
    n_tuplet_pre_gp5 = true;
    if ( ((_root()->version()->version_number() < 500) && ((flags() & 1) != 0)) ) {
        n_tuplet_pre_gp5 = false;
        m_tuplet_pre_gp5 = m__io->read_u1();
    }
    n_dynamic = true;
    if ((flags() & 16) != 0) {
        n_dynamic = false;
        m_dynamic = m__io->read_s1();
    }
    n_fret = true;
    if ((flags() & 32) != 0) {
        n_fret = false;
        m_fret = m__io->read_s1();
    }
    n_left_hand_finger = true;
    if ((flags() & 128) != 0) {
        n_left_hand_finger = false;
        m_left_hand_finger = m__io->read_s1();
    }
    n_right_hand_finger = true;
    if ((flags() & 128) != 0) {
        n_right_hand_finger = false;
        m_right_hand_finger = m__io->read_s1();
    }
    n_duration_percent = true;
    if ( ((_root()->version()->version_number() >= 500) && ((flags() & 1) != 0)) ) {
        n_duration_percent = false;
        m_duration_percent = m__io->read_f8be();
    }
    n_flags2_gp5 = true;
    if (_root()->version()->version_number() >= 500) {
        n_flags2_gp5 = false;
        m_flags2_gp5 = m__io->read_u1();
    }
    n_effects = true;
    if ((flags() & 8) != 0) {
        n_effects = false;
        m_effects = std::unique_ptr<note_effects_t>(new note_effects_t(m__io, this, m__root));
    }
}

guitar_pro_5_t::note_t::~note_t() {
    _clean_up();
}

void guitar_pro_5_t::note_t::_clean_up() {
    if (!n_note_type) {
    }
    if (!n_duration_pre_gp5) {
    }
    if (!n_tuplet_pre_gp5) {
    }
    if (!n_dynamic) {
    }
    if (!n_fret) {
    }
    if (!n_left_hand_finger) {
    }
    if (!n_right_hand_finger) {
    }
    if (!n_duration_percent) {
    }
    if (!n_flags2_gp5) {
    }
    if (!n_effects) {
    }
}

guitar_pro_5_t::note_effects_t::note_effects_t(kaitai::kstream* p__io, guitar_pro_5_t::note_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_bend = nullptr;
    m_grace = nullptr;
    m_tremolo_picking = nullptr;
    m_slide = nullptr;
    m_artificial_harmonic = nullptr;
    m_trill = nullptr;
    f_pre_gp4_slide_shift_flag = false;
    _read();
}

void guitar_pro_5_t::note_effects_t::_read() {
    m_flags = m__io->read_u1();
    n_flags2 = true;
    if (_root()->version()->version_number() >= 400) {
        n_flags2 = false;
        m_flags2 = m__io->read_u1();
    }
    n_bend = true;
    if ((flags() & 1) != 0) {
        n_bend = false;
        m_bend = std::unique_ptr<bend_effect_t>(new bend_effect_t(m__io, this, m__root));
    }
    n_grace = true;
    if ((flags() & 16) != 0) {
        n_grace = false;
        m_grace = std::unique_ptr<grace_effect_t>(new grace_effect_t(m__io, this, m__root));
    }
    n_tremolo_picking = true;
    if ( ((_root()->version()->version_number() >= 400) && ((flags2() & 4) != 0)) ) {
        n_tremolo_picking = false;
        m_tremolo_picking = std::unique_ptr<tremolo_picking_effect_t>(new tremolo_picking_effect_t(m__io, this, m__root));
    }
    n_slide = true;
    if ( ((_root()->version()->version_number() >= 400) && ((flags2() & 8) != 0)) ) {
        n_slide = false;
        m_slide = std::unique_ptr<slide_effect_t>(new slide_effect_t(m__io, this, m__root));
    }
    n_artificial_harmonic = true;
    if ( ((_root()->version()->version_number() >= 400) && ((flags2() & 16) != 0)) ) {
        n_artificial_harmonic = false;
        m_artificial_harmonic = std::unique_ptr<artificial_harmonic_effect_t>(new artificial_harmonic_effect_t(m__io, this, m__root));
    }
    n_trill = true;
    if ( ((_root()->version()->version_number() >= 400) && ((flags2() & 32) != 0)) ) {
        n_trill = false;
        m_trill = std::unique_ptr<trill_effect_t>(new trill_effect_t(m__io, this, m__root));
    }
}

guitar_pro_5_t::note_effects_t::~note_effects_t() {
    _clean_up();
}

void guitar_pro_5_t::note_effects_t::_clean_up() {
    if (!n_flags2) {
    }
    if (!n_bend) {
    }
    if (!n_grace) {
    }
    if (!n_tremolo_picking) {
    }
    if (!n_slide) {
    }
    if (!n_artificial_harmonic) {
    }
    if (!n_trill) {
    }
}

bool guitar_pro_5_t::note_effects_t::pre_gp4_slide_shift_flag() {
    if (f_pre_gp4_slide_shift_flag)
        return m_pre_gp4_slide_shift_flag;
    f_pre_gp4_slide_shift_flag = true;
    n_pre_gp4_slide_shift_flag = true;
    if (_root()->version()->version_number() < 400) {
        n_pre_gp4_slide_shift_flag = false;
        m_pre_gp4_slide_shift_flag = (flags() & 4) != 0;
    }
    return m_pre_gp4_slide_shift_flag;
}

guitar_pro_5_t::page_setup_block_t::page_setup_block_t(kaitai::kstream* p__io, guitar_pro_5_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_title_template = nullptr;
    m_subtitle_template = nullptr;
    m_artist_template = nullptr;
    m_album_template = nullptr;
    m_words_template = nullptr;
    m_music_template = nullptr;
    m_words_and_music_template = nullptr;
    m_copyright_template = nullptr;
    m_copyright_second_line_template = nullptr;
    m_page_number_format = nullptr;
    _read();
}

void guitar_pro_5_t::page_setup_block_t::_read() {
    m_page_metrics_raw = m__io->read_bytes(28);
    m_flags = m__io->read_u2le();
    m_title_template = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
    m_subtitle_template = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
    m_artist_template = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
    m_album_template = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
    m_words_template = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
    m_music_template = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
    m_words_and_music_template = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
    m_copyright_template = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
    m_copyright_second_line_template = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
    m_page_number_format = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
}

guitar_pro_5_t::page_setup_block_t::~page_setup_block_t() {
    _clean_up();
}

void guitar_pro_5_t::page_setup_block_t::_clean_up() {
}

guitar_pro_5_t::playback_information_t::playback_information_t(kaitai::kstream* p__io, guitar_pro_5_t::playback_information_block_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    _read();
}

void guitar_pro_5_t::playback_information_t::_read() {
    m_program = m__io->read_u4le();
    m_volume = m__io->read_u1();
    m_balance = m__io->read_u1();
    m_reserved = m__io->read_bytes(6);
}

guitar_pro_5_t::playback_information_t::~playback_information_t() {
    _clean_up();
}

void guitar_pro_5_t::playback_information_t::_clean_up() {
}

guitar_pro_5_t::playback_information_block_t::playback_information_block_t(kaitai::kstream* p__io, guitar_pro_5_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_entries = nullptr;
    _read();
}

void guitar_pro_5_t::playback_information_block_t::_read() {
    m_entries = std::unique_ptr<std::vector<std::unique_ptr<playback_information_t>>>(new std::vector<std::unique_ptr<playback_information_t>>());
    const int l_entries = 64;
    for (int i = 0; i < l_entries; i++) {
        m_entries->push_back(std::move(std::unique_ptr<playback_information_t>(new playback_information_t(m__io, this, m__root))));
    }
}

guitar_pro_5_t::playback_information_block_t::~playback_information_block_t() {
    _clean_up();
}

void guitar_pro_5_t::playback_information_block_t::_clean_up() {
}

guitar_pro_5_t::rse_bank_t::rse_bank_t(kaitai::kstream* p__io, kaitai::kstruct* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    _read();
}

void guitar_pro_5_t::rse_bank_t::_read() {
    m_instrument = m__io->read_s4le();
    m_variation = m__io->read_s4le();
    m_soundbank = m__io->read_s4le();
    m_unknown = m__io->read_s4le();
}

guitar_pro_5_t::rse_bank_t::~rse_bank_t() {
    _clean_up();
}

void guitar_pro_5_t::rse_bank_t::_clean_up() {
}

guitar_pro_5_t::score_information_t::score_information_t(kaitai::kstream* p__io, guitar_pro_5_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_title = nullptr;
    m_subtitle = nullptr;
    m_artist = nullptr;
    m_album = nullptr;
    m_words = nullptr;
    m_music = nullptr;
    m_copyright = nullptr;
    m_tab = nullptr;
    m_instructions = nullptr;
    m_notice_lines = nullptr;
    _read();
}

void guitar_pro_5_t::score_information_t::_read() {
    m_title = std::unique_ptr<gp_string_int_unused_t>(new gp_string_int_unused_t(m__io, this, m__root));
    m_subtitle = std::unique_ptr<gp_string_int_unused_t>(new gp_string_int_unused_t(m__io, this, m__root));
    m_artist = std::unique_ptr<gp_string_int_unused_t>(new gp_string_int_unused_t(m__io, this, m__root));
    m_album = std::unique_ptr<gp_string_int_unused_t>(new gp_string_int_unused_t(m__io, this, m__root));
    m_words = std::unique_ptr<gp_string_int_unused_t>(new gp_string_int_unused_t(m__io, this, m__root));
    n_music = true;
    if (_root()->version()->version_number() >= 500) {
        n_music = false;
        m_music = std::unique_ptr<gp_string_int_unused_t>(new gp_string_int_unused_t(m__io, this, m__root));
    }
    m_copyright = std::unique_ptr<gp_string_int_unused_t>(new gp_string_int_unused_t(m__io, this, m__root));
    m_tab = std::unique_ptr<gp_string_int_unused_t>(new gp_string_int_unused_t(m__io, this, m__root));
    m_instructions = std::unique_ptr<gp_string_int_unused_t>(new gp_string_int_unused_t(m__io, this, m__root));
    m_notice_line_count = m__io->read_u4le();
    m_notice_lines = std::unique_ptr<std::vector<std::unique_ptr<gp_string_int_unused_t>>>(new std::vector<std::unique_ptr<gp_string_int_unused_t>>());
    const int l_notice_lines = notice_line_count();
    for (int i = 0; i < l_notice_lines; i++) {
        m_notice_lines->push_back(std::move(std::unique_ptr<gp_string_int_unused_t>(new gp_string_int_unused_t(m__io, this, m__root))));
    }
}

guitar_pro_5_t::score_information_t::~score_information_t() {
    _clean_up();
}

void guitar_pro_5_t::score_information_t::_clean_up() {
    if (!n_music) {
    }
}

guitar_pro_5_t::slide_effect_t::slide_effect_t(kaitai::kstream* p__io, guitar_pro_5_t::note_effects_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    _read();
}

void guitar_pro_5_t::slide_effect_t::_read() {
    m_slide_type = m__io->read_s1();
}

guitar_pro_5_t::slide_effect_t::~slide_effect_t() {
    _clean_up();
}

void guitar_pro_5_t::slide_effect_t::_clean_up() {
}

guitar_pro_5_t::track_t::track_t(kaitai::kstream* p__io, guitar_pro_5_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_name = nullptr;
    m_tunings_all = nullptr;
    m_color = nullptr;
    m_gp5_extras = nullptr;
    f_name_str = false;
    _read();
}

void guitar_pro_5_t::track_t::_read() {
    m_flags = m__io->read_u1();
    m_name = std::unique_ptr<gp_string_byte_length_t>(new gp_string_byte_length_t(40, m__io, this, m__root));
    m_string_count = m__io->read_u4le();
    m_tunings_all = std::unique_ptr<std::vector<int32_t>>(new std::vector<int32_t>());
    const int l_tunings_all = 7;
    for (int i = 0; i < l_tunings_all; i++) {
        m_tunings_all->push_back(std::move(m__io->read_s4le()));
    }
    m_port = m__io->read_s4le();
    m_channel_index_1_based = m__io->read_s4le();
    m_effect_channel_index_1_based = m__io->read_s4le();
    m_fret_count = m__io->read_s4le();
    m_capo = m__io->read_s4le();
    m_color = std::unique_ptr<gp_color_t>(new gp_color_t(m__io, this, m__root));
    n_gp5_extras = true;
    if (_root()->version()->version_number() >= 500) {
        n_gp5_extras = false;
        m_gp5_extras = std::unique_ptr<track_gp5_extras_t>(new track_gp5_extras_t(m__io, this, m__root));
    }
}

guitar_pro_5_t::track_t::~track_t() {
    _clean_up();
}

void guitar_pro_5_t::track_t::_clean_up() {
    if (!n_gp5_extras) {
    }
}

std::string guitar_pro_5_t::track_t::name_str() {
    if (f_name_str)
        return m_name_str;
    f_name_str = true;
    m_name_str = name()->value();
    return m_name_str;
}

guitar_pro_5_t::track_gp51_extras_t::track_gp51_extras_t(kaitai::kstream* p__io, guitar_pro_5_t::track_gp5_extras_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_effect_name = nullptr;
    m_effect_category = nullptr;
    _read();
}

void guitar_pro_5_t::track_gp51_extras_t::_read() {
    m_eq_3_band = m__io->read_bytes(4);
    m_effect_name = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
    m_effect_category = std::unique_ptr<gp_string_int_byte_t>(new gp_string_int_byte_t(m__io, this, m__root));
}

guitar_pro_5_t::track_gp51_extras_t::~track_gp51_extras_t() {
    _clean_up();
}

void guitar_pro_5_t::track_gp51_extras_t::_clean_up() {
}

guitar_pro_5_t::track_gp5_extras_t::track_gp5_extras_t(kaitai::kstream* p__io, guitar_pro_5_t::track_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_rse_bank = nullptr;
    m_gp51_extras = nullptr;
    _read();
}

void guitar_pro_5_t::track_gp5_extras_t::_read() {
    m_staff_flags = m__io->read_u1();
    m_midi_auto_flags = m__io->read_u1();
    m_rse_auto_accentuation = m__io->read_u1();
    m_bank = m__io->read_u1();
    m_human_playing = m__io->read_u1();
    m_clef_mode = m__io->read_s4le();
    m_unknown_a = m__io->read_s4le();
    m_unknown_b = m__io->read_s4le();
    m_unknown_10 = m__io->read_bytes(10);
    m_unknown_c = m__io->read_u1();
    m_unknown_d = m__io->read_u1();
    m_rse_bank = std::unique_ptr<rse_bank_t>(new rse_bank_t(m__io, this, m__root));
    n_gp51_extras = true;
    if (_root()->version()->version_number() >= 510) {
        n_gp51_extras = false;
        m_gp51_extras = std::unique_ptr<track_gp51_extras_t>(new track_gp51_extras_t(m__io, this, m__root));
    }
}

guitar_pro_5_t::track_gp5_extras_t::~track_gp5_extras_t() {
    _clean_up();
}

void guitar_pro_5_t::track_gp5_extras_t::_clean_up() {
    if (!n_gp51_extras) {
    }
}

guitar_pro_5_t::tremolo_picking_effect_t::tremolo_picking_effect_t(kaitai::kstream* p__io, guitar_pro_5_t::note_effects_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    _read();
}

void guitar_pro_5_t::tremolo_picking_effect_t::_read() {
    m_marks = m__io->read_u1();
}

guitar_pro_5_t::tremolo_picking_effect_t::~tremolo_picking_effect_t() {
    _clean_up();
}

void guitar_pro_5_t::tremolo_picking_effect_t::_clean_up() {
}

guitar_pro_5_t::trill_effect_t::trill_effect_t(kaitai::kstream* p__io, guitar_pro_5_t::note_effects_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    _read();
}

void guitar_pro_5_t::trill_effect_t::_read() {
    m_trill_fret = m__io->read_u1();
    m_trill_speed = m__io->read_u1();
}

guitar_pro_5_t::trill_effect_t::~trill_effect_t() {
    _clean_up();
}

void guitar_pro_5_t::trill_effect_t::_clean_up() {
}

guitar_pro_5_t::voice_t::voice_t(track_t* p_track, kaitai::kstream* p__io, guitar_pro_5_t::bar_for_track_t* p__parent, guitar_pro_5_t* p__root) : kaitai::kstruct(p__io) {
    m__parent = p__parent;
    m__root = p__root;
    m_track = p_track;
    m_beats = nullptr;
    _read();
}

void guitar_pro_5_t::voice_t::_read() {
    m_beat_count = m__io->read_u4le();
    n_beats = true;
    if (beat_count() > 0) {
        n_beats = false;
        m_beats = std::unique_ptr<std::vector<std::unique_ptr<beat_t>>>(new std::vector<std::unique_ptr<beat_t>>());
        const int l_beats = beat_count();
        for (int i = 0; i < l_beats; i++) {
            m_beats->push_back(std::move(std::unique_ptr<beat_t>(new beat_t(track(), m__io, this, m__root))));
        }
    }
}

guitar_pro_5_t::voice_t::~voice_t() {
    _clean_up();
}

void guitar_pro_5_t::voice_t::_clean_up() {
    if (!n_beats) {
    }
}
