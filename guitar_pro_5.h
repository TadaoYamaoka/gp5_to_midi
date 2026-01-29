#pragma once

// This is a generated file! Please edit source .ksy file and use kaitai-struct-compiler to rebuild

class guitar_pro_5_t;

#include "kaitai/kaitaistruct.h"
#include <stdint.h>
#include <memory>
#include <vector>

#if KAITAI_STRUCT_VERSION < 11000L
#error "Incompatible Kaitai Struct C++/STL API: version 0.11 or later is required"
#endif

/**
 * A practical Kaitai Struct definition for Guitar Pro 5 (.gp5) files,
 * based on the parsing logic implemented in:
 * packages/alphatab/src/importer/Gp3To5Importer.ts
 * 
 * Notes / limitations:
 * - This spec now models tracks and the bar/voice/beat/note hierarchy.
 * - Some substructures are still approximations of the importer behavior.
 * - Version detection is heuristic and targets GP3/GP4/GP5-style headers.
 */

class guitar_pro_5_t : public kaitai::kstruct {

public:
    class artificial_harmonic_effect_t;
    class bar_for_track_t;
    class bar_set_t;
    class beat_t;
    class beat_effects_t;
    class bend_effect_t;
    class bend_point_t;
    class chord_t;
    class chord_gp5_t;
    class chord_legacy_t;
    class chord_legacy_compact_t;
    class chord_legacy_gp3_t;
    class chord_legacy_gp4_t;
    class directions_block_t;
    class gp_bool_t;
    class gp_color_t;
    class gp_string_byte_length_t;
    class gp_string_int_t;
    class gp_string_int_byte_t;
    class gp_string_int_unused_t;
    class gp_version_t;
    class grace_effect_t;
    class lyrics_block_t;
    class lyrics_line_t;
    class master_bar_t;
    class master_bar_key_signature_t;
    class master_bar_section_t;
    class mix_table_change_t;
    class note_t;
    class note_effects_t;
    class page_setup_block_t;
    class playback_information_t;
    class playback_information_block_t;
    class rse_bank_t;
    class score_information_t;
    class slide_effect_t;
    class track_t;
    class track_gp51_extras_t;
    class track_gp5_extras_t;
    class tremolo_picking_effect_t;
    class trill_effect_t;
    class voice_t;

