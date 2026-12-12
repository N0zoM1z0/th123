#pragma once
#include <stddef.h>
#include <deque>
#include "battle/SpellRuntime.hpp"

namespace th123 {
class YukariActionStateView;
extern int g_match_identifier;
extern short g_info_mode_value_6fa88c;
unsigned __cdecl yukari_random(int);
unsigned __cdecl yukari_random_u32();
float __cdecl yukari_atan(float, float);
float __cdecl sqrt_float_value(float);
float __cdecl absolute_scalar_float(float);
float __cdecl yukari_sine(float);
float __cdecl yukari_cosine(float);
float __fastcall yukari_surface(YukariActionStateView *);
struct YukariActionScratch { void reset(); };
struct YukariAuxiliary { unsigned char pad_000[0xe8]; float field_e8; float field_ec; unsigned char pad_0f0[0x8]; float field_f8; float field_fc; unsigned char pad_100[0x4]; signed char facing_104; };
struct YukariFrameData { unsigned char pad_000[0x98]; int offset_x_98; int offset_y_9c; };

// Partial receiver; never instantiate as a recovered complete Fighter.
class YukariActionStateView {
public:
    virtual void scalar_delete_slot_00();
    virtual int set_action_sequence_and_finalize(short, int);
    virtual int set_action_and_finalize(short);
    virtual int select_sequence(int);
    virtual int reset_sequence();
    virtual unsigned char next_sequence_block();
    virtual int previous_sequence_block();
    virtual int set_sequence_frame(short);
    virtual unsigned char next_sequence_frame();

    void dispatch_character_wave_handle(unsigned);
    void dispatch_action_state_vslot28();
    int is_in_hitstun();
    int is_grounded_input();
    void set_walk_velocity(float);
    void replace_auxiliary(short);
    void release_auxiliary();
    unsigned char landing();
    int crossed();
    signed char classify_fighter_x_boundary();
    unsigned char advance();
    void zero_motion();
    void event(unsigned);
    void flip();
    unsigned char directional(int);
    void layout(float);
    int spawn(int, float, float, signed char, signed char, const void *, int);
    void effect(int, float, float, unsigned char, int);
    void counter(int, int);
    int phase_counter(int);
    void texture(signed char, short);
    void finalize(int);
    void copy_health();
    void sequence_window(signed char, signed char, int);
    void secondary_cycle();
    void advance_secondary_cycle();
    void common_update();