    guitar_pro_5_t(kaitai::kstream* p__io, kaitai::kstruct* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

private:
    void _read();
    void _clean_up();

public:
    ~guitar_pro_5_t();

    class artificial_harmonic_effect_t : public kaitai::kstruct {

    public:

        artificial_harmonic_effect_t(kaitai::kstream* p__io, guitar_pro_5_t::note_effects_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~artificial_harmonic_effect_t();

    private:
        uint8_t m_harmonic_type;
        uint8_t m_harmonic_tone;
        bool n_harmonic_tone;

    public:
        bool _is_null_harmonic_tone() { harmonic_tone(); return n_harmonic_tone; };

    private:
        uint8_t m_harmonic_key;
        bool n_harmonic_key;

    public:
        bool _is_null_harmonic_key() { harmonic_key(); return n_harmonic_key; };

    private:
        uint8_t m_harmonic_octave_offset;
        bool n_harmonic_octave_offset;

    public:
        bool _is_null_harmonic_octave_offset() { harmonic_octave_offset(); return n_harmonic_octave_offset; };

    private:
        uint8_t m_tap_fret;
        bool n_tap_fret;

    public:
        bool _is_null_tap_fret() { tap_fret(); return n_tap_fret; };

    private:
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::note_effects_t* m__parent;

    public:
        uint8_t harmonic_type() const { return m_harmonic_type; }
        uint8_t harmonic_tone() const { return m_harmonic_tone; }
        uint8_t harmonic_key() const { return m_harmonic_key; }
        uint8_t harmonic_octave_offset() const { return m_harmonic_octave_offset; }
        uint8_t tap_fret() const { return m_tap_fret; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::note_effects_t* _parent() const { return m__parent; }
    };

    /**
     * Per-track bar payload. In GP5+, a single voice header byte is present
     * but alphaTab currently reads and ignores it; we expose its bits.
     */

    class bar_for_track_t : public kaitai::kstruct {

    public:

        bar_for_track_t(track_t* p_track, kaitai::kstream* p__io, guitar_pro_5_t::bar_set_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~bar_for_track_t();

    private:
        bool f_has_both_voices_guess_bits01;
        bool m_has_both_voices_guess_bits01;
        bool n_has_both_voices_guess_bits01;

    public:
        bool _is_null_has_both_voices_guess_bits01() { has_both_voices_guess_bits01(); return n_has_both_voices_guess_bits01; };

    private:

    public:

        /**
         * Hypothesis: both voices present when bits 0 and 1 are set.
         */
        bool has_both_voices_guess_bits01();

    private:
        bool f_has_voice_1_guess_bit0;
        bool m_has_voice_1_guess_bit0;
        bool n_has_voice_1_guess_bit0;

    public:
        bool _is_null_has_voice_1_guess_bit0() { has_voice_1_guess_bit0(); return n_has_voice_1_guess_bit0; };

    private:

    public:

        /**
         * Hypothesis: bit0 indicates voice 1 present.
         */
        bool has_voice_1_guess_bit0();

    private:
        bool f_has_voice_2_guess_bit1;
        bool m_has_voice_2_guess_bit1;
        bool n_has_voice_2_guess_bit1;

    public:
        bool _is_null_has_voice_2_guess_bit1() { has_voice_2_guess_bit1(); return n_has_voice_2_guess_bit1; };

    private:

    public:

        /**
         * Hypothesis: bit1 indicates voice 2 present.
         */
        bool has_voice_2_guess_bit1();

    private:
        bool f_voice_count;
        int8_t m_voice_count;

    public:
        int8_t voice_count();

    private:
        bool f_voice_header_bit_0;
        bool m_voice_header_bit_0;
        bool n_voice_header_bit_0;

    public:
        bool _is_null_voice_header_bit_0() { voice_header_bit_0(); return n_voice_header_bit_0; };

    private:

    public:

        /**
         * Unknown meaning.
         */
        bool voice_header_bit_0();

    private:
        bool f_voice_header_bit_1;
        bool m_voice_header_bit_1;
        bool n_voice_header_bit_1;

    public:
        bool _is_null_voice_header_bit_1() { voice_header_bit_1(); return n_voice_header_bit_1; };

    private:

    public:

        /**
         * Unknown meaning.
         */
        bool voice_header_bit_1();

    private:
        bool f_voice_header_bit_2;
        bool m_voice_header_bit_2;
        bool n_voice_header_bit_2;

    public:
        bool _is_null_voice_header_bit_2() { voice_header_bit_2(); return n_voice_header_bit_2; };

    private:

    public:

        /**
         * Unknown meaning.
         */
        bool voice_header_bit_2();

    private:
        bool f_voice_header_bit_3;
        bool m_voice_header_bit_3;
        bool n_voice_header_bit_3;

    public:
        bool _is_null_voice_header_bit_3() { voice_header_bit_3(); return n_voice_header_bit_3; };

    private:

    public:

        /**
         * Unknown meaning.
         */
        bool voice_header_bit_3();

    private:
        bool f_voice_header_bit_4;
        bool m_voice_header_bit_4;
        bool n_voice_header_bit_4;

    public:
        bool _is_null_voice_header_bit_4() { voice_header_bit_4(); return n_voice_header_bit_4; };

    private:

    public:

        /**
         * Unknown meaning.
         */
        bool voice_header_bit_4();

    private:
        bool f_voice_header_bit_5;
        bool m_voice_header_bit_5;
        bool n_voice_header_bit_5;

    public:
        bool _is_null_voice_header_bit_5() { voice_header_bit_5(); return n_voice_header_bit_5; };

    private:

    public:

        /**
         * Unknown meaning.
         */
        bool voice_header_bit_5();

    private:
        bool f_voice_header_bit_6;
        bool m_voice_header_bit_6;
        bool n_voice_header_bit_6;

    public:
        bool _is_null_voice_header_bit_6() { voice_header_bit_6(); return n_voice_header_bit_6; };

    private:

    public:

        /**
         * Unknown meaning.
         */
        bool voice_header_bit_6();

    private:
        bool f_voice_header_bit_7;
        bool m_voice_header_bit_7;
        bool n_voice_header_bit_7;

    public:
        bool _is_null_voice_header_bit_7() { voice_header_bit_7(); return n_voice_header_bit_7; };

    private:

    public:

        /**
         * Unknown meaning.
         */
        bool voice_header_bit_7();

    private:
        bool f_voice_header_high_nibble;
        int32_t m_voice_header_high_nibble;
        bool n_voice_header_high_nibble;

    public:
        bool _is_null_voice_header_high_nibble() { voice_header_high_nibble(); return n_voice_header_high_nibble; };

    private:

    public:

        /**
         * Observation helper: high nibble.
         */
        int32_t voice_header_high_nibble();

    private:
        bool f_voice_header_is_zero;
        bool m_voice_header_is_zero;
        bool n_voice_header_is_zero;

    public:
        bool _is_null_voice_header_is_zero() { voice_header_is_zero(); return n_voice_header_is_zero; };

    private:

    public:

        /**
         * Observation helper: header byte is zero.
         */
        bool voice_header_is_zero();

    private:
        bool f_voice_header_low_nibble;
        int32_t m_voice_header_low_nibble;
        bool n_voice_header_low_nibble;

    public:
        bool _is_null_voice_header_low_nibble() { voice_header_low_nibble(); return n_voice_header_low_nibble; };

    private:

    public:

        /**
         * Observation helper: low nibble.
         */
        int32_t voice_header_low_nibble();

    private:
        uint8_t m_voice_header_gp5;
        bool n_voice_header_gp5;

    public:
        bool _is_null_voice_header_gp5() { voice_header_gp5(); return n_voice_header_gp5; };

    private:
        std::unique_ptr<std::vector<std::unique_ptr<voice_t>>> m_voices;
        track_t* m_track;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::bar_set_t* m__parent;

    public:
        uint8_t voice_header_gp5() const { return m_voice_header_gp5; }
        std::vector<std::unique_ptr<voice_t>>* voices() const { return m_voices.get(); }
        track_t* track() const { return m_track; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::bar_set_t* _parent() const { return m__parent; }
    };

    /**
     * One master bar worth of per-track bars.
     */

    class bar_set_t : public kaitai::kstruct {

    public:

        bar_set_t(kaitai::kstream* p__io, guitar_pro_5_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~bar_set_t();

    private:
        std::unique_ptr<std::vector<std::unique_ptr<bar_for_track_t>>> m_tracks;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t* m__parent;

    public:
        std::vector<std::unique_ptr<bar_for_track_t>>* tracks() const { return m_tracks.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t* _parent() const { return m__parent; }
    };

    /**
     * Beat body with flag-dependent optional sections.
     */

    class beat_t : public kaitai::kstruct {

    public:

        beat_t(track_t* p_track, kaitai::kstream* p__io, guitar_pro_5_t::voice_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~beat_t();

    private:
        bool f_flags2_break_beams;
        bool m_flags2_break_beams;
        bool n_flags2_break_beams;

    public:
        bool _is_null_flags2_break_beams() { flags2_break_beams(); return n_flags2_break_beams; };

    private:

    public:

        /**
         * 1 - Break beams (affects previous beat).
         */
        bool flags2_break_beams();

    private:
        bool f_flags2_break_secondary_beams_flag;
        bool m_flags2_break_secondary_beams_flag;
        bool n_flags2_break_secondary_beams_flag;

    public:
        bool _is_null_flags2_break_secondary_beams_flag() { flags2_break_secondary_beams_flag(); return n_flags2_break_secondary_beams_flag; };

    private:

    public:

        /**
         * 2048 - Break secondary beams flag present.
         */
        bool flags2_break_secondary_beams_flag();

    private:
        bool f_flags2_force_beams;
        bool m_flags2_force_beams;
        bool n_flags2_force_beams;

    public:
        bool _is_null_flags2_force_beams() { flags2_force_beams(); return n_flags2_force_beams; };

    private:

    public:

        /**
         * 4 - Force beams (merge with next; affects previous beat).
         */
        bool flags2_force_beams();

    private:
        bool f_flags2_force_beams_down;
        bool m_flags2_force_beams_down;
        bool n_flags2_force_beams_down;

    public:
        bool _is_null_flags2_force_beams_down() { flags2_force_beams_down(); return n_flags2_force_beams_down; };

    private:

    public:

        /**
         * 2 - Force beams down.
         */
        bool flags2_force_beams_down();

    private:
        bool f_flags2_force_beams_up;
        bool m_flags2_force_beams_up;
        bool n_flags2_force_beams_up;

    public:
        bool _is_null_flags2_force_beams_up() { flags2_force_beams_up(); return n_flags2_force_beams_up; };

    private:

    public:

        /**
         * 8 - Force beams up.
         */
        bool flags2_force_beams_up();

    private:
        bool f_flags2_ottava_15ma;
        bool m_flags2_ottava_15ma;
        bool n_flags2_ottava_15ma;

    public:
        bool _is_null_flags2_ottava_15ma() { flags2_ottava_15ma(); return n_flags2_ottava_15ma; };

    private:

    public:

        /**
         * 64 - Ottava 15ma.
         */
        bool flags2_ottava_15ma();

    private:
        bool f_flags2_ottava_15mb;
        bool m_flags2_ottava_15mb;
        bool n_flags2_ottava_15mb;

    public:
        bool _is_null_flags2_ottava_15mb() { flags2_ottava_15mb(); return n_flags2_ottava_15mb; };

    private:

    public:

        /**
         * 256 - Ottava 15mb.
         */
        bool flags2_ottava_15mb();

    private:
        bool f_flags2_ottava_8va;
        bool m_flags2_ottava_8va;
        bool n_flags2_ottava_8va;

    public:
        bool _is_null_flags2_ottava_8va() { flags2_ottava_8va(); return n_flags2_ottava_8va; };

    private:

    public:

        /**
         * 16 - Ottava 8va.
         */
        bool flags2_ottava_8va();

    private:
        bool f_flags2_ottava_8vb;
        bool m_flags2_ottava_8vb;
        bool n_flags2_ottava_8vb;

    public:
        bool _is_null_flags2_ottava_8vb() { flags2_ottava_8vb(); return n_flags2_ottava_8vb; };

    private:

    public:

        /**
         * 32 - Ottava 8vb.
         */
        bool flags2_ottava_8vb();

    private:
        bool f_flags2_unknown_0x0080;
        bool m_flags2_unknown_0x0080;
        bool n_flags2_unknown_0x0080;

    public:
        bool _is_null_flags2_unknown_0x0080() { flags2_unknown_0x0080(); return n_flags2_unknown_0x0080; };

    private:

    public:

        /**
         * 128 - Unknown.
         */
        bool flags2_unknown_0x0080();

    private:
        bool f_flags2_unknown_0x0200;
        bool m_flags2_unknown_0x0200;
        bool n_flags2_unknown_0x0200;

    public:
        bool _is_null_flags2_unknown_0x0200() { flags2_unknown_0x0200(); return n_flags2_unknown_0x0200; };

    private:

    public:

        /**
         * 512 - Unknown.
         */
        bool flags2_unknown_0x0200();

    private:
        bool f_flags2_unknown_0x0400;
        bool m_flags2_unknown_0x0400;
        bool n_flags2_unknown_0x0400;

    public:
        bool _is_null_flags2_unknown_0x0400() { flags2_unknown_0x0400(); return n_flags2_unknown_0x0400; };

    private:

    public:

        /**
         * 1024 - Unknown.
         */
        bool flags2_unknown_0x0400();

    private:
        bool f_flags2_unknown_0x1000;
        bool m_flags2_unknown_0x1000;
        bool n_flags2_unknown_0x1000;

    public:
        bool _is_null_flags2_unknown_0x1000() { flags2_unknown_0x1000(); return n_flags2_unknown_0x1000; };

    private:

    public:

        /**
         * 4096 - Unknown.
         */
        bool flags2_unknown_0x1000();

    private:
        bool f_flags2_unknown_0x2000;
        bool m_flags2_unknown_0x2000;
        bool n_flags2_unknown_0x2000;

    public:
        bool _is_null_flags2_unknown_0x2000() { flags2_unknown_0x2000(); return n_flags2_unknown_0x2000; };

    private:

    public:

        /**
         * 8192 - Possibly force tuplet bracket (per importer comment).
         */
        bool flags2_unknown_0x2000();

    private:
        bool f_flags2_unknown_0x4000;
        bool m_flags2_unknown_0x4000;
        bool n_flags2_unknown_0x4000;

    public:
        bool _is_null_flags2_unknown_0x4000() { flags2_unknown_0x4000(); return n_flags2_unknown_0x4000; };

    private:

    public:

        /**
         * 16384 - Unknown.
         */
        bool flags2_unknown_0x4000();

    private:
        bool f_flags2_unknown_0x8000;
        bool m_flags2_unknown_0x8000;
        bool n_flags2_unknown_0x8000;

    public:
        bool _is_null_flags2_unknown_0x8000() { flags2_unknown_0x8000(); return n_flags2_unknown_0x8000; };

    private:

    public:

        /**
         * 32768 - Unknown.
         */
        bool flags2_unknown_0x8000();

    private:
        bool f_ottava_code;
        std::string m_ottava_code;
        bool n_ottava_code;

    public:
        bool _is_null_ottava_code() { ottava_code(); return n_ottava_code; };

    private:

    public:
        std::string ottava_code();

    private:
        uint8_t m_flags;
        uint8_t m_beat_type;
        bool n_beat_type;

    public:
        bool _is_null_beat_type() { beat_type(); return n_beat_type; };

    private:
        int8_t m_duration;
        uint32_t m_tuplet_numerator;
        bool n_tuplet_numerator;

    public:
        bool _is_null_tuplet_numerator() { tuplet_numerator(); return n_tuplet_numerator; };

    private:
        std::unique_ptr<chord_t> m_chord;
        bool n_chord;

    public:
        bool _is_null_chord() { chord(); return n_chord; };

    private:
        std::unique_ptr<gp_string_int_unused_t> m_text;
        bool n_text;

    public:
        bool _is_null_text() { text(); return n_text; };

    private:
        std::unique_ptr<beat_effects_t> m_beat_effects;
        bool n_beat_effects;

    public:
        bool _is_null_beat_effects() { beat_effects(); return n_beat_effects; };

    private:
        std::unique_ptr<mix_table_change_t> m_mix_table_change;
        bool n_mix_table_change;

    public:
        bool _is_null_mix_table_change() { mix_table_change(); return n_mix_table_change; };

    private:
        uint8_t m_string_flags;
        std::unique_ptr<note_t> m_note_0;
        bool n_note_0;

    public:
        bool _is_null_note_0() { note_0(); return n_note_0; };

    private:
        std::unique_ptr<note_t> m_note_1;
        bool n_note_1;

    public:
        bool _is_null_note_1() { note_1(); return n_note_1; };

    private:
        std::unique_ptr<note_t> m_note_2;
        bool n_note_2;

    public:
        bool _is_null_note_2() { note_2(); return n_note_2; };

    private:
        std::unique_ptr<note_t> m_note_3;
        bool n_note_3;

    public:
        bool _is_null_note_3() { note_3(); return n_note_3; };

    private:
        std::unique_ptr<note_t> m_note_4;
        bool n_note_4;

    public:
        bool _is_null_note_4() { note_4(); return n_note_4; };

    private:
        std::unique_ptr<note_t> m_note_5;
        bool n_note_5;

    public:
        bool _is_null_note_5() { note_5(); return n_note_5; };

    private:
        std::unique_ptr<note_t> m_note_6;
        bool n_note_6;

    public:
        bool _is_null_note_6() { note_6(); return n_note_6; };

    private:
        uint16_t m_flags2_gp5;
        bool n_flags2_gp5;

    public:
        bool _is_null_flags2_gp5() { flags2_gp5(); return n_flags2_gp5; };

    private:
        uint8_t m_break_secondary_beams;
        bool n_break_secondary_beams;

    public:
        bool _is_null_break_secondary_beams() { break_secondary_beams(); return n_break_secondary_beams; };

    private:
        track_t* m_track;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::voice_t* m__parent;

    public:
        uint8_t flags() const { return m_flags; }
        uint8_t beat_type() const { return m_beat_type; }
        int8_t duration() const { return m_duration; }
        uint32_t tuplet_numerator() const { return m_tuplet_numerator; }
        chord_t* chord() const { return m_chord.get(); }
        gp_string_int_unused_t* text() const { return m_text.get(); }
        beat_effects_t* beat_effects() const { return m_beat_effects.get(); }
        mix_table_change_t* mix_table_change() const { return m_mix_table_change.get(); }
        uint8_t string_flags() const { return m_string_flags; }
        note_t* note_0() const { return m_note_0.get(); }
        note_t* note_1() const { return m_note_1.get(); }
        note_t* note_2() const { return m_note_2.get(); }
        note_t* note_3() const { return m_note_3.get(); }
        note_t* note_4() const { return m_note_4.get(); }
        note_t* note_5() const { return m_note_5.get(); }
        note_t* note_6() const { return m_note_6.get(); }
        uint16_t flags2_gp5() const { return m_flags2_gp5; }
        uint8_t break_secondary_beams() const { return m_break_secondary_beams; }
        track_t* track() const { return m_track; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::voice_t* _parent() const { return m__parent; }
    };

    /**
     * Beat-level effects as read by readBeatEffects.
     */

    class beat_effects_t : public kaitai::kstruct {

    public:

        beat_effects_t(kaitai::kstream* p__io, guitar_pro_5_t::beat_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~beat_effects_t();

    private:
        bool f_pre_gp4_all_notes_harmonic_artificial;
        bool m_pre_gp4_all_notes_harmonic_artificial;
        bool n_pre_gp4_all_notes_harmonic_artificial;

    public:
        bool _is_null_pre_gp4_all_notes_harmonic_artificial() { pre_gp4_all_notes_harmonic_artificial(); return n_pre_gp4_all_notes_harmonic_artificial; };

    private:

    public:

        /**
         * Pre-GP4: importer applies artificial harmonics to all notes.
         */
        bool pre_gp4_all_notes_harmonic_artificial();

    private:
        bool f_pre_gp4_all_notes_harmonic_natural;
        bool m_pre_gp4_all_notes_harmonic_natural;
        bool n_pre_gp4_all_notes_harmonic_natural;

    public:
        bool _is_null_pre_gp4_all_notes_harmonic_natural() { pre_gp4_all_notes_harmonic_natural(); return n_pre_gp4_all_notes_harmonic_natural; };

    private:

    public:

        /**
         * Pre-GP4: importer applies natural harmonics to all notes.
         */
        bool pre_gp4_all_notes_harmonic_natural();

    private:
        bool f_stroke_down;
        uint8_t m_stroke_down;
        bool n_stroke_down;

    public:
        bool _is_null_stroke_down() { stroke_down(); return n_stroke_down; };

    private:

    public:
        uint8_t stroke_down();

    private:
        bool f_stroke_up;
        uint8_t m_stroke_up;
        bool n_stroke_up;

    public:
        bool _is_null_stroke_up() { stroke_up(); return n_stroke_up; };

    private:

    public:
        uint8_t stroke_up();

    private:
        uint8_t m_flags;
        uint8_t m_flags2;
        bool n_flags2;

    public:
        bool _is_null_flags2() { flags2(); return n_flags2; };

    private:
        int8_t m_slap_pop;
        bool n_slap_pop;

    public:
        bool _is_null_slap_pop() { slap_pop(); return n_slap_pop; };

    private:
        std::string m_slap_pop_padding_pre_gp4;
        bool n_slap_pop_padding_pre_gp4;

    public:
        bool _is_null_slap_pop_padding_pre_gp4() { slap_pop_padding_pre_gp4(); return n_slap_pop_padding_pre_gp4; };

    private:
        std::unique_ptr<bend_effect_t> m_tremolo_bar;
        bool n_tremolo_bar;

    public:
        bool _is_null_tremolo_bar() { tremolo_bar(); return n_tremolo_bar; };

    private:
        uint8_t m_stroke_down_pre_gp5;
        bool n_stroke_down_pre_gp5;

    public:
        bool _is_null_stroke_down_pre_gp5() { stroke_down_pre_gp5(); return n_stroke_down_pre_gp5; };

    private:
        uint8_t m_stroke_up_pre_gp5;
        bool n_stroke_up_pre_gp5;

    public:
        bool _is_null_stroke_up_pre_gp5() { stroke_up_pre_gp5(); return n_stroke_up_pre_gp5; };

    private:
        uint8_t m_stroke_up_gp5;
        bool n_stroke_up_gp5;

    public:
        bool _is_null_stroke_up_gp5() { stroke_up_gp5(); return n_stroke_up_gp5; };

    private:
        uint8_t m_stroke_down_gp5;
        bool n_stroke_down_gp5;

    public:
        bool _is_null_stroke_down_gp5() { stroke_down_gp5(); return n_stroke_down_gp5; };

    private:
        int8_t m_pick_stroke;
        bool n_pick_stroke;

    public:
        bool _is_null_pick_stroke() { pick_stroke(); return n_pick_stroke; };

    private:
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::beat_t* m__parent;

    public:
        uint8_t flags() const { return m_flags; }
        uint8_t flags2() const { return m_flags2; }
        int8_t slap_pop() const { return m_slap_pop; }
        std::string slap_pop_padding_pre_gp4() const { return m_slap_pop_padding_pre_gp4; }
        bend_effect_t* tremolo_bar() const { return m_tremolo_bar.get(); }
        uint8_t stroke_down_pre_gp5() const { return m_stroke_down_pre_gp5; }
        uint8_t stroke_up_pre_gp5() const { return m_stroke_up_pre_gp5; }
        uint8_t stroke_up_gp5() const { return m_stroke_up_gp5; }
        uint8_t stroke_down_gp5() const { return m_stroke_down_gp5; }
        int8_t pick_stroke() const { return m_pick_stroke; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::beat_t* _parent() const { return m__parent; }
    };

    /**
     * Bend / tremolo bar effect with point list.
     */

    class bend_effect_t : public kaitai::kstruct {

    public:

        bend_effect_t(kaitai::kstream* p__io, kaitai::kstruct* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~bend_effect_t();

    private:
        uint8_t m_effect_type;
        int32_t m_value;
        uint32_t m_point_count;
        std::unique_ptr<std::vector<std::unique_ptr<bend_point_t>>> m_points;
        bool n_points;

    public:
        bool _is_null_points() { points(); return n_points; };

    private:
        guitar_pro_5_t* m__root;
        kaitai::kstruct* m__parent;

    public:
        uint8_t effect_type() const { return m_effect_type; }
        int32_t value() const { return m_value; }
        uint32_t point_count() const { return m_point_count; }
        std::vector<std::unique_ptr<bend_point_t>>* points() const { return m_points.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        kaitai::kstruct* _parent() const { return m__parent; }
    };

    class bend_point_t : public kaitai::kstruct {

    public:

        bend_point_t(kaitai::kstream* p__io, guitar_pro_5_t::bend_effect_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~bend_point_t();

    private:
        int32_t m_offset;
        int32_t m_value_raw;
        std::unique_ptr<gp_bool_t> m_vibrato;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::bend_effect_t* m__parent;

    public:
        int32_t offset() const { return m_offset; }
        int32_t value_raw() const { return m_value_raw; }
        gp_bool_t* vibrato() const { return m_vibrato.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::bend_effect_t* _parent() const { return m__parent; }
    };

    /**
     * Chord diagram data. GP5 path modeled explicitly.
     */

    class chord_t : public kaitai::kstruct {

    public:

        chord_t(kaitai::kstream* p__io, guitar_pro_5_t::beat_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~chord_t();

    private:
        std::unique_ptr<chord_gp5_t> m_chord_block_gp5;
        bool n_chord_block_gp5;

    public:
        bool _is_null_chord_block_gp5() { chord_block_gp5(); return n_chord_block_gp5; };

    private:
        std::unique_ptr<chord_legacy_t> m_chord_block_legacy;
        bool n_chord_block_legacy;

    public:
        bool _is_null_chord_block_legacy() { chord_block_legacy(); return n_chord_block_legacy; };

    private:
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::beat_t* m__parent;

    public:
        chord_gp5_t* chord_block_gp5() const { return m_chord_block_gp5.get(); }
        chord_legacy_t* chord_block_legacy() const { return m_chord_block_legacy.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::beat_t* _parent() const { return m__parent; }
    };

    class chord_gp5_t : public kaitai::kstruct {

    public:

        chord_gp5_t(kaitai::kstream* p__io, guitar_pro_5_t::chord_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~chord_gp5_t();

    private:
        bool f_barre_fret_0;
        uint8_t m_barre_fret_0;
        bool n_barre_fret_0;

    public:
        bool _is_null_barre_fret_0() { barre_fret_0(); return n_barre_fret_0; };

    private:

    public:
        uint8_t barre_fret_0();

    private:
        bool f_barre_fret_1;
        uint8_t m_barre_fret_1;
        bool n_barre_fret_1;

    public:
        bool _is_null_barre_fret_1() { barre_fret_1(); return n_barre_fret_1; };

    private:

    public:
        uint8_t barre_fret_1();

    private:
        bool f_barre_fret_2;
        uint8_t m_barre_fret_2;
        bool n_barre_fret_2;

    public:
        bool _is_null_barre_fret_2() { barre_fret_2(); return n_barre_fret_2; };

    private:

    public:
        uint8_t barre_fret_2();

    private:
        bool f_barre_fret_3;
        uint8_t m_barre_fret_3;
        bool n_barre_fret_3;

    public:
        bool _is_null_barre_fret_3() { barre_fret_3(); return n_barre_fret_3; };

    private:

    public:
        uint8_t barre_fret_3();

    private:
        bool f_barre_fret_4;
        uint8_t m_barre_fret_4;
        bool n_barre_fret_4;

    public:
        bool _is_null_barre_fret_4() { barre_fret_4(); return n_barre_fret_4; };

    private:

    public:
        uint8_t barre_fret_4();

    private:
        bool f_name_str;
        std::string m_name_str;

    public:
        std::string name_str();

    private:
        bool f_number_of_barres_clamped;
        uint8_t m_number_of_barres_clamped;

    public:

        /**
         * Clamped to available raw entries (5).
         */
        uint8_t number_of_barres_clamped();

    private:
        std::string m_header_skip;
        std::unique_ptr<gp_string_byte_length_t> m_name;
        std::string m_skip_after_name;
        int32_t m_first_fret;
        std::unique_ptr<std::vector<int32_t>> m_frets;
        uint8_t m_number_of_barres;
        std::unique_ptr<std::vector<uint8_t>> m_barre_frets_raw;
        std::string m_skip_tail;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::chord_t* m__parent;

    public:
        std::string header_skip() const { return m_header_skip; }
        gp_string_byte_length_t* name() const { return m_name.get(); }
        std::string skip_after_name() const { return m_skip_after_name; }
        int32_t first_fret() const { return m_first_fret; }
        std::vector<int32_t>* frets() const { return m_frets.get(); }
        uint8_t number_of_barres() const { return m_number_of_barres; }
        std::vector<uint8_t>* barre_frets_raw() const { return m_barre_frets_raw.get(); }
        std::string skip_tail() const { return m_skip_tail; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::chord_t* _parent() const { return m__parent; }
    };

    /**
     * Pre-GP5 chord variants as parsed by readChord:
     * - format_flag != 0 and version >= 400: GP4-style extended block
     * - format_flag != 0 and version < 400: legacy extended block
     * - format_flag == 0: compact block (GP3/4/early 5)
     */

    class chord_legacy_t : public kaitai::kstruct {

    public:

        chord_legacy_t(kaitai::kstream* p__io, guitar_pro_5_t::chord_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~chord_legacy_t();

    private:
        uint8_t m_format_flag;
        std::unique_ptr<chord_legacy_gp4_t> m_gp4_extended;
        bool n_gp4_extended;

    public:
        bool _is_null_gp4_extended() { gp4_extended(); return n_gp4_extended; };

    private:
        std::unique_ptr<chord_legacy_gp3_t> m_gp3_extended;
        bool n_gp3_extended;

    public:
        bool _is_null_gp3_extended() { gp3_extended(); return n_gp3_extended; };

    private:
        std::unique_ptr<chord_legacy_compact_t> m_compact;
        bool n_compact;

    public:
        bool _is_null_compact() { compact(); return n_compact; };

    private:
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::chord_t* m__parent;

    public:
        uint8_t format_flag() const { return m_format_flag; }
        chord_legacy_gp4_t* gp4_extended() const { return m_gp4_extended.get(); }
        chord_legacy_gp3_t* gp3_extended() const { return m_gp3_extended.get(); }
        chord_legacy_compact_t* compact() const { return m_compact.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::chord_t* _parent() const { return m__parent; }
    };

    /**
     * Compact chord block when format_flag == 0.
     */

    class chord_legacy_compact_t : public kaitai::kstruct {

    public:

        chord_legacy_compact_t(kaitai::kstream* p__io, guitar_pro_5_t::chord_legacy_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~chord_legacy_compact_t();

    private:
        bool f_name_str;
        std::string m_name_str;

    public:
        std::string name_str();

    private:
        bool f_string_count_for_version;
        int8_t m_string_count_for_version;

    public:
        int8_t string_count_for_version();

    private:
        std::unique_ptr<gp_string_int_byte_t> m_name;
        int32_t m_first_fret;
        std::unique_ptr<std::vector<int32_t>> m_frets;
        bool n_frets;

    public:
        bool _is_null_frets() { frets(); return n_frets; };

    private:
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::chord_legacy_t* m__parent;

    public:
        gp_string_int_byte_t* name() const { return m_name.get(); }
        int32_t first_fret() const { return m_first_fret; }
        std::vector<int32_t>* frets() const { return m_frets.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::chord_legacy_t* _parent() const { return m__parent; }
    };

    /**
     * Legacy extended chord block used before GP4.
     */

    class chord_legacy_gp3_t : public kaitai::kstruct {

    public:

        chord_legacy_gp3_t(kaitai::kstream* p__io, guitar_pro_5_t::chord_legacy_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~chord_legacy_gp3_t();

    private:
        bool f_name_str;
        std::string m_name_str;

    public:
        std::string name_str();

    private:
        std::string m_header_skip;
        std::unique_ptr<gp_string_byte_length_t> m_name;
        int32_t m_first_fret;
        std::unique_ptr<std::vector<int32_t>> m_frets;
        std::string m_tail_skip;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::chord_legacy_t* m__parent;

    public:
        std::string header_skip() const { return m_header_skip; }
        gp_string_byte_length_t* name() const { return m_name.get(); }
        int32_t first_fret() const { return m_first_fret; }
        std::vector<int32_t>* frets() const { return m_frets.get(); }
        std::string tail_skip() const { return m_tail_skip; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::chord_legacy_t* _parent() const { return m__parent; }
    };

    /**
     * GP4-style extended chord block.
     */

    class chord_legacy_gp4_t : public kaitai::kstruct {

    public:

        chord_legacy_gp4_t(kaitai::kstream* p__io, guitar_pro_5_t::chord_legacy_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~chord_legacy_gp4_t();

    private:
        bool f_barre_fret_0;
        uint8_t m_barre_fret_0;
        bool n_barre_fret_0;

    public:
        bool _is_null_barre_fret_0() { barre_fret_0(); return n_barre_fret_0; };

    private:

    public:
        uint8_t barre_fret_0();

    private:
        bool f_barre_fret_1;
        uint8_t m_barre_fret_1;
        bool n_barre_fret_1;

    public:
        bool _is_null_barre_fret_1() { barre_fret_1(); return n_barre_fret_1; };

    private:

    public:
        uint8_t barre_fret_1();

    private:
        bool f_barre_fret_2;
        uint8_t m_barre_fret_2;
        bool n_barre_fret_2;

    public:
        bool _is_null_barre_fret_2() { barre_fret_2(); return n_barre_fret_2; };

    private:

    public:
        uint8_t barre_fret_2();

    private:
        bool f_barre_fret_3;
        uint8_t m_barre_fret_3;
        bool n_barre_fret_3;

    public:
        bool _is_null_barre_fret_3() { barre_fret_3(); return n_barre_fret_3; };

    private:

    public:
        uint8_t barre_fret_3();

    private:
        bool f_barre_fret_4;
        uint8_t m_barre_fret_4;
        bool n_barre_fret_4;

    public:
        bool _is_null_barre_fret_4() { barre_fret_4(); return n_barre_fret_4; };

    private:

    public:
        uint8_t barre_fret_4();

    private:
        bool f_name_str;
        std::string m_name_str;

    public:
        std::string name_str();

    private:
        bool f_number_of_barres_clamped;
        uint8_t m_number_of_barres_clamped;

    public:

        /**
         * Clamped to available raw entries (5).
         */
        uint8_t number_of_barres_clamped();

    private:
        std::string m_header_skip;
        std::unique_ptr<gp_string_byte_length_t> m_name;
        std::string m_skip_after_name;
        int32_t m_first_fret;
        std::unique_ptr<std::vector<int32_t>> m_frets;
        uint8_t m_number_of_barres;
        std::unique_ptr<std::vector<uint8_t>> m_barre_frets_raw;
        std::string m_tail_skip;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::chord_legacy_t* m__parent;

    public:
        std::string header_skip() const { return m_header_skip; }
        gp_string_byte_length_t* name() const { return m_name.get(); }
        std::string skip_after_name() const { return m_skip_after_name; }
        int32_t first_fret() const { return m_first_fret; }
        std::vector<int32_t>* frets() const { return m_frets.get(); }
        uint8_t number_of_barres() const { return m_number_of_barres; }
        std::vector<uint8_t>* barre_frets_raw() const { return m_barre_frets_raw.get(); }
        std::string tail_skip() const { return m_tail_skip; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::chord_legacy_t* _parent() const { return m__parent; }
    };

    /**
     * Direction indices (1-based, -1 means not set) appear since GP5.
     * The importer reads 19 s16 values and then skips 4 unknown bytes.
     */

    class directions_block_t : public kaitai::kstruct {

    public:

        directions_block_t(kaitai::kstream* p__io, guitar_pro_5_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~directions_block_t();

    private:
        std::unique_ptr<std::vector<int16_t>> m_direction_indices;
        std::string m_unknown_after_directions;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t* m__parent;

    public:
        std::vector<int16_t>* direction_indices() const { return m_direction_indices.get(); }
        std::string unknown_after_directions() const { return m_unknown_after_directions; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t* _parent() const { return m__parent; }
    };

    class gp_bool_t : public kaitai::kstruct {

    public:

        gp_bool_t(kaitai::kstream* p__io, guitar_pro_5_t::bend_point_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~gp_bool_t();

    private:
        bool f_as_bool;
        bool m_as_bool;

    public:
        bool as_bool();

    private:
        uint8_t m_value;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::bend_point_t* m__parent;

    public:
        uint8_t value() const { return m_value; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::bend_point_t* _parent() const { return m__parent; }
    };

    /**
     * Color as read by GpBinaryHelpers.gpReadColor(readAlpha = false).
     */

    class gp_color_t : public kaitai::kstruct {

    public:

        gp_color_t(kaitai::kstream* p__io, kaitai::kstruct* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~gp_color_t();

    private:
        uint8_t m_r;
        uint8_t m_g;
        uint8_t m_b;
        uint8_t m_unused_alpha;
        guitar_pro_5_t* m__root;
        kaitai::kstruct* m__parent;

    public:
        uint8_t r() const { return m_r; }
        uint8_t g() const { return m_g; }
        uint8_t b() const { return m_b; }
        uint8_t unused_alpha() const { return m_unused_alpha; }
        guitar_pro_5_t* _root() const { return m__root; }
        kaitai::kstruct* _parent() const { return m__parent; }
    };

    /**
     * Reads a byte-sized string length, then reads that many bytes, and
     * skips the remaining padding up to the fixed length.
     * Mirrors GpBinaryHelpers.gpReadStringByteLength.
     */

    class gp_string_byte_length_t : public kaitai::kstruct {

    public:

        gp_string_byte_length_t(uint32_t p_fixed_len, kaitai::kstream* p__io, kaitai::kstruct* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~gp_string_byte_length_t();

    private:
        bool f_value;
        std::string m_value;

    public:
        std::string value();

    private:
        uint8_t m_str_len;
        std::string m_raw;
        std::string m_padding;
        bool n_padding;

    public:
        bool _is_null_padding() { padding(); return n_padding; };

    private:
        uint32_t m_fixed_len;
        guitar_pro_5_t* m__root;
        kaitai::kstruct* m__parent;

    public:
        uint8_t str_len() const { return m_str_len; }
        std::string raw() const { return m_raw; }
        std::string padding() const { return m_padding; }
        uint32_t fixed_len() const { return m_fixed_len; }
        guitar_pro_5_t* _root() const { return m__root; }
        kaitai::kstruct* _parent() const { return m__parent; }
    };

    /**
     * Reads a 32-bit length, then that many bytes.
     */

    class gp_string_int_t : public kaitai::kstruct {

    public:

        gp_string_int_t(kaitai::kstream* p__io, guitar_pro_5_t::lyrics_line_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~gp_string_int_t();

    private:
        bool f_value;
        std::string m_value;

    public:
        std::string value();

    private:
        uint32_t m_str_len;
        std::string m_raw;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::lyrics_line_t* m__parent;

    public:
        uint32_t str_len() const { return m_str_len; }
        std::string raw() const { return m_raw; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::lyrics_line_t* _parent() const { return m__parent; }
    };

    /**
     * Reads a 32-bit size, skips one byte, then reads (size - 1) bytes.
     * Mirrors GpBinaryHelpers.gpReadStringIntByte.
     */

    class gp_string_int_byte_t : public kaitai::kstruct {

    public:

        gp_string_int_byte_t(kaitai::kstream* p__io, kaitai::kstruct* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~gp_string_int_byte_t();

    private:
        bool f_value;
        std::string m_value;

    public:
        std::string value();

    private:
        uint32_t m_str_len_with_byte;
        uint8_t m_unused_byte;
        std::string m_raw;
        bool n_raw;

    public:
        bool _is_null_raw() { raw(); return n_raw; };

    private:
        guitar_pro_5_t* m__root;
        kaitai::kstruct* m__parent;

    public:
        uint32_t str_len_with_byte() const { return m_str_len_with_byte; }
        uint8_t unused_byte() const { return m_unused_byte; }
        std::string raw() const { return m_raw; }
        guitar_pro_5_t* _root() const { return m__root; }
        kaitai::kstruct* _parent() const { return m__parent; }
    };

    /**
     * Skips a 32-bit integer, then reads a byte-sized string.
     * Mirrors GpBinaryHelpers.gpReadStringIntUnused.
     */

    class gp_string_int_unused_t : public kaitai::kstruct {

    public:

        gp_string_int_unused_t(kaitai::kstream* p__io, kaitai::kstruct* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~gp_string_int_unused_t();

    private:
        bool f_value;
        std::string m_value;

    public:
        std::string value();

    private:
        uint32_t m_unused_len;
        uint8_t m_str_len;
        std::string m_raw;
        guitar_pro_5_t* m__root;
        kaitai::kstruct* m__parent;

    public:
        uint32_t unused_len() const { return m_unused_len; }
        uint8_t str_len() const { return m_str_len; }
        std::string raw() const { return m_raw; }
        guitar_pro_5_t* _root() const { return m__root; }
        kaitai::kstruct* _parent() const { return m__parent; }
    };

    /**
     * Version header. Implemented as a byte array (instead of a string)
     * so that Kaitai expressions can index into it reliably in ksv.
     * The derived `version_number` is a GP3/GP4/GP5 heuristic.
     */

    class gp_version_t : public kaitai::kstruct {

    public:

        gp_version_t(uint32_t p_fixed_len, kaitai::kstream* p__io, guitar_pro_5_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~gp_version_t();

    private:
        bool f_version_number;
        int32_t m_version_number;

    public:

        /**
         * Heuristic version detection without string ops, based on the common
         * header "FICHIER GUITAR PRO vX.YY":
         * - raw_bytes[20] => major digit X
         * - raw_bytes[22..23] => minor digits YY
         * Examples: 3.00 -> 300, 4.06 -> 406, 5.10 -> 510.
         * If the header is unexpectedly short (str_len < 24), this falls back
         * to 500.
         */
        int32_t version_number();

    private:
        uint8_t m_str_len;
        std::unique_ptr<std::vector<uint8_t>> m_raw_bytes;
        std::string m_padding;
        bool n_padding;

    public:
        bool _is_null_padding() { padding(); return n_padding; };

    private:
        uint32_t m_fixed_len;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t* m__parent;

    public:
        uint8_t str_len() const { return m_str_len; }
        std::vector<uint8_t>* raw_bytes() const { return m_raw_bytes.get(); }
        std::string padding() const { return m_padding; }
        uint32_t fixed_len() const { return m_fixed_len; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t* _parent() const { return m__parent; }
    };

    class grace_effect_t : public kaitai::kstruct {

    public:

        grace_effect_t(kaitai::kstream* p__io, guitar_pro_5_t::note_effects_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~grace_effect_t();

    private:
        int8_t m_fret;
        int8_t m_dynamic;
        int8_t m_transition;
        uint8_t m_duration_ignored;
        uint8_t m_flags_gp5;
        bool n_flags_gp5;

    public:
        bool _is_null_flags_gp5() { flags_gp5(); return n_flags_gp5; };

    private:
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::note_effects_t* m__parent;

    public:
        int8_t fret() const { return m_fret; }
        int8_t dynamic() const { return m_dynamic; }
        int8_t transition() const { return m_transition; }
        uint8_t duration_ignored() const { return m_duration_ignored; }
        uint8_t flags_gp5() const { return m_flags_gp5; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::note_effects_t* _parent() const { return m__parent; }
    };

    /**
     * Lyrics block present since GP4.
     */

    class lyrics_block_t : public kaitai::kstruct {

    public:

        lyrics_block_t(kaitai::kstream* p__io, guitar_pro_5_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~lyrics_block_t();

    private:
        uint32_t m_lyrics_track_1_based;
        std::unique_ptr<std::vector<std::unique_ptr<lyrics_line_t>>> m_lines;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t* m__parent;

    public:
        uint32_t lyrics_track_1_based() const { return m_lyrics_track_1_based; }
        std::vector<std::unique_ptr<lyrics_line_t>>* lines() const { return m_lines.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t* _parent() const { return m__parent; }
    };

    class lyrics_line_t : public kaitai::kstruct {

    public:

        lyrics_line_t(kaitai::kstream* p__io, guitar_pro_5_t::lyrics_block_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~lyrics_line_t();

    private:
        uint32_t m_start_bar_1_based;
        std::unique_ptr<gp_string_int_t> m_text;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::lyrics_block_t* m__parent;

    public:
        uint32_t start_bar_1_based() const { return m_start_bar_1_based; }
        gp_string_int_t* text() const { return m_text.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::lyrics_block_t* _parent() const { return m__parent; }
    };

    /**
     * Master bar header. This follows the importer closely.
     */

    class master_bar_t : public kaitai::kstruct {

    public:

        master_bar_t(kaitai::kstream* p__io, guitar_pro_5_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~master_bar_t();

    private:
        uint8_t m_flags;
        uint8_t m_time_sig_numerator;
        bool n_time_sig_numerator;

    public:
        bool _is_null_time_sig_numerator() { time_sig_numerator(); return n_time_sig_numerator; };

    private:
        uint8_t m_time_sig_denominator;
        bool n_time_sig_denominator;

    public:
        bool _is_null_time_sig_denominator() { time_sig_denominator(); return n_time_sig_denominator; };

    private:
        uint8_t m_repeat_count_raw;
        bool n_repeat_count_raw;

    public:
        bool _is_null_repeat_count_raw() { repeat_count_raw(); return n_repeat_count_raw; };

    private:
        uint8_t m_alternate_endings_pre_gp5_mask;
        bool n_alternate_endings_pre_gp5_mask;

    public:
        bool _is_null_alternate_endings_pre_gp5_mask() { alternate_endings_pre_gp5_mask(); return n_alternate_endings_pre_gp5_mask; };

    private:
        std::unique_ptr<master_bar_section_t> m_section;
        bool n_section;

    public:
        bool _is_null_section() { section(); return n_section; };

    private:
        std::unique_ptr<master_bar_key_signature_t> m_key_signature;
        bool n_key_signature;

    public:
        bool _is_null_key_signature() { key_signature(); return n_key_signature; };

    private:
        std::string m_time_sig_padding_gp5;
        bool n_time_sig_padding_gp5;

    public:
        bool _is_null_time_sig_padding_gp5() { time_sig_padding_gp5(); return n_time_sig_padding_gp5; };

    private:
        uint8_t m_alternate_endings_gp5;
        bool n_alternate_endings_gp5;

    public:
        bool _is_null_alternate_endings_gp5() { alternate_endings_gp5(); return n_alternate_endings_gp5; };

    private:
        uint8_t m_triplet_feel_gp5;
        bool n_triplet_feel_gp5;

    public:
        bool _is_null_triplet_feel_gp5() { triplet_feel_gp5(); return n_triplet_feel_gp5; };

    private:
        uint8_t m_unknown_after_triplet_feel_gp5;
        bool n_unknown_after_triplet_feel_gp5;

    public:
        bool _is_null_unknown_after_triplet_feel_gp5() { unknown_after_triplet_feel_gp5(); return n_unknown_after_triplet_feel_gp5; };

    private:
        guitar_pro_5_t* m__root;
        guitar_pro_5_t* m__parent;

    public:
        uint8_t flags() const { return m_flags; }
        uint8_t time_sig_numerator() const { return m_time_sig_numerator; }
        uint8_t time_sig_denominator() const { return m_time_sig_denominator; }
        uint8_t repeat_count_raw() const { return m_repeat_count_raw; }

        /**
         * Pre-GP5 alternate endings value. Despite the name, alphaTab treats
         * this more like a repeat-count-style value than a strict bit mask.
         */
        uint8_t alternate_endings_pre_gp5_mask() const { return m_alternate_endings_pre_gp5_mask; }
        master_bar_section_t* section() const { return m_section.get(); }
        master_bar_key_signature_t* key_signature() const { return m_key_signature.get(); }
        std::string time_sig_padding_gp5() const { return m_time_sig_padding_gp5; }
        uint8_t alternate_endings_gp5() const { return m_alternate_endings_gp5; }
        uint8_t triplet_feel_gp5() const { return m_triplet_feel_gp5; }
        uint8_t unknown_after_triplet_feel_gp5() const { return m_unknown_after_triplet_feel_gp5; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t* _parent() const { return m__parent; }
    };

    class master_bar_key_signature_t : public kaitai::kstruct {

    public:

        master_bar_key_signature_t(kaitai::kstream* p__io, guitar_pro_5_t::master_bar_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~master_bar_key_signature_t();

    private:
        int8_t m_key_signature;
        uint8_t m_key_signature_type;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::master_bar_t* m__parent;

    public:
        int8_t key_signature() const { return m_key_signature; }
        uint8_t key_signature_type() const { return m_key_signature_type; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::master_bar_t* _parent() const { return m__parent; }
    };

    class master_bar_section_t : public kaitai::kstruct {

    public:

        master_bar_section_t(kaitai::kstream* p__io, guitar_pro_5_t::master_bar_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~master_bar_section_t();

    private:
        std::unique_ptr<gp_string_int_byte_t> m_text;
        std::unique_ptr<gp_color_t> m_color;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::master_bar_t* m__parent;

    public:
        gp_string_int_byte_t* text() const { return m_text.get(); }
        gp_color_t* color() const { return m_color.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::master_bar_t* _parent() const { return m__parent; }
    };

    /**
     * Mix table change event.
     */

    class mix_table_change_t : public kaitai::kstruct {

    public:

        mix_table_change_t(kaitai::kstream* p__io, guitar_pro_5_t::beat_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~mix_table_change_t();

    private:
        int8_t m_instrument;
        std::unique_ptr<rse_bank_t> m_rse_bank;
        bool n_rse_bank;

    public:
        bool _is_null_rse_bank() { rse_bank(); return n_rse_bank; };

    private:
        int8_t m_volume;
        int8_t m_balance;
        int8_t m_chorus;
        int8_t m_reverb;
        int8_t m_phaser;
        int8_t m_tremolo;
        std::unique_ptr<gp_string_int_byte_t> m_tempo_name;
        bool n_tempo_name;

    public:
        bool _is_null_tempo_name() { tempo_name(); return n_tempo_name; };

    private:
        int32_t m_tempo;
        uint8_t m_duration_volume;
        bool n_duration_volume;

    public:
        bool _is_null_duration_volume() { duration_volume(); return n_duration_volume; };

    private:
        uint8_t m_duration_balance;
        bool n_duration_balance;

    public:
        bool _is_null_duration_balance() { duration_balance(); return n_duration_balance; };

    private:
        uint8_t m_duration_chorus;
        bool n_duration_chorus;

    public:
        bool _is_null_duration_chorus() { duration_chorus(); return n_duration_chorus; };

    private:
        uint8_t m_duration_reverb;
        bool n_duration_reverb;

    public:
        bool _is_null_duration_reverb() { duration_reverb(); return n_duration_reverb; };

    private:
        uint8_t m_duration_phaser;
        bool n_duration_phaser;

    public:
        bool _is_null_duration_phaser() { duration_phaser(); return n_duration_phaser; };

    private:
        uint8_t m_duration_tremolo;
        bool n_duration_tremolo;

    public:
        bool _is_null_duration_tremolo() { duration_tremolo(); return n_duration_tremolo; };

    private:
        int8_t m_tempo_duration;
        bool n_tempo_duration;

    public:
        bool _is_null_tempo_duration() { tempo_duration(); return n_tempo_duration; };

    private:
        uint8_t m_tempo_hide;
        bool n_tempo_hide;

    public:
        bool _is_null_tempo_hide() { tempo_hide(); return n_tempo_hide; };

    private:
        uint8_t m_mix_table_flags;
        bool n_mix_table_flags;

    public:
        bool _is_null_mix_table_flags() { mix_table_flags(); return n_mix_table_flags; };

    private:
        int8_t m_wah_type;
        bool n_wah_type;

    public:
        bool _is_null_wah_type() { wah_type(); return n_wah_type; };

    private:
        std::unique_ptr<gp_string_int_byte_t> m_unknown_gp51_a;
        bool n_unknown_gp51_a;

    public:
        bool _is_null_unknown_gp51_a() { unknown_gp51_a(); return n_unknown_gp51_a; };

    private:
        std::unique_ptr<gp_string_int_byte_t> m_unknown_gp51_b;
        bool n_unknown_gp51_b;

    public:
        bool _is_null_unknown_gp51_b() { unknown_gp51_b(); return n_unknown_gp51_b; };

    private:
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::beat_t* m__parent;

    public:
        int8_t instrument() const { return m_instrument; }
        rse_bank_t* rse_bank() const { return m_rse_bank.get(); }
        int8_t volume() const { return m_volume; }
        int8_t balance() const { return m_balance; }
        int8_t chorus() const { return m_chorus; }
        int8_t reverb() const { return m_reverb; }
        int8_t phaser() const { return m_phaser; }
        int8_t tremolo() const { return m_tremolo; }
        gp_string_int_byte_t* tempo_name() const { return m_tempo_name.get(); }
        int32_t tempo() const { return m_tempo; }
        uint8_t duration_volume() const { return m_duration_volume; }
        uint8_t duration_balance() const { return m_duration_balance; }
        uint8_t duration_chorus() const { return m_duration_chorus; }
        uint8_t duration_reverb() const { return m_duration_reverb; }
        uint8_t duration_phaser() const { return m_duration_phaser; }
        uint8_t duration_tremolo() const { return m_duration_tremolo; }
        int8_t tempo_duration() const { return m_tempo_duration; }
        uint8_t tempo_hide() const { return m_tempo_hide; }
        uint8_t mix_table_flags() const { return m_mix_table_flags; }
        int8_t wah_type() const { return m_wah_type; }
        gp_string_int_byte_t* unknown_gp51_a() const { return m_unknown_gp51_a.get(); }
        gp_string_int_byte_t* unknown_gp51_b() const { return m_unknown_gp51_b.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::beat_t* _parent() const { return m__parent; }
    };

    /**
     * Single note entry controlled by note flags.
     */

    class note_t : public kaitai::kstruct {

    public:

        note_t(kaitai::kstream* p__io, guitar_pro_5_t::beat_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~note_t();

    private:
        uint8_t m_flags;
        uint8_t m_note_type;
        bool n_note_type;

    public:
        bool _is_null_note_type() { note_type(); return n_note_type; };

    private:
        uint8_t m_duration_pre_gp5;
        bool n_duration_pre_gp5;

    public:
        bool _is_null_duration_pre_gp5() { duration_pre_gp5(); return n_duration_pre_gp5; };

    private:
        uint8_t m_tuplet_pre_gp5;
        bool n_tuplet_pre_gp5;

    public:
        bool _is_null_tuplet_pre_gp5() { tuplet_pre_gp5(); return n_tuplet_pre_gp5; };

    private:
        int8_t m_dynamic;
        bool n_dynamic;

    public:
        bool _is_null_dynamic() { dynamic(); return n_dynamic; };

    private:
        int8_t m_fret;
        bool n_fret;

    public:
        bool _is_null_fret() { fret(); return n_fret; };

    private:
        int8_t m_left_hand_finger;
        bool n_left_hand_finger;

    public:
        bool _is_null_left_hand_finger() { left_hand_finger(); return n_left_hand_finger; };

    private:
        int8_t m_right_hand_finger;
        bool n_right_hand_finger;

    public:
        bool _is_null_right_hand_finger() { right_hand_finger(); return n_right_hand_finger; };

    private:
        double m_duration_percent;
        bool n_duration_percent;

    public:
        bool _is_null_duration_percent() { duration_percent(); return n_duration_percent; };

    private:
        uint8_t m_flags2_gp5;
        bool n_flags2_gp5;

    public:
        bool _is_null_flags2_gp5() { flags2_gp5(); return n_flags2_gp5; };

    private:
        std::unique_ptr<note_effects_t> m_effects;
        bool n_effects;

    public:
        bool _is_null_effects() { effects(); return n_effects; };

    private:
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::beat_t* m__parent;

    public:
        uint8_t flags() const { return m_flags; }
        uint8_t note_type() const { return m_note_type; }
        uint8_t duration_pre_gp5() const { return m_duration_pre_gp5; }
        uint8_t tuplet_pre_gp5() const { return m_tuplet_pre_gp5; }
        int8_t dynamic() const { return m_dynamic; }
        int8_t fret() const { return m_fret; }
        int8_t left_hand_finger() const { return m_left_hand_finger; }
        int8_t right_hand_finger() const { return m_right_hand_finger; }
        double duration_percent() const { return m_duration_percent; }
        uint8_t flags2_gp5() const { return m_flags2_gp5; }
        note_effects_t* effects() const { return m_effects.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::beat_t* _parent() const { return m__parent; }
    };

    /**
     * Note effects flags and their optional payloads.
     */

    class note_effects_t : public kaitai::kstruct {

    public:

        note_effects_t(kaitai::kstream* p__io, guitar_pro_5_t::note_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~note_effects_t();

    private:
        bool f_pre_gp4_slide_shift_flag;
        bool m_pre_gp4_slide_shift_flag;
        bool n_pre_gp4_slide_shift_flag;

    public:
        bool _is_null_pre_gp4_slide_shift_flag() { pre_gp4_slide_shift_flag(); return n_pre_gp4_slide_shift_flag; };

    private:

    public:

        /**
         * Pre-GP4: if this flag is set and no slide payload exists, alphaTab
         * implies a shift slide-out.
         */
        bool pre_gp4_slide_shift_flag();

    private:
        uint8_t m_flags;
        uint8_t m_flags2;
        bool n_flags2;

    public:
        bool _is_null_flags2() { flags2(); return n_flags2; };

    private:
        std::unique_ptr<bend_effect_t> m_bend;
        bool n_bend;

    public:
        bool _is_null_bend() { bend(); return n_bend; };

    private:
        std::unique_ptr<grace_effect_t> m_grace;
        bool n_grace;

    public:
        bool _is_null_grace() { grace(); return n_grace; };

    private:
        std::unique_ptr<tremolo_picking_effect_t> m_tremolo_picking;
        bool n_tremolo_picking;

    public:
        bool _is_null_tremolo_picking() { tremolo_picking(); return n_tremolo_picking; };

    private:
        std::unique_ptr<slide_effect_t> m_slide;
        bool n_slide;

    public:
        bool _is_null_slide() { slide(); return n_slide; };

    private:
        std::unique_ptr<artificial_harmonic_effect_t> m_artificial_harmonic;
        bool n_artificial_harmonic;

    public:
        bool _is_null_artificial_harmonic() { artificial_harmonic(); return n_artificial_harmonic; };

    private:
        std::unique_ptr<trill_effect_t> m_trill;
        bool n_trill;

    public:
        bool _is_null_trill() { trill(); return n_trill; };

    private:
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::note_t* m__parent;

    public:
        uint8_t flags() const { return m_flags; }
        uint8_t flags2() const { return m_flags2; }
        bend_effect_t* bend() const { return m_bend.get(); }
        grace_effect_t* grace() const { return m_grace.get(); }
        tremolo_picking_effect_t* tremolo_picking() const { return m_tremolo_picking.get(); }
        slide_effect_t* slide() const { return m_slide.get(); }
        artificial_harmonic_effect_t* artificial_harmonic() const { return m_artificial_harmonic.get(); }
        trill_effect_t* trill() const { return m_trill.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::note_t* _parent() const { return m__parent; }
    };

    /**
     * Page setup block present since GP5.
     */

    class page_setup_block_t : public kaitai::kstruct {

    public:

        page_setup_block_t(kaitai::kstream* p__io, guitar_pro_5_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~page_setup_block_t();

    private:
        std::string m_page_metrics_raw;
        uint16_t m_flags;
        std::unique_ptr<gp_string_int_byte_t> m_title_template;
        std::unique_ptr<gp_string_int_byte_t> m_subtitle_template;
        std::unique_ptr<gp_string_int_byte_t> m_artist_template;
        std::unique_ptr<gp_string_int_byte_t> m_album_template;
        std::unique_ptr<gp_string_int_byte_t> m_words_template;
        std::unique_ptr<gp_string_int_byte_t> m_music_template;
        std::unique_ptr<gp_string_int_byte_t> m_words_and_music_template;
        std::unique_ptr<gp_string_int_byte_t> m_copyright_template;
        std::unique_ptr<gp_string_int_byte_t> m_copyright_second_line_template;
        std::unique_ptr<gp_string_int_byte_t> m_page_number_format;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t* m__parent;

    public:

        /**
         * Page width/height/padding/size proportion (skipped by importer).
         */
        std::string page_metrics_raw() const { return m_page_metrics_raw; }
        uint16_t flags() const { return m_flags; }
        gp_string_int_byte_t* title_template() const { return m_title_template.get(); }
        gp_string_int_byte_t* subtitle_template() const { return m_subtitle_template.get(); }
        gp_string_int_byte_t* artist_template() const { return m_artist_template.get(); }
        gp_string_int_byte_t* album_template() const { return m_album_template.get(); }
        gp_string_int_byte_t* words_template() const { return m_words_template.get(); }
        gp_string_int_byte_t* music_template() const { return m_music_template.get(); }
        gp_string_int_byte_t* words_and_music_template() const { return m_words_and_music_template.get(); }
        gp_string_int_byte_t* copyright_template() const { return m_copyright_template.get(); }
        gp_string_int_byte_t* copyright_second_line_template() const { return m_copyright_second_line_template.get(); }
        gp_string_int_byte_t* page_number_format() const { return m_page_number_format.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t* _parent() const { return m__parent; }
    };

    /**
     * One of 64 playback channel entries.
     */

    class playback_information_t : public kaitai::kstruct {

    public:

        playback_information_t(kaitai::kstream* p__io, guitar_pro_5_t::playback_information_block_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~playback_information_t();

    private:
        uint32_t m_program;
        uint8_t m_volume;
        uint8_t m_balance;
        std::string m_reserved;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::playback_information_block_t* m__parent;

    public:
        uint32_t program() const { return m_program; }
        uint8_t volume() const { return m_volume; }
        uint8_t balance() const { return m_balance; }
        std::string reserved() const { return m_reserved; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::playback_information_block_t* _parent() const { return m__parent; }
    };

    class playback_information_block_t : public kaitai::kstruct {

    public:

        playback_information_block_t(kaitai::kstream* p__io, guitar_pro_5_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~playback_information_block_t();

    private:
        std::unique_ptr<std::vector<std::unique_ptr<playback_information_t>>> m_entries;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t* m__parent;

    public:
        std::vector<std::unique_ptr<playback_information_t>>* entries() const { return m_entries.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t* _parent() const { return m__parent; }
    };

    /**
     * RSE bank descriptor (4x int32, skipped by importer).
     */

    class rse_bank_t : public kaitai::kstruct {

    public:

        rse_bank_t(kaitai::kstream* p__io, kaitai::kstruct* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~rse_bank_t();

    private:
        int32_t m_instrument;
        int32_t m_variation;
        int32_t m_soundbank;
        int32_t m_unknown;
        guitar_pro_5_t* m__root;
        kaitai::kstruct* m__parent;

    public:
        int32_t instrument() const { return m_instrument; }
        int32_t variation() const { return m_variation; }
        int32_t soundbank() const { return m_soundbank; }
        int32_t unknown() const { return m_unknown; }
        guitar_pro_5_t* _root() const { return m__root; }
        kaitai::kstruct* _parent() const { return m__parent; }
    };

    class score_information_t : public kaitai::kstruct {

    public:

        score_information_t(kaitai::kstream* p__io, guitar_pro_5_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~score_information_t();

    private:
        std::unique_ptr<gp_string_int_unused_t> m_title;
        std::unique_ptr<gp_string_int_unused_t> m_subtitle;
        std::unique_ptr<gp_string_int_unused_t> m_artist;
        std::unique_ptr<gp_string_int_unused_t> m_album;
        std::unique_ptr<gp_string_int_unused_t> m_words;
        std::unique_ptr<gp_string_int_unused_t> m_music;
        bool n_music;

    public:
        bool _is_null_music() { music(); return n_music; };

    private:
        std::unique_ptr<gp_string_int_unused_t> m_copyright;
        std::unique_ptr<gp_string_int_unused_t> m_tab;
        std::unique_ptr<gp_string_int_unused_t> m_instructions;
        uint32_t m_notice_line_count;
        std::unique_ptr<std::vector<std::unique_ptr<gp_string_int_unused_t>>> m_notice_lines;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t* m__parent;

    public:
        gp_string_int_unused_t* title() const { return m_title.get(); }
        gp_string_int_unused_t* subtitle() const { return m_subtitle.get(); }
        gp_string_int_unused_t* artist() const { return m_artist.get(); }
        gp_string_int_unused_t* album() const { return m_album.get(); }
        gp_string_int_unused_t* words() const { return m_words.get(); }
        gp_string_int_unused_t* music() const { return m_music.get(); }
        gp_string_int_unused_t* copyright() const { return m_copyright.get(); }
        gp_string_int_unused_t* tab() const { return m_tab.get(); }
        gp_string_int_unused_t* instructions() const { return m_instructions.get(); }
        uint32_t notice_line_count() const { return m_notice_line_count; }
        std::vector<std::unique_ptr<gp_string_int_unused_t>>* notice_lines() const { return m_notice_lines.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t* _parent() const { return m__parent; }
    };

    class slide_effect_t : public kaitai::kstruct {

    public:

        slide_effect_t(kaitai::kstream* p__io, guitar_pro_5_t::note_effects_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~slide_effect_t();

    private:
        int8_t m_slide_type;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::note_effects_t* m__parent;

    public:
        int8_t slide_type() const { return m_slide_type; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::note_effects_t* _parent() const { return m__parent; }
    };

    /**
     * Track header as parsed by readTrack.
     */

    class track_t : public kaitai::kstruct {

    public:

        track_t(kaitai::kstream* p__io, guitar_pro_5_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~track_t();

    private:
        bool f_name_str;
        std::string m_name_str;

    public:
        std::string name_str();

    private:
        uint8_t m_flags;
        std::unique_ptr<gp_string_byte_length_t> m_name;
        uint32_t m_string_count;
        std::unique_ptr<std::vector<int32_t>> m_tunings_all;
        int32_t m_port;
        int32_t m_channel_index_1_based;
        int32_t m_effect_channel_index_1_based;
        int32_t m_fret_count;
        int32_t m_capo;
        std::unique_ptr<gp_color_t> m_color;
        std::unique_ptr<track_gp5_extras_t> m_gp5_extras;
        bool n_gp5_extras;

    public:
        bool _is_null_gp5_extras() { gp5_extras(); return n_gp5_extras; };

    private:
        guitar_pro_5_t* m__root;
        guitar_pro_5_t* m__parent;

    public:
        uint8_t flags() const { return m_flags; }
        gp_string_byte_length_t* name() const { return m_name.get(); }
        uint32_t string_count() const { return m_string_count; }
        std::vector<int32_t>* tunings_all() const { return m_tunings_all.get(); }
        int32_t port() const { return m_port; }
        int32_t channel_index_1_based() const { return m_channel_index_1_based; }
        int32_t effect_channel_index_1_based() const { return m_effect_channel_index_1_based; }
        int32_t fret_count() const { return m_fret_count; }
        int32_t capo() const { return m_capo; }
        gp_color_t* color() const { return m_color.get(); }
        track_gp5_extras_t* gp5_extras() const { return m_gp5_extras.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t* _parent() const { return m__parent; }
    };

    /**
     * GP5.1 track extras.
     */

    class track_gp51_extras_t : public kaitai::kstruct {

    public:

        track_gp51_extras_t(kaitai::kstream* p__io, guitar_pro_5_t::track_gp5_extras_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~track_gp51_extras_t();

    private:
        std::string m_eq_3_band;
        std::unique_ptr<gp_string_int_byte_t> m_effect_name;
        std::unique_ptr<gp_string_int_byte_t> m_effect_category;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::track_gp5_extras_t* m__parent;

    public:
        std::string eq_3_band() const { return m_eq_3_band; }
        gp_string_int_byte_t* effect_name() const { return m_effect_name.get(); }
        gp_string_int_byte_t* effect_category() const { return m_effect_category.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::track_gp5_extras_t* _parent() const { return m__parent; }
    };

    /**
     * Additional GP5/GP5.1 track fields.
     */

    class track_gp5_extras_t : public kaitai::kstruct {

    public:

        track_gp5_extras_t(kaitai::kstream* p__io, guitar_pro_5_t::track_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~track_gp5_extras_t();

    private:
        uint8_t m_staff_flags;
        uint8_t m_midi_auto_flags;
        uint8_t m_rse_auto_accentuation;
        uint8_t m_bank;
        uint8_t m_human_playing;
        int32_t m_clef_mode;
        int32_t m_unknown_a;
        int32_t m_unknown_b;
        std::string m_unknown_10;
        uint8_t m_unknown_c;
        uint8_t m_unknown_d;
        std::unique_ptr<rse_bank_t> m_rse_bank;
        std::unique_ptr<track_gp51_extras_t> m_gp51_extras;
        bool n_gp51_extras;

    public:
        bool _is_null_gp51_extras() { gp51_extras(); return n_gp51_extras; };

    private:
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::track_t* m__parent;

    public:
        uint8_t staff_flags() const { return m_staff_flags; }
        uint8_t midi_auto_flags() const { return m_midi_auto_flags; }
        uint8_t rse_auto_accentuation() const { return m_rse_auto_accentuation; }
        uint8_t bank() const { return m_bank; }
        uint8_t human_playing() const { return m_human_playing; }
        int32_t clef_mode() const { return m_clef_mode; }
        int32_t unknown_a() const { return m_unknown_a; }
        int32_t unknown_b() const { return m_unknown_b; }
        std::string unknown_10() const { return m_unknown_10; }
        uint8_t unknown_c() const { return m_unknown_c; }
        uint8_t unknown_d() const { return m_unknown_d; }
        rse_bank_t* rse_bank() const { return m_rse_bank.get(); }
        track_gp51_extras_t* gp51_extras() const { return m_gp51_extras.get(); }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::track_t* _parent() const { return m__parent; }
    };

    class tremolo_picking_effect_t : public kaitai::kstruct {

    public:

        tremolo_picking_effect_t(kaitai::kstream* p__io, guitar_pro_5_t::note_effects_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~tremolo_picking_effect_t();

    private:
        uint8_t m_marks;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::note_effects_t* m__parent;

    public:
        uint8_t marks() const { return m_marks; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::note_effects_t* _parent() const { return m__parent; }
    };

    class trill_effect_t : public kaitai::kstruct {

    public:

        trill_effect_t(kaitai::kstream* p__io, guitar_pro_5_t::note_effects_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~trill_effect_t();

    private:
        uint8_t m_trill_fret;
        uint8_t m_trill_speed;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::note_effects_t* m__parent;

    public:
        uint8_t trill_fret() const { return m_trill_fret; }
        uint8_t trill_speed() const { return m_trill_speed; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::note_effects_t* _parent() const { return m__parent; }
    };

    class voice_t : public kaitai::kstruct {

    public:

        voice_t(track_t* p_track, kaitai::kstream* p__io, guitar_pro_5_t::bar_for_track_t* p__parent = nullptr, guitar_pro_5_t* p__root = nullptr);

    private:
        void _read();
        void _clean_up();

    public:
        ~voice_t();

    private:
        uint32_t m_beat_count;
        std::unique_ptr<std::vector<std::unique_ptr<beat_t>>> m_beats;
        bool n_beats;

    public:
        bool _is_null_beats() { beats(); return n_beats; };

    private:
        track_t* m_track;
        guitar_pro_5_t* m__root;
        guitar_pro_5_t::bar_for_track_t* m__parent;

    public:
        uint32_t beat_count() const { return m_beat_count; }
        std::vector<std::unique_ptr<beat_t>>* beats() const { return m_beats.get(); }
        track_t* track() const { return m_track; }
        guitar_pro_5_t* _root() const { return m__root; }
        guitar_pro_5_t::bar_for_track_t* _parent() const { return m__parent; }
    };

private:
    std::unique_ptr<gp_version_t> m_version;
    std::unique_ptr<score_information_t> m_score_info;
    uint8_t m_global_triplet_feel_pre_gp5;
    bool n_global_triplet_feel_pre_gp5;

public:
    bool _is_null_global_triplet_feel_pre_gp5() { global_triplet_feel_pre_gp5(); return n_global_triplet_feel_pre_gp5; };

private:
    std::unique_ptr<lyrics_block_t> m_lyrics;
    bool n_lyrics;

public:
    bool _is_null_lyrics() { lyrics(); return n_lyrics; };

private:
    std::string m_rse_master_settings;
    bool n_rse_master_settings;

public:
    bool _is_null_rse_master_settings() { rse_master_settings(); return n_rse_master_settings; };

private:
    std::unique_ptr<page_setup_block_t> m_page_setup;
    bool n_page_setup;

public:
    bool _is_null_page_setup() { page_setup(); return n_page_setup; };

private:
    std::unique_ptr<gp_string_int_byte_t> m_tempo_label;
    bool n_tempo_label;

public:
    bool _is_null_tempo_label() { tempo_label(); return n_tempo_label; };

private:
    uint32_t m_tempo;
    uint8_t m_hide_tempo;
    bool n_hide_tempo;

public:
    bool _is_null_hide_tempo() { hide_tempo(); return n_hide_tempo; };

private:
    uint32_t m_key_signature_and_octave_raw;
    uint8_t m_octave_extra;
    bool n_octave_extra;

public:
    bool _is_null_octave_extra() { octave_extra(); return n_octave_extra; };

private:
    std::unique_ptr<playback_information_block_t> m_playback_infos;
    std::unique_ptr<directions_block_t> m_directions;
    bool n_directions;

public:
    bool _is_null_directions() { directions(); return n_directions; };

private:
    uint32_t m_bar_count;
    uint32_t m_track_count;
    std::unique_ptr<std::vector<std::unique_ptr<master_bar_t>>> m_master_bars;
    std::unique_ptr<std::vector<std::unique_ptr<track_t>>> m_tracks;
    std::unique_ptr<std::vector<std::unique_ptr<bar_set_t>>> m_bars;
    std::string m_remaining;
    guitar_pro_5_t* m__root;
    kaitai::kstruct* m__parent;

public:
    gp_version_t* version() const { return m_version.get(); }
    score_information_t* score_info() const { return m_score_info.get(); }

    /**
     * Pre-GP5 global triplet feel flag (bool in importer).
     */
    uint8_t global_triplet_feel_pre_gp5() const { return m_global_triplet_feel_pre_gp5; }
    lyrics_block_t* lyrics() const { return m_lyrics.get(); }

    /**
     * RSE master settings block (skipped by importer).
     */
    std::string rse_master_settings() const { return m_rse_master_settings; }
    page_setup_block_t* page_setup() const { return m_page_setup.get(); }
    gp_string_int_byte_t* tempo_label() const { return m_tempo_label.get(); }
    uint32_t tempo() const { return m_tempo; }
    uint8_t hide_tempo() const { return m_hide_tempo; }

    /**
     * Importer reads and ignores this 32-bit field.
     */
    uint32_t key_signature_and_octave_raw() const { return m_key_signature_and_octave_raw; }
    uint8_t octave_extra() const { return m_octave_extra; }
    playback_information_block_t* playback_infos() const { return m_playback_infos.get(); }
    directions_block_t* directions() const { return m_directions.get(); }
    uint32_t bar_count() const { return m_bar_count; }
    uint32_t track_count() const { return m_track_count; }
    std::vector<std::unique_ptr<master_bar_t>>* master_bars() const { return m_master_bars.get(); }
    std::vector<std::unique_ptr<track_t>>* tracks() const { return m_tracks.get(); }
    std::vector<std::unique_ptr<bar_set_t>>* bars() const { return m_bars.get(); }

    /**
     * Any bytes left after the parsed structure.
     */
    std::string remaining() const { return m_remaining; }
    guitar_pro_5_t* _root() const { return m__root; }
    kaitai::kstruct* _parent() const { return m__parent; }
};