    unsigned char pad_004[0xe8];
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x4];
    float acceleration_y_100;
    signed char facing_104;
    unsigned char pad_105[0x3];
    float field_108;
    float field_10c;
    unsigned char pad_110[0x3];
    unsigned char byte_113;
    unsigned char pad_114[0x8];
    float field_11c;
    unsigned char pad_120[0xc];
    float field_12c;
    unsigned char pad_130[0xc];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    short frame_timer_142;
    int time_counter_144;
    unsigned char pad_148[0xc];
    YukariAuxiliary *aux_154;
    YukariFrameData *frame_data_158;
    unsigned char pad_15c[0xc];
    YukariActionStateView *owner_168;
    unsigned char pad_16c[0x4];
    YukariActionStateView *fighter_170;
    unsigned char pad_174[0x10];
    short health_184;
    unsigned char pad_186[0x6];
    unsigned char byte_18c;
    unsigned char pad_18d[0x3];
    int field_190;
    unsigned char byte_194;
    unsigned char pad_195[0x1];
    short word_196;
    unsigned char pad_198[0x302];
    unsigned char byte_49a;
    unsigned char byte_49b;
    unsigned char pad_49c[0x2];
    short word_49e;
    unsigned char pad_4a0[0x6];
    short word_4a6;
    short word_4a8;
    unsigned char pad_4aa[0x2];
    unsigned char byte_4ac;
    unsigned char pad_4ad[0x6f];
    short word_51c;
    unsigned char pad_51e[0x2];
    short word_520;
    short word_522;
    unsigned char pad_524[0x8];
    int weather_52c;
    unsigned char pad_530[0x41];
    unsigned char byte_571;
    unsigned char byte_572;
    unsigned char pad_573[0x73];
    signed char byte_5e6;
    unsigned char pad_5e7[0x1];
    std::deque<FighterSequenceSlot> cards_5e8;
    unsigned char pad_5fc[0xa9];
    signed char byte_6a5;
    signed char byte_6a6;
    signed char byte_6a7;
    signed char byte_6a8;
    signed char byte_6a9;
    unsigned char pad_6aa[0x1];
    signed char byte_6ab;
    unsigned char pad_6ac[0x1];
    signed char byte_6ad;
    unsigned char pad_6ae[0x47];
    unsigned char byte_6f5;
    unsigned char pad_6f6[0x56];
    float field_74c;
    unsigned char pad_750[0x4];
    int field_754;
    int field_758;
    int field_75c;
    int field_760;
    int field_764;
    int field_768;
    unsigned char pad_76c[0x60];
    unsigned char byte_7cc;
    unsigned char pad_7cd[0x3];
    short word_7d0;
    short word_7d2;
    short word_7d4;
    short word_7d6;
    short word_7d8;
    unsigned char pad_7da[0x2];
    float field_7dc;
    float field_7e0;
    float field_7e4;
    unsigned char pad_7e8[0xc];
    unsigned char byte_7f4;
    unsigned char byte_7f5;
    unsigned char pad_7f6[0x16];
    unsigned char byte_80c;
    unsigned char pad_80d[0xb];
    short word_818;
    short word_81a;
    short word_81c;
    short word_81e;
    short word_820;
    unsigned char pad_822[0x6a];
    short word_88c;
    short word_88e;
    short word_890;
    unsigned char pad_892[0x16];
    short word_8a8;
    short word_8aa;
    short word_8ac;
    unsigned char pad_8ae[0x2];
    short word_8b0;
    short word_8b2;
    short word_8b4;
    unsigned char pad_8b6[0x2];
    float field_8b8[3];
    float field_8c4[3];
    __forceinline bool entry(short seq) {
        return !time_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_index_13e == seq;
    }
    __forceinline void reset_action_scratch() {
        reinterpret_cast<YukariActionScratch *>(reinterpret_cast<unsigned char *>(this) + 4)->reset();
    }
    __forceinline void dash_dust(bool reverse) {
        double base = x_ec + 50.0;
        if (reverse) {
            effect(124, static_cast<float>(base - static_cast<float>(yukari_random_u32() % 100u)),
                   static_cast<float>(static_cast<float>(yukari_random_u32() % 200u) + y_f0),
                   static_cast<unsigned char>(-facing_104), 1);
        } else {
            effect(124, static_cast<float>(base - static_cast<float>(yukari_random_u32() % 100u)),
                   static_cast<float>(static_cast<float>(yukari_random_u32() % 200u) + y_f0),
                   static_cast<unsigned char>(facing_104), 1);
        }
    }
    __forceinline void dash_effects(bool reverse, double height, bool ahead) {
        if (reverse) {
            effect(125, ahead ? static_cast<float>(80 * static_cast<signed char>(-facing_104) + static_cast<double>(x_ec)) : x_ec,
                   static_cast<float>(y_f0 + height), static_cast<unsigned char>(-facing_104), 1);
            effect(126, x_ec, static_cast<float>(y_f0 + height), static_cast<unsigned char>(-facing_104), 1);
        } else {
            effect(125, ahead ? static_cast<float>(80 * facing_104 + static_cast<double>(x_ec)) : x_ec,
                   static_cast<float>(y_f0 + height), static_cast<unsigned char>(facing_104), 1);
            effect(126, x_ec, static_cast<float>(y_f0 + height), static_cast<unsigned char>(facing_104), 1);
        }
        event(31);
    }
    __forceinline void idle_motion() {
        if (!byte_49a) { zero_motion(); return; }
        if (velocity_x_f4 > 0.0f) {
            velocity_x_f4 = static_cast<float>(velocity_x_f4 - 0.5);
            if (velocity_x_f4 < 0.0f) { zero_motion(); byte_49a = 0; }
        }
        if (velocity_x_f4 < 0.0f) {
            velocity_x_f4 = static_cast<float>(velocity_x_f4 + 0.5);
            if (velocity_x_f4 > 0.0f) { zero_motion(); byte_49a = 0; }
        }
    }
    __forceinline void ground_face() {
        if (x_ec > fighter_170->x_ec) facing_104 = -1;
        if (x_ec < fighter_170->x_ec) facing_104 = 1;
    }
    __forceinline void normal_jump(float vx) {
        if (!sequence_index_13e) {
            landing();
            if (!sequence_index_13e && !byte_49a) zero_motion();
        }
        if (sequence_index_13e > 0) {
            velocity_y_f8 -= acceleration_y_100;
            if (static_cast<unsigned char>(crossed())) {
                set_action_and_finalize(10); y_f0 = yukari_surface(this); zero_motion(); return;
            }
        }
        advance();
        if (entry(1)) { set_walk_velocity(vx); velocity_y_f8 = 12.5f; acceleration_y_100 = 0.55f; byte_49a = 0; }
    }
    __forceinline void spawn_offset(int object, int xoff, double height, float *p, int count) {
        spawn(object,
            xoff == 0 ? x_ec : static_cast<float>(xoff * facing_104 + static_cast<double>(x_ec)),
            static_cast<float>(y_f0 + height), facing_104, 1, p, count);
    }
    __forceinline void ensure_recovery_object() {
        if (!word_890) { word_890 = 1; spawn(999, x_ec, y_f0, facing_104, -1, 0, 0); }
    }
    __forceinline void recovery_land(short action) {
        word_7d0 = static_cast<short>(100 * static_cast<int>(velocity_x_f4));
        word_7d2 = static_cast<short>(100 * static_cast<int>(velocity_y_f8));
        zero_motion(); y_f0 = yukari_surface(this); set_action_and_finalize(action);
    }
    __forceinline void weather_slow() {
        if (weather_52c == 18) g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * 0.75);
    }
    __forceinline void recovery_land_wake(float normal_layout) {
        if (byte_80c) { weather_slow(); recovery_land(89); layout(5.0f); event(22); }
        else { recovery_land(97); layout(normal_layout); event(22); }
    }
    __forceinline void recovery_slide(double step, bool counter_velocity) {
        if (classify_fighter_x_boundary() && velocity_x_f4 < 0.0f) {
            velocity_x_f4 = static_cast<float>(velocity_x_f4 + step);
            if (velocity_x_f4 > 0.0f) velocity_x_f4 = 0.0f;
            if (byte_4ac) field_74c = counter_velocity ? static_cast<float>(word_7d0 * -2.0) : velocity_x_f4;
        }
    }
    __forceinline bool recovery_entry_sequence() {
        if (entry(1)) { ensure_recovery_object(); if (velocity_y_f8 != 0.0f) { if (velocity_x_f4 == 0.0f) select_sequence(3); else select_sequence(2); return true; } }
        return false;
    }
    __forceinline void packet981(float mode) {
        float p[3] = {0.0f, 0.0f, mode}; spawn(981, x_ec, y_f0, facing_104, -1, p, 3);
    }
    __forceinline void packet981_pair() {
        float p[3] = {0.0f, 0.0f, 0.0f}; spawn(981, x_ec, y_f0, facing_104, -1, p, 3);
        p[2] = 6.0f; spawn(981, x_ec, y_f0, facing_104, -1, p, 3);
    }
    __forceinline bool recover_action() {
        if (!advance()) return false;
        if (byte_7cc == 2) { set_action_and_finalize(700); word_51c = 3; word_520 = 3; return true; }
        set_action_and_finalize(0); if (field_758 > 0) set_action_and_finalize(1); return false;
    }
    __forceinline void decelerate(double amount, bool clear) {
        velocity_x_f4 = static_cast<float>(velocity_x_f4 - amount);
        if (velocity_x_f4 < 0.0f) { velocity_x_f4 = 0.0f; if (clear) byte_49a = 0; }
    }
    __forceinline void packet848(float mode, int layer) {
        float p[3] = {0.0f, 0.0f, mode}; spawn(848, x_ec, y_f0, facing_104, layer, p, 3);
    }
    __forceinline void aim800(float cap) {
        field_7e4 = -yukari_atan(fighter_170->y_f0 - y_f0, static_cast<float>((fighter_170->x_ec - x_ec) * static_cast<double>(facing_104)));
        if (field_7e4 < -cap) field_7e4 = -cap;
        if (field_7e4 > cap) field_7e4 = cap;
    }
    __forceinline void charge800() {
        next_sequence_block();
        effect(62, static_cast<float>(30 * facing_104 + static_cast<double>(x_ec)), static_cast<float>(y_f0 + 190.0), static_cast<unsigned char>(facing_104), 1);
    }
    __forceinline void fan800(double height, bool air, int x = 82) {
        if (word_7d0 != 1) return;
        if (!sequence_index_13e) {
            if (word_7d2 % 3 == 0 && word_7d4 < 5) {
                field_190 = 1; if (air && !word_7d4) counter(200, 45);
                float p[3]; for (int n = 0; n < 45; n += 15) { p[0] = static_cast<float>((field_7e4 - 20.0) + 10 * word_7d4 + n - 15.0); p[1] = 10.0f; p[2] = 0.0f; spawn_offset(800, x, height, p, 3); }
                phase_counter(10); dispatch_character_wave_handle(2); ++word_7d4;
            }
        } else {
            if (word_7d2 % 3 == (air ? 1 : 0) && word_7d4 < 5) {
                field_190 = 1; if (air && !word_7d4) counter(200, 45);
                float p[3]; for (int n = 0; n < 75; n += 15) { p[0] = static_cast<float>((field_7e4 - 20.0) + 10 * word_7d4 + n - 30.0); p[1] = 10.0f; p[2] = 0.0f; spawn_offset(800, x, height, p, 3); }
                phase_counter(10); dispatch_character_wave_handle(2); ++word_7d4;
            }
        }
        ++word_7d2;
    }
    __forceinline void ground800() {
        landing(); if (!field_760) byte_7f4 = 0; fan800(135.0, false);
        if (advance()) set_action_and_finalize(0); if (entry(1)) { set_action_and_finalize(0); return; }
        if (!sequence_index_13e) {
            if (!frame_timer_142 && frame_index_140 == 2 && byte_7f4) { charge800(); return; }
            if (!frame_timer_142 && frame_index_140 == 3) {
                word_7d0 = 1;
                field_7e4 = -yukari_atan(fighter_170->y_f0 - y_f0, static_cast<float>((fighter_170->x_ec - x_ec) * static_cast<double>(facing_104)));
                counter(200, 45);
                if (field_7e4 < -30.0f) field_7e4 = -30.0f; if (field_7e4 > 30.0f) field_7e4 = 30.0f;
            }
        }
        if (sequence_index_13e == 1 && !frame_timer_142 && frame_index_140 == 2) { word_7d0 = 1; counter(200, 45); aim800(30.0f); }
    }
    __forceinline void fan801(int x, double y, float angle) {
        float p[4];
        for (float n = 0.0f; n < 2.0f; n = static_cast<float>(n + 1.0)) { p[0] = angle; p[1] = 10.0f; p[2] = 0.0f; p[3] = static_cast<float>(5.0 + n * 5.0); spawn_offset(801, x, y, p, 4); }
        for (float n = 0.0f; n < 2.0f; n = static_cast<float>(n + 1.0)) { p[0] = angle; p[1] = -10.0f; p[2] = 0.0f; p[3] = static_cast<float>(n * 5.0 + 5.0); spawn_offset(801, x, y, p, 4); }
        p[0] = angle; p[1] = 0.0f; p[2] = 0.0f; p[3] = 0.0f; spawn_offset(801, x, y, p, 4);
    }
    __forceinline void split801(int x, double y) {
        float p[4];
        for (float n = 0.0f; n < 3.0f; n = static_cast<float>(n + 1.0)) { p[0] = -90.0f; p[1] = 10.0f; p[2] = 5.0f; p[3] = static_cast<float>(n * 5.0 + 10.0); spawn_offset(801, x, y, p, 4); }
        for (float n = 0.0f; n < 3.0f; n = static_cast<float>(n + 1.0)) { p[0] = 90.0f; p[1] = 10.0f; p[2] = 6.0f; p[3] = static_cast<float>(n * 5.0 + 10.0); spawn_offset(801, x, y, p, 4); }
    }
    __forceinline void ground810(int &control, int frame, int x) {
        landing(); byte_18c = 0; if (!control) byte_7f4 = 0;
        if (advance()) set_action_and_finalize(0); if (entry(1)) { set_action_and_finalize(0); return; }
        if (!sequence_index_13e && !frame_timer_142 && frame_index_140 == frame) { field_190 = 1; counter(200, 120); phase_counter(50); float p[3] = {0.0f, 0.0f, 0.0f}; spawn(810, static_cast<float>(x * facing_104 + static_cast<double>(x_ec)), 0.0f, facing_104, 1, p, 3); dispatch_character_wave_handle(10); }
    }
    __forceinline void air810(int &control, int x) {
        if (sequence_index_13e == 2) landing();
        else { velocity_y_f8 -= acceleration_y_100; if (static_cast<unsigned char>(crossed())) { y_f0 = yukari_surface(this); zero_motion(); select_sequence(2); return; } }
        byte_18c = 0; if (!control) byte_7f4 = 0;
        if (advance()) set_action_and_finalize(0); if (entry(1) || entry(2)) { set_action_and_finalize(9); return; }
        if (!sequence_index_13e) { if (!frame_timer_142 && frame_index_140 == 4) { field_190 = 1; counter(200, 120); phase_counter(50); float p[3] = {0.0f, 0.0f, 0.0f}; spawn(810, static_cast<float>(x * facing_104 + static_cast<double>(x_ec)), 640.0f, facing_104, 1, p, 3); dispatch_character_wave_handle(10); } if (!frame_timer_142 && frame_index_140 == 7) acceleration_y_100 = 0.5f; }
    }
    __forceinline void ground811(int &control) {
        landing(); byte_18c = 4; if (!control) byte_7f4 = 0;
        if (advance()) set_action_and_finalize(0); if (entry(1)) { set_action_and_finalize(0); return; }
        if (!sequence_index_13e && !frame_timer_142 && frame_index_140 == 5) { counter(200, 120); phase_counter(50); float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(811, 100, 145.0, p, 3); dispatch_character_wave_handle(17); }
    }
    __forceinline void ground812(int &control, int x, double y) {
        landing(); byte_18c = 8; if (!control) byte_7f4 = 0;
        if (advance()) set_action_and_finalize(0); if (entry(1)) { set_action_and_finalize(0); return; }
        if (!sequence_index_13e) {
            if (!frame_timer_142 && frame_index_140 == 4 && byte_7f4) { next_sequence_block(); effect(62, static_cast<float>(x_ec - 40 * facing_104), static_cast<float>(y_f0 + 158.0), static_cast<unsigned char>(facing_104), 1); return; }
            if (!frame_timer_142 && frame_index_140 == 5) { counter(200, 120); phase_counter(50); float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(812, x, y, p, 3); dispatch_character_wave_handle(21); }
        }
        if (sequence_index_13e == 1 && !frame_timer_142 && frame_index_140 == 2) { counter(200, 120); phase_counter(50); float p[3] = {0.0f, 0.0f, 4.0f}; spawn_offset(812, x, y, p, 3); dispatch_character_wave_handle(21); }
    }
    __forceinline void air812(int &control, int x, double y) {
        if (sequence_index_13e == 2) landing();
        else { velocity_y_f8 -= acceleration_y_100; if (static_cast<unsigned char>(crossed())) { zero_motion(); y_f0 = yukari_surface(this); select_sequence(2); return; } }
        byte_18c = 8; if (!control) byte_7f4 = 0;
        if (advance()) set_action_and_finalize(0); if (entry(1) || entry(2)) { set_action_and_finalize(9); return; }
        if (!sequence_index_13e) {
            if (!frame_timer_142 && frame_index_140 == 4 && byte_7f4) { next_sequence_block(); effect(62, static_cast<float>(x_ec - 40 * facing_104), static_cast<float>(y_f0 + 158.0), static_cast<unsigned char>(facing_104), 1); return; }
            if (!frame_timer_142 && frame_index_140 == 5) { counter(200, 120); phase_counter(50); float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(812, x, y, p, 3); dispatch_character_wave_handle(21); }
            if (!frame_timer_142 && frame_index_140 == 8) acceleration_y_100 = 0.5f;
        }
        if (sequence_index_13e == 1) {
            if (!frame_timer_142 && frame_index_140 == 2) { counter(200, 120); phase_counter(50); float p[3] = {0.0f, 0.0f, 4.0f}; spawn_offset(812, x, y, p, 3); dispatch_character_wave_handle(21); }
            if (!frame_timer_142 && frame_index_140 == 5) acceleration_y_100 = 0.5f;
        }
    }
    __forceinline void air802(float speed, float first_x, float first_square, float second_x, float second_square) {
        if (sequence_index_13e == 5) landing(); byte_18c = 1;
        if (sequence_index_13e < 5) {
            if (sequence_index_13e == 4) { acceleration_y_100 = 0.6f; velocity_y_f8 = static_cast<float>(velocity_y_f8 - static_cast<double>(0.6f)); }
            double y = y_f0 + static_cast<double>(velocity_y_f8);
            if (yukari_surface(this) >= y && velocity_y_f8 < 0.0f) { zero_motion(); y_f0 = yukari_surface(this); select_sequence(5); return; }
        }
        if (sequence_index_13e == 3 && !time_counter_144) {
            counter(200, 120); field_190 = 1; phase_counter(50); float p[3] = {0.0f, speed, 0.0f}; spawn_offset(802, 43, 107.0, p, 3);
            p[0] = yukari_atan(135.0f, first_x); float first_speed = static_cast<float>(sqrt_float_value(first_square) / 15.0); p[1] = first_speed; p[2] = 2.0f; spawn_offset(802, 43, 107.0, p, 3);
            p[0] = yukari_atan(-135.0f, first_x); p[1] = first_speed; spawn_offset(802, 43, 107.0, p, 3);
            p[0] = yukari_atan(-115.0f, second_x); float second_speed = static_cast<float>(sqrt_float_value(second_square) / 15.0); p[1] = second_speed; spawn_offset(802, 43, 107.0, p, 3);
            p[0] = yukari_atan(115.0f, second_x); p[1] = second_speed; spawn_offset(802, 43, 107.0, p, 3);
        }
        if (advance()) set_action_and_finalize(0); if (entry(5)) { set_action_and_finalize(9); return; } if (sequence_index_13e == 1 && time_counter_144 > 0) next_sequence_block();
    }
    __forceinline void hold816(int &control, float angle) {
        landing(); byte_18c = 5; if (!control) byte_7f4 = 0;
        if (sequence_index_13e == 1) { field_12c = static_cast<float>(field_12c - 40.0); if ((word_7d0 >= 10 && !byte_7f4) || word_7d0 >= 120) { next_sequence_block(); field_12c = 0.0f; return; } ++word_7d0; }
        if (advance()) set_action_and_finalize(0);
        if (entry(1) && !word_7d0) { counter(200, 120); phase_counter(50); float p[3] = {angle, 15.0f, 0.0f}; if (byte_6a9 >= 4) p[2] = 2.0f; spawn_offset(816, 0, 135.0, p, 3); field_108 = 0.0f; field_10c = 135.0f; dispatch_character_wave_handle(12); }
        if (sequence_index_13e == 2 && !frame_timer_142 && frame_index_140 == 8) { dispatch_character_wave_handle(18); field_190 = 1; }
    }
    __forceinline void air816(int &control, float angle) {
        if (sequence_index_13e == 3) landing();
        else { velocity_y_f8 -= acceleration_y_100; if (static_cast<unsigned char>(crossed())) { select_sequence(3); zero_motion(); y_f0 = yukari_surface(this); field_12c = 0.0f; return; } }
        byte_18c = 5; if (!control) byte_7f4 = 0;
        if (sequence_index_13e == 1) { field_12c = static_cast<float>(field_12c - 40.0); if ((word_7d0 >= 10 && !byte_7f4) || word_7d0 >= 120) { next_sequence_block(); field_12c = 0.0f; return; } ++word_7d0; }
        if (advance()) set_action_and_finalize(0);
        if (entry(3)) { set_action_and_finalize(9); return; }
        if (entry(1) && !word_7d0) { counter(200, 120); phase_counter(50); float p[3] = {angle, 15.0f, 0.0f}; if (byte_6a9 >= 4) p[2] = 2.0f; spawn_offset(816, 0, 135.0, p, 3); field_108 = 0.0f; field_10c = 135.0f; dispatch_character_wave_handle(12); }
        if (sequence_index_13e == 2 && !frame_timer_142 && frame_index_140 == 7) { dispatch_character_wave_handle(18); field_190 = 1; acceleration_y_100 = 0.5f; velocity_y_f8 = 10.0f; velocity_x_f4 = -6.0f; }
    }
    __forceinline void scatter817(int &control, short t4, short t3, short t2, float mode, bool flash) {
        landing(); byte_18c = 9; if (!control) byte_7f4 = 0;
        if (advance()) set_action_and_finalize(0);
        if (sequence_index_13e) return;
        if (flash && !frame_timer_142 && frame_index_140 == 2) {
            event(72);
            effect(138, static_cast<float>(facing_104 * frame_data_158->offset_x_98 + x_ec), static_cast<float>(y_f0 - frame_data_158->offset_y_9c), static_cast<unsigned char>(facing_104), 1);
        }
        if (frame_index_140 == 2) {
            if (byte_6ad >= 4 && frame_timer_142 >= t4) { next_sequence_frame(); return; }
            if (byte_6ad >= 3 && frame_timer_142 >= t3) { next_sequence_frame(); return; }
            if (byte_6ad >= 2 && frame_timer_142 >= t2) { next_sequence_frame(); return; }
        }
        if (!frame_timer_142 && frame_index_140 == 5) {
            counter(200, 120); phase_counter(50);
            float p[3] = {0.0f, 0.0f, mode};
            spawn(817, static_cast<float>((facing_104 == -1) * 1280.0), static_cast<float>(y_f0 + 100.0), facing_104, 1, p, 3);
            for (float n = 0.0f; n < 10.0f; n = static_cast<float>(n + 1.0)) {
                p[0] = static_cast<float>(n * 36.0 - 20.0 + static_cast<float>(yukari_random(40)));
                p[1] = static_cast<float>(static_cast<float>(yukari_random(8)) + 40.0);
                p[2] = 4.0f;
                spawn(810, x_ec, y_f0, facing_104, static_cast<signed char>(1 - 2 * (yukari_sine(-p[0]) > 0.0f)), p, 3);
            }
            if (!flash) word_7d0 = 1;
            dispatch_character_wave_handle(24);
        }
    }
    __forceinline void projectile820(bool air, float mode, int wave, bool level = false) {
        if (!air || sequence_index_13e == 1) landing(); byte_18c = 2;
        if (air && !sequence_index_13e) { velocity_y_f8 -= acceleration_y_100; if (static_cast<unsigned char>(crossed())) { y_f0 = yukari_surface(this); next_sequence_block(); zero_motion(); return; } }
        if (advance()) set_action_and_finalize(0); if (air && entry(1)) { set_action_and_finalize(9); return; }
        if (!air || !sequence_index_13e) { if (!frame_timer_142 && frame_index_140 == 7) { field_190 = 1; counter(200, 120); phase_counter(25); float p[3] = {0.0f, 0.0f, mode}; if (level && byte_6a6 >= 2) p[2] = 9.0f; spawn_offset(820, 65, 100.0, p, 3); dispatch_character_wave_handle(wave); } if (air && !frame_timer_142 && frame_index_140 == 14) acceleration_y_100 = 0.5f; }
    }
    __forceinline void projectile822(bool air, float mode) {
        if (!air || sequence_index_13e == 1) landing(); byte_18c = 10;
        if (air && !sequence_index_13e) { velocity_y_f8 -= acceleration_y_100; if (static_cast<unsigned char>(crossed())) { y_f0 = yukari_surface(this); next_sequence_block(); zero_motion(); return; } }
        if (advance()) set_action_and_finalize(0); if (air && entry(1)) { set_action_and_finalize(9); return; }
        if (!air || !sequence_index_13e) { if (!frame_timer_142 && frame_index_140 == 7) { field_190 = 1; counter(200, 120); phase_counter(25); float p[4] = {0.0f, 0.0f, 0.0f, mode}; spawn_offset(822, 65, 100.0, p, 4); dispatch_character_wave_handle(13); } if (air && !frame_timer_142 && frame_index_140 == 14) acceleration_y_100 = 0.5f; }
    }
    __forceinline void mark827() {
        field_190 = 1; counter(200, 60); phase_counter(25);
        field_8b8[word_8b4] = x_ec; field_8c4[word_8b4] = y_f0; ++word_8b4; if (word_8b4 > 3) word_8b4 = 3;
        float p[4] = {0.0f, 0.0f, 0.0f, static_cast<float>(word_8b4)};
        spawn(827, x_ec, static_cast<float>(y_f0 + 228.0), facing_104, -1, p, 4); dispatch_character_wave_handle(13);
    }
    __forceinline void warp827() {
        byte_18c = 11;
        if (advance()) {
            if (static_cast<unsigned char>(is_grounded_input())) { set_action_and_finalize(0); return; }
            flip(); set_action_and_finalize(9); acceleration_y_100 = 0.5f; return;
        }
        if (!sequence_index_13e && !frame_timer_142 && frame_index_140 == 2) {
            counter(200, 120); phase_counter(50); dispatch_character_wave_handle(15);
            float p[3] = {0.0f, 0.0f, 3.0f}; spawn(827, x_ec, y_f0, facing_104, -1, p, 3);
        }
        if (entry(1)) {
            --word_8b4; if (word_8b4 < 0) word_8b4 = 0;
            x_ec = field_8b8[word_8b4]; y_f0 = field_8c4[word_8b4]; dispatch_character_wave_handle(16);
        }
    }
    __forceinline void turn214() {
                reset_action_scratch();
                if(sequence_index_13e==1 || sequence_index_13e==2) {
                    if(facing_104==1){
                        if(x_ec>fighter_170->x_ec){facing_104=-1;velocity_x_f4=-velocity_x_f4;select_sequence(6);}
                        else select_sequence(5);
                    }else{
                        if(x_ec<fighter_170->x_ec){facing_104=static_cast<signed char>(-facing_104);velocity_x_f4=-velocity_x_f4;select_sequence(6);}
                        else select_sequence(5);
                    }
                }
                if(sequence_index_13e==3 || sequence_index_13e==4) {
                    if(facing_104==1){
                        if(x_ec>fighter_170->x_ec){facing_104=-1;velocity_x_f4=-velocity_x_f4;select_sequence(5);return;}
                        select_sequence(6);return;
                    }
                    if(x_ec<fighter_170->x_ec){facing_104=static_cast<signed char>(-facing_104);velocity_x_f4=-velocity_x_f4;select_sequence(5);return;}
                    select_sequence(6);return;
                }
                return;
    }
    __forceinline void shot821(int x) {
        field_190 = 1; counter(200, 120); phase_counter(50); ++word_8a8; float p[3] = {0.0f, static_cast<float>(word_8a8), 0.0f}; spawn_offset(821, x, 100.0, p, 3); dispatch_character_wave_handle(19);
    }
    __forceinline void projectile821(int &control, bool air, int x1, int x2) {
        if (!air) {
            landing(); byte_18c = 6; if (!control) byte_7f4 = 0;
            if (advance()) set_action_and_finalize(0);
            if (entry(1)) set_action_and_finalize(0);
        } else {
            if (!control) byte_7f4 = 0;
            if (sequence_index_13e == 2) landing(); byte_18c = 6;
            if (sequence_index_13e < 2) { velocity_y_f8 -= acceleration_y_100; if (static_cast<unsigned char>(crossed())) { y_f0 = yukari_surface(this); select_sequence(2); zero_motion(); return; } }
            if (advance()) set_action_and_finalize(0);
            if (entry(1)) set_action_and_finalize(9);
            if (entry(2)) set_action_and_finalize(9);
        }
        if (!sequence_index_13e) {
            if (!frame_timer_142 && frame_index_140 == 6 && byte_7f4) { next_sequence_block(); effect(62, static_cast<float>(facing_104 * frame_data_158->offset_x_98 + x_ec), static_cast<float>(y_f0 - frame_data_158->offset_y_9c), static_cast<unsigned char>(facing_104), 1); }
            if (!frame_timer_142 && frame_index_140 == 7) shot821(x1);
            if (air && !frame_timer_142 && frame_index_140 == 14) acceleration_y_100 = 0.5f;
        }
        if (sequence_index_13e == 1) {
            if (!frame_timer_142 && frame_index_140 == 2) shot821(x2);
            if (air && !frame_timer_142 && frame_index_140 == 9) acceleration_y_100 = 0.5f;
        }
    }
    __forceinline void vanish825() {
        field_108 = 0.0f; field_10c = 100.0f; field_11c = static_cast<float>(field_11c * static_cast<double>(0.8f));
    }
    __forceinline void opening825() {
        dispatch_character_wave_handle(15); float p[3] = {0.0f, 0.0f, 0.0f}; spawn(825, x_ec, static_cast<float>(y_f0 + 100.0), facing_104, -1, p, 3);
    }
    __forceinline void ground825() {
        if (sequence_index_13e > 0) landing(); byte_18c = 3;
        if (!sequence_index_13e) { if (frame_index_140 >= 5) vanish825(); } else decelerate(static_cast<double>(0.3f), false);
        if (sequence_index_13e == 1 && time_counter_144 >= 36) next_sequence_block(); if (advance()) set_action_and_finalize(0);
        if (!sequence_index_13e) {
            if (!frame_timer_142 && frame_index_140 == 2) opening825();
            {
                if (!frame_timer_142 && frame_index_140 == 5) { counter(200, 120); phase_counter(50); }
                if (!frame_timer_142 && frame_index_140 == 7) {
                    if (facing_104 * field_754 > 0) x_ec = static_cast<float>(450 * facing_104 + static_cast<double>(x_ec));
                    if (facing_104 * field_754 < 0) x_ec = static_cast<float>(x_ec - 300 * facing_104);
                    if (!field_754) x_ec = static_cast<float>(250 * facing_104 + static_cast<double>(x_ec));
                    if (x_ec > 980.0f && facing_104 == 1) x_ec = 980.0f;
                    if (x_ec < 200.0f && facing_104 == -1) x_ec = 200.0f;
                    y_f0 = yukari_surface(this);
                }
            }
        }
        if (sequence_index_13e == 1 && !frame_timer_142 && frame_index_140 == 3 && word_7d0 == 1) { byte_194 = 1; ++word_7d0; }
        if (entry(1)) { if (!word_7d0) { dispatch_character_wave_handle(16); float p[3] = {0.0f, 0.0f, 1.0f}; spawn(825, static_cast<float>(70 * facing_104 + static_cast<double>(x_ec)), static_cast<float>(y_f0 + 100.0), facing_104, -1, p, 3); time_counter_144 = 0; field_11c = 1.0f; velocity_x_f4 = 20.0f; word_51c = 6; word_520 = 6; } ++word_7d0; }
    }
    __forceinline void diving825() {
        if (sequence_index_13e == 2) landing(); byte_18c = 3; if (!sequence_index_13e && frame_index_140 >= 5) vanish825();
        if (sequence_index_13e == 1) { field_108 = 0.0f; field_10c = 100.0f; field_12c = static_cast<float>(field_12c - 35.0); if (static_cast<unsigned char>(crossed())) { field_12c = 0.0f; y_f0 = yukari_surface(this); velocity_y_f8 = 0.0f; next_sequence_block(); } }
        if (sequence_index_13e == 2 && velocity_x_f4 != 0.0f) { velocity_x_f4 = static_cast<float>(velocity_x_f4 * static_cast<double>(0.8f)); if (absolute_scalar_float(velocity_x_f4) < 0.01f) velocity_x_f4 = 0.0f; }
        if (advance()) set_action_and_finalize(0);
        if (!sequence_index_13e) {
            if (!frame_timer_142 && frame_index_140 == 2) opening825();
            {
                if (!frame_timer_142 && frame_index_140 == 5) { counter(200, 120); phase_counter(50); }
                if (!frame_timer_142 && frame_index_140 == 7) { int input = field_754 * facing_104; if (input > 0) field_7e0 = 1.0f; else if (input < 0) field_7e0 = -1.0f; y_f0 = static_cast<float>(yukari_surface(this) + 600.0); }
            }
        }
        if (sequence_index_13e == 1 && time_counter_144 == 6) { byte_194 = 1; ++word_7d0; }
        if (entry(1)) { if (!word_7d0) { dispatch_character_wave_handle(16); float p[3] = {0.0f, 0.0f, 2.0f}; spawn(825, x_ec, y_f0, facing_104, -1, p, 3); time_counter_144 = 0; field_11c = 1.0f; velocity_x_f4 = 0.0f; velocity_y_f8 = -25.0f; velocity_x_f4 = static_cast<float>(field_7e0 * 25.0); word_51c = 6; word_520 = 6; } ++word_7d0; }
        if (sequence_index_13e == 2) {
            if (byte_6a7 >= 1 && frame_timer_142 >= 11) { next_sequence_frame(); return; }
            if (byte_6a7 >= 2 && frame_timer_142 >= 9) { next_sequence_frame(); return; }
            if (byte_6a7 >= 4 && frame_timer_142 >= 7) { next_sequence_frame(); return; }
        }
    }
    // Bind the live facing byte for both world-space velocity tests.
    __forceinline void clamp826() {
        const signed char &facing = facing_104;
        if (facing * velocity_x_f4 > 0.0f && x_ec > 1240.0f) x_ec = 1240.0f;
        if (facing * velocity_x_f4 < 0.0f && x_ec < 40.0f) x_ec = 40.0f;
    }
    __forceinline void opening826(float mode) {
        field_108 = 0.0f; field_10c = 135.0f; float p[3] = {0.0f, 0.0f, mode}; spawn(826, x_ec, y_f0, facing_104, -1, p, 3);
        p[1] = 0.5f; p[2] = 4.0f; spawn(826, x_ec, y_f0, facing_104, -1, p, 3);
        p[2] = 4.0f; p[1] = 0.25f; spawn(826, x_ec, y_f0, facing_104, -1, p, 3); dispatch_character_wave_handle(1); counter(200, 120); phase_counter(50);
    }
    __forceinline void packet826(float mode) {
        float p[3] = {0.0f, 0.0f, mode}; spawn(826, x_ec, y_f0, facing_104, 1, p, 3);
    }
    __forceinline void launch826(float mode) {
        velocity_x_f4 = 6.0f; float p[3] = {0.0f, 0.5f, 4.0f}; spawn(826, x_ec, y_f0, facing_104, -1, p, 3);
        p[2] = 4.0f; p[1] = 0.25f; spawn(826, x_ec, y_f0, facing_104, -1, p, 3);
        p[2] = mode; spawn(826, x_ec, static_cast<float>(y_f0 - 250.0), facing_104, 1, p, 3); dispatch_character_wave_handle(1);
    }
    __forceinline void interval_clear() {
        if (field_190 && ++word_7d0 >= 6) { field_190 = 0; word_7d0 = 0; }
    }
    __forceinline void falling826() {
        velocity_y_f8 -= acceleration_y_100; if (time_counter_144 % 12 == 0) event(29); field_12c = static_cast<float>(field_12c - 40.0); interval_clear();
        if (static_cast<unsigned char>(crossed())) { reset_action_scratch(); y_f0 = yukari_surface(this); zero_motion(); next_sequence_block(); }
    }
    __forceinline void spell_flash(int xoff, double height, int outcome) {
        word_4a6 = 40; event(23);
        effect(115,
            xoff == 0 ? x_ec : xoff < 0 ? static_cast<float>(x_ec - (-xoff * facing_104)) : static_cast<float>(xoff * facing_104 + static_cast<double>(x_ec)),
            static_cast<float>(y_f0 + height), static_cast<unsigned char>(facing_104), 1);
        sequence_window(0, 0, 60); secondary_cycle(); advance_secondary_cycle();
    }
    __forceinline void simple_spell(int object, int flash_frame, int flash_x, double flash_y, int window, int shot_frame, int shot_x, double shot_y, int wave) {
        landing(); texture(2, 2); if (advance()) set_action_and_finalize(0);
        if (!sequence_index_13e) {
            if (!frame_timer_142 && frame_index_140 == flash_frame) spell_flash(flash_x, flash_y, window);
            if (!frame_timer_142 && frame_index_140 == shot_frame) { float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(object, shot_x, shot_y, p, 3); dispatch_character_wave_handle(wave); }
        }
    }
    __forceinline void shower856() {
        short tick = word_7d0; if (tick <= 0) return;
        if (tick % 2 == 0 && tick <= 60) {
            dispatch_character_wave_handle(21); float p[3] = {0.0f, field_7dc, 0.0f};
            double base_y = y_f0 + 350.0;
            spawn(856,
                static_cast<float>((100.0 - static_cast<double>(static_cast<float>(yukari_random(300)))) * facing_104 + x_ec),
                static_cast<float>(base_y - static_cast<double>(static_cast<float>(yukari_random(400)))),
                facing_104, -1, p, 3);
            field_7dc = static_cast<float>(field_7dc + 1.0);
        }
        ++word_7d0;
    }
    __forceinline void difficulty900(int period, int extra_modulus) {
        if (word_7d2 % period) return; dispatch_character_wave_handle(2); float p[3]; p[1] = 0.0f; p[2] = 0.0f;
        for (float n = 0.0f; n < 12.0f; n = static_cast<float>(n + 1.0)) { p[0] = static_cast<float>(n * 30.0); if (word_7d4 % 2 == 0) spawn(900, x_ec, static_cast<float>(100.0 + y_f0), facing_104, 1, p, 3); else spawn(900, x_ec, static_cast<float>(100.0 + y_f0), static_cast<signed char>(-facing_104), 1, p, 3); }
        if (extra_modulus && word_7d4 % extra_modulus == 0) { p[2] = 1.0f; for (float n = 0.0f; n < 12.0f; n = static_cast<float>(n + 1.0)) { p[0] = static_cast<float>(n * 30.0); if (word_7d4 % 4 == 0) spawn(900, x_ec, static_cast<float>(y_f0 + 100.0), facing_104, 1, p, 3); else spawn(900, x_ec, static_cast<float>(y_f0 + 100.0), static_cast<signed char>(-facing_104), 1, p, 3); } }
        ++word_7d4;
    }
    __forceinline void opening910() {
        field_108 = 0.0f; field_10c = 135.0f; float p[3] = {0.0f, 0.0f, 1.0f}; spawn(910, x_ec, y_f0, facing_104, -1, p, 3);
        p[1] = 0.5f; p[2] = 4.0f; spawn(910, x_ec, y_f0, facing_104, -1, p, 3);
        p[2] = 4.0f; p[1] = 0.25f; spawn(910, x_ec, y_f0, facing_104, -1, p, 3); dispatch_character_wave_handle(1);
    }
    __forceinline void packet910(float mode) {
        float p[3] = {0.0f, 0.0f, mode}; spawn(910, x_ec, y_f0, facing_104, 1, p, 3);
    }
    __forceinline void launch910(float mode, float vx = 6.0f) {
        velocity_x_f4 = vx; float p[3] = {0.0f, 0.5f, 4.0f}; spawn(910, x_ec, y_f0, facing_104, -1, p, 3);
        p[2] = 4.0f; p[1] = 0.25f; spawn(910, x_ec, y_f0, facing_104, -1, p, 3);
        p[2] = mode; spawn(910, x_ec, static_cast<float>(y_f0 - 250.0), facing_104, 1, p, 3); dispatch_character_wave_handle(1);
    }
    __forceinline void burst910(float *p, int count, double angle, int range, int speed_range, double speed) {
        word_7d8 = 1;
        for (int i = 0; i < count; ++i) {
            p[0] = static_cast<float>(angle - static_cast<float>(yukari_random(range)));
            p[1] = static_cast<float>(static_cast<float>(yukari_random(speed_range)) * static_cast<double>(0.1f) + speed);
            p[2] = 12.0f;
            double base = x_ec + 100.0;
            spawn(910, static_cast<float>(base - static_cast<float>(yukari_random(200))), owner_168->y_f0, facing_104, 1, p, 3);
        }
    }
    __forceinline void finish_story_state() {
        byte_6f5 = 1; finalize(-1); texture(2, -1); copy_health();
        word_820 = 0; word_81e = 1; word_81a = 0; word_81c = 0; word_818 = 0; event(23);
    }
};

#define TH123_YUKARI_CHECK(field, off) typedef char yukari_check_##field[offsetof(YukariActionStateView, field) == (off) ? 1 : -1]
TH123_YUKARI_CHECK(x_ec, 0x0ec);
TH123_YUKARI_CHECK(y_f0, 0x0f0);
TH123_YUKARI_CHECK(velocity_x_f4, 0x0f4);
TH123_YUKARI_CHECK(velocity_y_f8, 0x0f8);
TH123_YUKARI_CHECK(acceleration_y_100, 0x100);
TH123_YUKARI_CHECK(facing_104, 0x104);
TH123_YUKARI_CHECK(field_108, 0x108);
TH123_YUKARI_CHECK(field_10c, 0x10c);
TH123_YUKARI_CHECK(byte_113, 0x113);
TH123_YUKARI_CHECK(field_11c, 0x11c);
TH123_YUKARI_CHECK(field_12c, 0x12c);
TH123_YUKARI_CHECK(action_id_13c, 0x13c);
TH123_YUKARI_CHECK(sequence_index_13e, 0x13e);
TH123_YUKARI_CHECK(frame_index_140, 0x140);
TH123_YUKARI_CHECK(frame_timer_142, 0x142);
TH123_YUKARI_CHECK(time_counter_144, 0x144);
TH123_YUKARI_CHECK(owner_168, 0x168);
TH123_YUKARI_CHECK(fighter_170, 0x170);
TH123_YUKARI_CHECK(byte_18c, 0x18c);
TH123_YUKARI_CHECK(field_190, 0x190);
TH123_YUKARI_CHECK(byte_194, 0x194);
TH123_YUKARI_CHECK(word_196, 0x196);
TH123_YUKARI_CHECK(byte_49a, 0x49a);
TH123_YUKARI_CHECK(byte_49b, 0x49b);
TH123_YUKARI_CHECK(word_49e, 0x49e);
TH123_YUKARI_CHECK(word_4a6, 0x4a6);
TH123_YUKARI_CHECK(word_4a8, 0x4a8);
TH123_YUKARI_CHECK(byte_4ac, 0x4ac);
TH123_YUKARI_CHECK(word_51c, 0x51c);
TH123_YUKARI_CHECK(word_520, 0x520);
TH123_YUKARI_CHECK(word_522, 0x522);
TH123_YUKARI_CHECK(weather_52c, 0x52c);
TH123_YUKARI_CHECK(byte_5e6, 0x5e6);
TH123_YUKARI_CHECK(cards_5e8, 0x5e8);
TH123_YUKARI_CHECK(byte_6a5, 0x6a5);
TH123_YUKARI_CHECK(byte_6a9, 0x6a9);
TH123_YUKARI_CHECK(byte_6f5, 0x6f5);
TH123_YUKARI_CHECK(field_74c, 0x74c);
TH123_YUKARI_CHECK(field_754, 0x754);
TH123_YUKARI_CHECK(field_758, 0x758);
TH123_YUKARI_CHECK(field_75c, 0x75c);
TH123_YUKARI_CHECK(field_760, 0x760);
TH123_YUKARI_CHECK(field_764, 0x764);
TH123_YUKARI_CHECK(field_768, 0x768);
TH123_YUKARI_CHECK(byte_7cc, 0x7cc);
TH123_YUKARI_CHECK(word_7d0, 0x7d0);
TH123_YUKARI_CHECK(word_7d2, 0x7d2);
TH123_YUKARI_CHECK(word_7d4, 0x7d4);
TH123_YUKARI_CHECK(word_7d6, 0x7d6);
TH123_YUKARI_CHECK(word_7d8, 0x7d8);
TH123_YUKARI_CHECK(field_7dc, 0x7dc);
TH123_YUKARI_CHECK(field_7e0, 0x7e0);
TH123_YUKARI_CHECK(field_7e4, 0x7e4);
TH123_YUKARI_CHECK(byte_7f4, 0x7f4);
TH123_YUKARI_CHECK(byte_7f5, 0x7f5);
TH123_YUKARI_CHECK(word_818, 0x818);
TH123_YUKARI_CHECK(word_81a, 0x81a);
TH123_YUKARI_CHECK(word_81c, 0x81c);
TH123_YUKARI_CHECK(word_81e, 0x81e);
TH123_YUKARI_CHECK(word_820, 0x820);
TH123_YUKARI_CHECK(word_88c, 0x88c);
TH123_YUKARI_CHECK(word_88e, 0x88e);
TH123_YUKARI_CHECK(word_890, 0x890);
TH123_YUKARI_CHECK(word_8a8, 0x8a8);
TH123_YUKARI_CHECK(word_8aa, 0x8aa);
TH123_YUKARI_CHECK(word_8ac, 0x8ac);
TH123_YUKARI_CHECK(word_8b0, 0x8b0);
TH123_YUKARI_CHECK(word_8b2, 0x8b2);
TH123_YUKARI_CHECK(word_8b4, 0x8b4);
TH123_YUKARI_CHECK(field_8b8, 0x8b8);
TH123_YUKARI_CHECK(field_8c4, 0x8c4);
#undef TH123_YUKARI_CHECK
}
