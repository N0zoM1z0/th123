// JP1.10a 0x0059DFB0: RemiliaObject_update_action_state (slot +0x28).
#include "characters/RemiliaObjectActionState.hpp"
#include <math.h>

namespace th123 {

#define D(v) static_cast<double>(v)
#define MOVE() motion_004.set_components(params_35c[0], params_35c[1])
#define SPAWN(a, l, c) spawn_unparented(a, x_ec, y_f0, facing_104, l, reinterpret_cast<const unsigned *>(payload), c)
#define SPAWN_AT(a, x, y, l, c) spawn_unparented(a, x, y, facing_104, l, reinterpret_cast<const unsigned *>(payload), c)
#define OUTSIDE(xhi, xlo, yhi, ylo) (x_ec > xhi || x_ec < xlo || y_f0 > yhi || y_f0 < ylo)

#define ACTIVE_821(period) { \
    if (emit_repeated(0, 3, 5)) { retire(); return; } \
    advance_state_six_counter_conditional(0); \
    advance_phase(5); \
    int const state = field_190; \
    if (state == 4 || state == 8) byte_194 = 0; \
    if (state != 0 && ++word_36c >= 3 && byte_194 > 0) { field_190 = 0; word_36c = 0; } \
    if (byte_194 <= 0) { \
        params_35c[1] *= D(0.97f); \
        scale_y_120 *= D(0.92f); \
        if (color_a_113 < 10) { retire(); return; } \
        color_a_113 -= 10; \
        color_b_110 -= 10; \
        color_g_111 -= 10; \
    } else if (time_counter_144 % period == 0) { \
        float payload[3]; \
        payload[0] = rotation_12c; \
        payload[1] = 0; \
        payload[2] = 1; \
        SPAWN(821, 1, 3); \
    } \
    MOVE(); \
    rotation_12c = params_35c[0]; \
}

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

void RemiliaObjectUpdateView::update_action_state() {
    switch (action_id_13c) {
    case 800: {
        if (field_190 == 5 || OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) { retire(); return; }
        if (sequence_index_13e == 0) {
            if (emit_repeated(0, 0, 3)) { retire(); return; }
            if (frame_timer_142 >= 25 || field_190 != 0) {
                retire();
                float payload[3];
                payload[2] = 2;
                for (int n = 0; n < 3; ++n) {
                    double const base = params_35c[0] + 90.0;
                    payload[0] = static_cast<float>(base - random_float(180));
                    payload[1] = static_cast<float>(random_float(8) + 2.0);
                    SPAWN(800, 1, 3);
                }
                payload[2] = 3;
                for (int n = 0; n < 3; ++n) {
                    double const base = params_35c[0] + 90.0;
                    payload[0] = static_cast<float>(base - random_float(180));
                    payload[1] = static_cast<float>(random_float(8) + 2.0);
                    SPAWN(800, 1, 3);
                }
                return;
            }
        }
        if (sequence_index_13e == 1) {
            if (!related_39c) { retire(); return; }
            x_ec = related_39c->x_ec;
            y_f0 = related_39c->y_f0;
            facing_104 = related_39c->facing_104;
            rotation_12c = related_39c->rotation_12c;
            velocity_x_f4 = related_39c->velocity_x_f4;
            velocity_y_f8 = related_39c->velocity_y_f8;
        }
        if (sequence_index_13e == 2 || sequence_index_13e == 3) {
            velocity_y_f8 -= 0.25;
            if (color_a_113 < 10) { retire(); return; }
            color_a_113 -= 10;
        }
        x_ec += facing_104 * velocity_x_f4;
        y_f0 += velocity_y_f8;
        if (advance_frame()) retire();
        return;
    }

    case 801: {
        if (field_190 == 5) { retire(); return; }
        if (sequence_index_13e == 0) {
            if (emit_repeated(0, 2, 2)) { retire(); return; }
            advance_state_six_counter_conditional(4);
            advance_phase(1);
            int const state = field_190;
            if (state == 4 || state == 8 || state == 6) byte_194 = 0;
            if (state != 0) {
                params_35c[1] = 2;
                ++word_36c;
                if (word_36c >= 3) {
                    if (byte_194 <= 0) goto burst_801_0;
                    field_190 = 0;
                    word_36c = 0;
                }
            }
            if (byte_194 <= 0) {
            burst_801_0:
                float payload[3];
                payload[0] = 0;
                payload[1] = 0;
                payload[2] = 1;
                SPAWN(801, 1, 3);
                retire();
                return;
            }
            params_35c[1] += 0.5;
            if (params_35c[1] >= 6.0f) turn_heading(0, 0.1f, 100);
            if (params_35c[1] > 12.0f) params_35c[1] = 12;
            MOVE();
            rotation_12c = params_35c[0];
        }
        if (sequence_index_13e == 1) {
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.9f));
            if (time_counter_144 >= 10) {
                if (color_a_113 < 10) { retire(); return; }
                color_a_113 -= 10;
                color_g_111 -= 10;
                color_b_110 -= 10;
            }
        }
        if (sequence_index_13e == 2) {
            if (emit_repeated(0, 2, 2)) { retire(); return; }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 0) {
                replace_secondary(991, 20, 20, 1, 2);
            }
            advance_state_six_counter_conditional(4);
            advance_phase(1);
            int const state = field_190;
            if (state == 4 || state == 8 || state == 6) byte_194 = 0;
            if (state != 0) {
                params_35c[1] = 2;
                ++word_36c;
                if (word_36c >= 3) {
                    if (byte_194 <= 0) goto burst_801_2;
                    field_190 = 0;
                    word_36c = 0;
                }
            }
            if (byte_194 <= 0) {
            burst_801_2:
                float payload[3];
                payload[0] = 0;
                payload[1] = 0;
                payload[2] = 1;
                SPAWN(801, 1, 3);
                retire();
                return;
            }
            params_35c[1] += 0.5;
            if (params_35c[1] >= 6.0f) turn_heading(0, 0.5f, 100);
            if (params_35c[1] > 12.0f) params_35c[1] = 12;
            MOVE();
            rotation_12c = params_35c[0];
        }
        if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) { retire(); return; }
        x_ec += facing_104 * velocity_x_f4;
        y_f0 += velocity_y_f8;
        if (advance_frame()) retire();
        return;
    }

    case 810:
        if (field_190 == 5) { retire(); return; }
        if (sequence_index_13e == 0) {
            params_35c[1] *= D(0.9f);
            MOVE();
            if (time_counter_144 >= 15) {
                if (color_a_113 < 10) { retire(); return; }
                color_a_113 -= 10;
            }
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8 * D(0.15f);
        }
        if (advance_frame()) retire();
        return;

    case 811:
        if (owner_398->action_id_13c != 505 && owner_398->action_id_13c != 506) { retire(); return; }
        switch (sequence_index_13e) {
        case 0: if (owner_398->sequence_index_13e == 0) position_relative(0, 0); break;
        case 1: if (owner_398->sequence_index_13e == 1) position_relative(0, 0); break;
        case 2: if (owner_398->sequence_index_13e == 2 || owner_398->sequence_index_13e == 4) position_relative(0, 0); break;
        }
        if (advance_frame()) retire();
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) retire();
        return;

    case 815: {
        if (field_190 == 5) { retire(); return; }
        switch (sequence_index_13e) {
        case 0: {
            if (emit_repeated(0, 1, 2)) { retire(); return; }
            scale_x_11c = 1.0f - field_378;
            field_378 *= D(0.85f);
            scale_y_120 = scale_x_11c;
            rotation_12c = field_380 + field_37c;
            field_37c *= D(0.95f);
            field_380 = field_384 + field_380;
            if (static_cast<double>(time_counter_144) >= params_35c[3]) {
                owner_398->dispatch_character_wave_handle(1);
                float payload[3];
                payload[0] = 0;
                payload[1] = 15;
                payload[2] = 1;
                SPAWN(815, 1, 3);
                payload[2] = 2;
                SPAWN(815, 1, 3);
                payload[2] = 3;
                SPAWN(815, 1, 3);
                retire();
                return;
            }
            MOVE();
            params_35c[1] *= D(0.95f);
            velocity_x_f4 += field_388;
            field_388 *= D(0.95f);
            x_ec += facing_104 * velocity_x_f4 * 0.25;
            y_f0 += velocity_y_f8;
            break;
        }
        case 1:
            if (emit_repeated(0, 1, 2)) { retire(); return; }
            advance_state_six_counter_conditional(10);
            advance_phase(3);
            if (field_190 != 0) {
                if (field_190 == 4) byte_194 = 0;
                params_35c[1] = 2;
                ++word_36c;
                if (word_36c >= 3) {
                    if (byte_194 <= 0) { retire(); return; }
                    field_190 = 0;
                    word_36c = 0;
                }
            }
            if (byte_194 <= 0) { retire(); return; }
            params_35c[1] += 0.5;
            if (params_35c[1] >= 6.0f) turn_heading(0, 0.5f, 100);
            if (params_35c[1] > 12.0f) params_35c[1] = 12;
            MOVE();
            rotation_12c = params_35c[0];
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8;
            break;
        case 2:
            if (color_a_113 < 5) { retire(); return; }
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + field_378);
            field_378 *= D(0.9f);
            color_a_113 -= 5;
            color_g_111 -= 5;
            color_b_110 -= 5;
            break;
        case 3:
            if (color_a_113 < 5) { retire(); return; }
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + field_378);
            rotation_12c -= field_37c;
            field_37c *= D(0.9f);
            field_378 = D(0.9f) * field_378;
            color_a_113 -= 5;
            color_g_111 -= 5;
            color_b_110 -= 5;
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) { retire(); return; }
        if (advance_frame()) retire();
        return;
    }

    case 816: {
        if (field_190 == 5) { retire(); return; }
        switch (sequence_index_13e) {
        case 0:
            if (owner_398->action_id_13c >= 525 && owner_398->action_id_13c <= 529) {
                if (owner_398->sequence_index_13e >= 3) {
                    scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.9f));
                    if (color_a_113 >= 30) color_a_113 -= 30;
                    else { retire(); return; }
                } else {
                    position_relative(20, 100);
                }
            } else {
                scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.9f));
                if (color_a_113 >= 30) color_a_113 -= 30;
                else { retire(); return; }
            }
            break;
        case 1:
        case 2: {
            if (emit_repeated(0, 0, 2)) { retire(); return; }
            if (time_counter_144 == 1 && owner_398->action_id_13c >= 525 && owner_398->action_id_13c <= 529 &&
                (owner_398->sequence_index_13e == 1 || owner_398->sequence_index_13e == 2)) {
                field_380 = params_35c[0];
                float const wanted = -atan2_degrees(
                    static_cast<float>(target_170->y_f0 + 100.0 - y_f0),
                    static_cast<float>((target_170->x_ec - x_ec) * facing_104));
                float const delta = static_cast<float>(wanted - params_35c[0]);
                float diff = static_cast<float>(static_cast<int>(delta) % 360);
                if (diff > 180.0f) diff -= 360.0;
                if (diff < -180.0f) diff = 360.0 + diff;
                float max_turn = 20.0f;
                if (owner_398->skill_6a9 >= 3) max_turn = 25.0f;
                if (owner_398->skill_6a9 >= 4) max_turn = 30.0f;
                float const magnitude = static_cast<float>(fabs(diff));
                if (magnitude <= max_turn) field_380 = wanted;
                else if (diff < 0.0f) field_380 -= max_turn;
                else if (diff > 0.0f) field_380 += max_turn;
                float payload[4];
                payload[0] = field_380;
                payload[1] = 0;
                payload[3] = params_35c[3] + 1.0;
                if (sequence_index_13e == 1) {
                    payload[2] = 2;
                    SPAWN_AT(816,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                } else {
                    payload[2] = 1;
                    SPAWN_AT(816,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                }
                payload[2] = 3;
                SPAWN_AT(816,
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                    static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                next_sequence_frame();
            }
            if (time_counter_144 >= 90) {
                float payload[4];
                payload[0] = 0;
                payload[1] = 0;
                payload[2] = 4;
                payload[3] = 0;
                SPAWN_AT(816,
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                    static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                owner_398->dispatch_character_wave_handle(17);
                retire();
                return;
            }
            break;
        }
        case 3:
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.9f));
            if (time_counter_144 >= 4) {
                if (color_a_113 >= 30) color_a_113 -= 30;
                else { retire(); return; }
            }
            break;
        case 4:
        case 7:
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.9f));
            if (time_counter_144 >= 4) {
                byte_194 = 0;
                if (color_a_113 >= 30) color_a_113 -= 30;
                else { retire(); return; }
            }
            break;
        case 5:
        case 6: {
            if (emit_repeated(0, 0, 2)) { retire(); return; }
            if (word_36c == 0) {
                if (field_190 != 0 && field_190 == 1) {
                    owner_398->word_7d0 = 1;
                    word_36c = 2;
                    return;
                }
                if (owner_398->action_id_13c != 526 && owner_398->action_id_13c != 528) {
                    float payload[4];
                    payload[0] = 0;
                    payload[1] = 0;
                    payload[2] = 7;
                    payload[3] = 0;
                    SPAWN_AT(816,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                    owner_398->dispatch_character_wave_handle(17);
                    retire();
                    return;
                }
                if (owner_398->sequence_index_13e == 3) {
                    word_36c = 3;
                    return;
                }
                if (owner_398->sequence_index_13e == 5) {
                    word_36c = 2;
                    return;
                }
                if (frame_index_140 == 0 && time_counter_144 == 1 &&
                    owner_398->action_id_13c >= 525 && owner_398->action_id_13c <= 529 &&
                    (owner_398->sequence_index_13e == 1 || owner_398->sequence_index_13e == 2)) {
                    field_380 = params_35c[0];
                    float const max_turn = static_cast<float>(owner_398->skill_6a9 * 1.5 + 1.0);
                    float const wanted = -atan2_degrees(
                        static_cast<float>(target_170->y_f0 + 100.0 - y_f0),
                        static_cast<float>((target_170->x_ec - x_ec) * facing_104));
                    float const delta = static_cast<float>(wanted - params_35c[0]);
                    float diff = static_cast<float>(static_cast<int>(delta) % 360);
                    if (diff > 180.0f) diff -= 360.0;
                    if (diff < -180.0f) diff = 360.0 + diff;
                    float const magnitude = static_cast<float>(fabs(diff));
                    if (magnitude <= max_turn) field_380 = wanted;
                    else if (diff < 0.0f) field_380 -= max_turn;
                    else if (diff > 0.0f) field_380 += max_turn;
                    if (params_35c[3] >= 20.0f || byte_194 == 0) {
                        if ((owner_398->action_id_13c == 526 || owner_398->action_id_13c == 528) &&
                            owner_398->sequence_index_13e == 2) {
                            owner_398->next_sequence_block();
                            word_36c = 3;
                            return;
                        }
                    }
                    float payload[5];
                    payload[0] = field_380;
                    payload[1] = 0;
                    payload[3] = static_cast<float>(params_35c[3] + 1.0);
                    payload[4] = static_cast<float>(byte_194);
                    if (sequence_index_13e == 5) {
                        payload[2] = 6;
                        SPAWN_AT(816,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 5);
                    } else {
                        payload[2] = 5;
                        SPAWN_AT(816,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 5);
                    }
                    payload[2] = 3;
                    SPAWN_AT(816,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 5);
                    next_sequence_frame();
                    return;
                }
            }
            if (word_36c == 1) {
                if (field_378 >= params_35c[3]) {
                    float payload[4];
                    payload[0] = 0;
                    payload[1] = 0;
                    payload[2] = 7;
                    payload[3] = 0;
                    SPAWN_AT(816,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                    owner_398->dispatch_character_wave_handle(17);
                    retire();
                    return;
                }
                field_378 += 1.0f;
            }
            if (word_36c == 2) {
                if (owner_398->action_id_13c != 526 && owner_398->action_id_13c != 528) {
                    float payload[4];
                    payload[0] = 0;
                    payload[1] = 0;
                    payload[2] = 7;
                    payload[3] = 0;
                    SPAWN_AT(816,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                    retire();
                    return;
                }
                if (owner_398->sequence_index_13e == 5) {
                    if (field_378 >= params_35c[3]) {
                        owner_398->x_ec = x_ec;
                        owner_398->y_f0 = static_cast<float>(y_f0 - 100.0);
                        if (frame_index_140 == 0) {
                            owner_398->velocity_x_f4 = static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 15.0);
                            owner_398->velocity_y_f8 = static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 15.0);
                            owner_398->gravity_100 = 0.5f;
                            owner_398->next_sequence_block();
                        }
                        float payload[4];
                        payload[0] = 0;
                        payload[1] = 0;
                        payload[2] = 7;
                        payload[3] = 0;
                        SPAWN_AT(816,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                        retire();
                        return;
                    }
                    field_378 += 1.0f;
                }
            }
            if (word_36c == 3) {
                if (owner_398->action_id_13c != 526 && owner_398->action_id_13c != 528) {
                    float payload[4];
                    payload[0] = 0;
                    payload[1] = 0;
                    payload[2] = 7;
                    payload[3] = 0;
                    SPAWN_AT(816,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                    owner_398->dispatch_character_wave_handle(17);
                    retire();
                    return;
                }
                if (field_378 >= params_35c[3]) {
                    float payload[4];
                    payload[0] = 0;
                    payload[1] = 0;
                    payload[2] = 7;
                    payload[3] = 0;
                    SPAWN_AT(816,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                    owner_398->dispatch_character_wave_handle(17);
                    retire();
                    return;
                }
                field_378 += 1.0f;
            }
            break;
        }
        }
        if (advance_frame()) retire();
        return;
    }

    case 817:
        if (field_190 == 5 || OUTSIDE(1480.0f, -200.0, 1160.0f, -400.0)) { retire(); return; }
        if (sequence_index_13e == 0) {
            if (emit_repeated(0, 1, 4)) { retire(); return; }
            if (field_190 == 6) { ++byte_194; field_190 = 0; }
            if (byte_194 <= 0) {
                if (color_a_113 < 15) { retire(); return; }
                color_a_113 -= 15;
                color_g_111 -= 15;
                color_b_110 -= 15;
            } else if (time_counter_144 % 2 == 0) {
                float payload[3];
                payload[0] = rotation_12c;
                payload[1] = 0;
                payload[2] = 2;
                SPAWN(817, 1, 3);
            }
            MOVE();
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8;
        }
        if (sequence_index_13e == 2) {
            scale_x_11c += D(0.05f);
            scale_y_120 *= D(0.95f);
            if (color_a_113 < 15) { retire(); return; }
            color_a_113 -= 15;
            color_g_111 -= 15;
            color_b_110 -= 15;
        }
        if (advance_frame()) retire();
        return;

    case 820:
        switch (sequence_index_13e) {
        case 0:
            if (owner_398->action_id_13c != 540) { retire(); return; }
            if (owner_398->sequence_index_13e <= 3) position_relative(0, 0);
            else { if (color_a_113 <= 20) { retire(); return; } goto fade_820; }
            break;
        case 1:
            if (owner_398->action_id_13c != 541) { retire(); return; }
            if (owner_398->sequence_index_13e <= 3) position_relative(0, 0);
            else { if (color_a_113 <= 20) { retire(); return; } goto fade_820; }
            break;
        fade_820:
            color_a_113 -= 20;
            color_g_111 -= 20;
            color_b_110 -= 20;
            break;
        }
        if (owner_398->word_196 != 0) return;
        if (advance_frame()) retire();
        return;

    case 821:
        if (field_190 == 5) { retire(); return; }
        if (sequence_index_13e == 0) ACTIVE_821(10);
        if (sequence_index_13e == 1) {
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + D(0.15f));
            if (time_counter_144 >= 10) {
                if (color_a_113 < 10) { retire(); return; }
                color_a_113 -= 10;
                color_g_111 -= 10;
                color_b_110 -= 10;
            }
        }
        if (sequence_index_13e == 2) {
            scale_y_120 = scale_x_11c = static_cast<float>(params_35c[1] + scale_x_11c);
            params_35c[1] *= D(0.8f);
            if (color_a_113 < 10) { retire(); return; }
            color_a_113 -= 10;
            color_g_111 -= 10;
            color_b_110 -= 10;
        }
        if (sequence_index_13e == 3) ACTIVE_821(7);
        if (sequence_index_13e == 4) ACTIVE_821(5);
        if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) { retire(); return; }
        x_ec += facing_104 * velocity_x_f4;
        y_f0 += velocity_y_f8;
        if (advance_frame()) retire();
        return;

    case 825:
        if (sequence_index_13e == 0) {
            if ((owner_398->action_id_13c != 560 && owner_398->action_id_13c != 561) || owner_398->sequence_index_13e != 4) {
                retire();
                return;
            }
            position_relative(0, 0);
        }
        if (advance_frame()) retire();
        return;

    case 826: {
        if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0) || field_190 == 5) { retire(); return; }
        switch (sequence_index_13e) {
        case 0:
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + D(0.2f));
            if (color_a_113 < 15) { retire(); return; }
            color_a_113 -= 15;
            color_g_111 -= 15;
            color_b_110 -= 15;
            break;
        case 1:
            MOVE();
            params_35c[1] -= 0.5;
            if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8 * 0.25;
            rotation_12c = field_37c + rotation_12c;
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + D(0.02f));
            if (time_counter_144 >= 0) {
                if (color_a_113 <= 5) { retire(); return; }
                color_a_113 -= 5;
            }
            break;
        case 2:
            if ((owner_398->action_id_13c != 565 && owner_398->action_id_13c != 566) || owner_398->sequence_index_13e != 3) {
                retire();
                return;
            }
            x_ec = facing_104 * owner_398->velocity_x_f4 + owner_398->x_ec;
            y_f0 = owner_398->velocity_y_f8 + owner_398->y_f0;
            break;
        case 3:
            rotation_12c += 5.0;
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + D(0.05f));
            if (color_a_113 <= 10) { retire(); return; }
            color_a_113 -= 10;
            break;
        case 4: {
            if (field_190 == 6) { ++byte_194; field_190 = 0; }
            double const y = y_f0;
            if (y - stage_surface_height_at_x() > 10.0) retire();
            else {
                double const next_y = y_f0;
                if (next_y - stage_surface_height_at_x() < -10.0 || byte_194 <= 0) retire();
            }
            MOVE();
            params_35c[1] -= 3.0;
            if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
            x_ec += velocity_x_f4 * facing_104;
            y_f0 = static_cast<float>(velocity_y_f8 + y_f0);
            float payload[3];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            SPAWN_AT(826, static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(40))) + x_ec - 20.0), y_f0, 1, 3);
            break;
        }
        case 6: {
            if (field_190 == 6) { ++byte_194; field_190 = 0; }
            double const y = y_f0;
            if (y - stage_surface_height_at_x() > 10.0) retire();
            else {
                double const next_y = y_f0;
                if (next_y - stage_surface_height_at_x() < -10.0 || byte_194 <= 0) retire();
            }
            MOVE();
            params_35c[1] -= 3.0;
            if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
            x_ec += velocity_x_f4 * facing_104;
            y_f0 = static_cast<float>(velocity_y_f8 + y_f0);
            float payload[3];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            SPAWN_AT(826, static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(40))) + x_ec - 20.0), y_f0, 1, 3);
            break;
        }
        case 5:
        case 7:
            scale_x_11c += D(0.05f);
            scale_y_120 *= D(0.98f);
            if (time_counter_144 >= 0) {
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_b_110 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        if (advance_frame()) retire();
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 5) { retire(); return; }
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 7) { retire(); return; }
        return;
    }

    case 827: {
        if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0) || field_190 == 5) { retire(); return; }
        switch (sequence_index_13e) {
        case 0:
        case 5:
            if (emit_repeated(0, 4, 5)) { retire(); return; }
            advance_state_six_counter_conditional(0);
            if (field_190 != 0) {
                if (++word_36e >= 6) {
                    word_36e = 0;
                    field_190 = 0;
                }
                params_35c[1] = 2.0f;
            }
            params_35c[1] += 0.75;
            if (params_35c[1] >= 20.0f) params_35c[1] = 20.0f;
            MOVE();
            if (byte_194 <= 0) { next_sequence_block(); return; }
            rotation_12c += 15.0;
            break;
        case 1:
            params_35c[1] *= D(0.9f);
            MOVE();
            rotation_12c += 15.0;
            break;
        case 3:
            if (owner_398->action_id_13c < 570 || owner_398->action_id_13c > 574 ||
                owner_398->sequence_index_13e != 1 || owner_398->frame_index_140 > 10) {
                retire();
                return;
            }
            x_ec = owner_398->x_ec + facing_104 * owner_398->frame_data_158->offset_x_98;
            y_f0 = owner_398->y_f0 - owner_398->frame_data_158->offset_y_9c;
            break;
        case 4:
            scale_y_120 = scale_x_11c = static_cast<float>(params_35c[1] + scale_x_11c);
            params_35c[1] -= D(0.1f);
            if (params_35c[1] < D(0.025f)) params_35c[1] = 0.025f;
            if (color_a_113 < 8) { retire(); return; }
            color_a_113 -= 8;
            color_b_110 -= 8;
            color_g_111 -= 8;
            break;
        }
        x_ec += facing_104 * velocity_x_f4;
        y_f0 += velocity_y_f8;
        if (advance_frame()) retire();
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) { retire(); return; }
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) { retire(); return; }
        return;
    }

    case 848:
        switch (sequence_index_13e) {
        case 0:
            position_relative(0, 0);
            if (owner_398->action_id_13c != 302 && owner_398->action_id_13c != 322) { retire(); return; }
            if (owner_398->frame_index_140 == 0) { retire(); return; }
            break;
        case 1:
        case 2:
            position_relative(0, 0);
            if (owner_398->action_id_13c != 321) { retire(); return; }
            if (owner_398->frame_index_140 == 0) { retire(); return; }
            break;
        case 3:
            position_relative(0, 0);
            if (owner_398->action_id_13c != 303) { retire(); return; }
            if (owner_398->frame_index_140 == 0) { retire(); return; }
            break;
        case 4:
            position_relative(0, 0);
            if (owner_398->action_id_13c != 308 || owner_398->frame_index_140 == 0) { retire(); return; }
            break;
        }
        if (owner_398->word_196 != 0) return;
        if (advance_frame()) { retire(); return; }
        if (sequence_index_13e > 9 || frame_index_140 != 0 || frame_timer_142 != 0) return;
        retire();
        return;

    case 850:
        advance_state_six_counter_conditional(0);
        if (field_190 != 0 && ++word_36c >= 6) { field_190 = 0; byte_194 = 1; word_36c = 0; }
        if (sequence_index_13e <= 1) {
            if (owner_398->action_id_13c != 600 || owner_398->sequence_index_13e >= 4) {
                select_sequence(2);
                byte_194 = 0;
                return;
            }
            x_ec = owner_398->x_ec;
        }
        y_f0 = stage_surface_height_at_x();
        if (advance_frame()) retire();
        return;

    case 851:
        switch (sequence_index_13e) {
        case 0:
        case 1:
            if (owner_398->action_id_13c != 601) { retire(); return; }
            position_relative(0, 0);
            break;
        case 2: {
            advance_state_six_counter_conditional(0);
            MOVE();
            float const angle = params_35c[0];
            rotation_12c = angle;
            if (x_ec > 1680.0 || x_ec < -400.0) { retire(); return; }
            float payload[3];
            payload[0] = angle;
            payload[1] = 5;
            payload[2] = 3;
            SPAWN(851, 1, 3);
            break;
        }
        case 3:
            if (color_a_113 < 5) { retire(); return; }
            color_a_113 -= 5;
            color_g_111 -= 5;
            color_b_110 -= 5;
            scale_y_120 *= D(0.95f);
            scale_x_11c += D(0.01f);
            rotation_12c = params_35c[0];
            params_35c[1] = D(0.95f) * params_35c[1];
            MOVE();
            break;
        case 4:
            if (color_a_113 < 5) { retire(); return; }
            scale_y_120 = scale_x_11c = static_cast<float>(field_378 + scale_x_11c);
            color_a_113 -= 5;
            color_g_111 -= 5;
            color_b_110 -= 5;
            field_378 *= D(0.9f);
            break;
        }
        x_ec += facing_104 * velocity_x_f4;
        y_f0 += velocity_y_f8;
        if (advance_frame()) retire();
        if (time_counter_144 != 0 || frame_timer_142 != 0 || frame_index_140 != 0 || sequence_index_13e != 2) return;
        retire();
        return;

    case 852:
        switch (sequence_index_13e) {
        case 0:
            if (color_a_113 < 10) { retire(); return; }
            color_a_113 -= 10;
            color_g_111 -= 10;
            color_b_110 -= 10;
            scale_y_120 = scale_x_11c = static_cast<float>(field_378 + scale_x_11c);
            rotation_12c -= field_37c;
            field_37c *= D(0.9f);
            field_378 = D(0.9f) * field_378;
            break;
        case 1:
            if (color_a_113 >= 10) {
                color_a_113 -= 10;
                color_g_111 -= 10;
                color_b_110 -= 10;
                scale_y_120 = scale_x_11c = static_cast<float>(field_378 + scale_x_11c);
                rotation_12c -= field_37c;
                field_37c *= D(0.9f);
                field_378 = D(0.9f) * field_378;
            } else {
                retire();
                return;
            }
            break;
        }
        if (advance_frame()) retire();
        return;

    case 853:
        advance_state_six_counter_conditional(0);
        if (field_190 != 0 && ++word_36c >= 6) { field_190 = 0; byte_194 = 1; word_36c = 0; }
        if (sequence_index_13e <= 1) {
            if (owner_398->action_id_13c != 603 || owner_398->sequence_index_13e >= 3) {
                select_sequence(2);
                byte_194 = 0;
                return;
            }
            x_ec = owner_398->x_ec;
            y_f0 = stage_surface_height_at_x();
        }
        if (sequence_index_13e == 4) {
            scale_y_120 = scale_x_11c = static_cast<float>(1.0f - field_378);
            field_378 *= D(0.85f);
            if (word_36c == 0) {
                if (owner_398->action_id_13c == 603 && owner_398->sequence_index_13e < 3) x_ec = owner_398->x_ec;
                else word_36c = 1;
            }
            if (word_36c == 1) {
                if (color_a_113 <= 20) { retire(); return; }
                color_a_113 -= 20;
            }
            y_f0 = stage_surface_height_at_x();
        }
        if (sequence_index_13e == 5) {
            if (frame_index_140 == 17) {
                if (color_a_113 <= 10) { retire(); return; }
                color_a_113 -= 10;
                color_g_111 -= 10;
                color_b_110 -= 10;
            }
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + D(0.6f));
            y_f0 = owner_398->y_f0 + 200.0;
            x_ec = owner_398->x_ec;
        }
        if (sequence_index_13e == 6) {
            velocity_y_f8 = static_cast<float>(velocity_y_f8 + 0.25);
            y_f0 = static_cast<float>(velocity_y_f8 + y_f0);
            if (y_f0 >= 1400.0f) { retire(); return; }
        }
        if (advance_frame()) retire();
        return;

    case 854:
        switch (sequence_index_13e) {
        case 0:
        case 1:
            if (owner_398->action_id_13c != 604) { retire(); return; }
            position_relative(0, 0);
            break;
        case 2: {
            advance_state_six_counter_conditional(0);
            MOVE();
            if (field_190 != 0 && byte_194 > 0 && ++word_36c >= 1) { word_36c = 0; field_190 = 0; }
            float const angle = params_35c[0];
            rotation_12c = angle;
            if (x_ec > 1680.0 || x_ec < -400.0) { retire(); return; }
            float payload[3];
            payload[0] = angle;
            payload[1] = 5;
            payload[2] = 3;
            SPAWN(854, 1, 3);
            if (time_counter_144 % 2 == 0) {
                double const y = y_f0;
                if (stage_surface_height_at_x() <= y) {
                    double const next_y = y_f0;
                    if (next_y - stage_surface_height_at_x() <= 300.0) {
                        float ground_payload[3];
                        ground_payload[0] = 0;
                        ground_payload[1] = 0;
                        ground_payload[2] = 7;
                        spawn_unparented(854, x_ec, stage_surface_height_at_x(), facing_104, 1, reinterpret_cast<const unsigned *>(ground_payload), 3);
                    }
                }
            }
            break;
        }
        case 3:
            if (color_a_113 < 5) { retire(); return; }
            color_a_113 -= 5;
            color_g_111 -= 5;
            color_b_110 -= 5;
            scale_y_120 *= D(0.95f);
            scale_x_11c += D(0.01f);
            rotation_12c = params_35c[0];
            params_35c[1] = D(0.95f) * params_35c[1];
            MOVE();
            break;
        case 4:
            if (color_a_113 < 5) { retire(); return; }
            scale_y_120 = scale_x_11c = static_cast<float>(field_378 + scale_x_11c);
            color_a_113 -= 5;
            color_g_111 -= 5;
            color_b_110 -= 5;
            field_378 *= D(0.9f);
            break;
        case 5:
            if (color_a_113 < 5) { retire(); return; }
            color_a_113 -= 5;
            color_g_111 -= 5;
            color_b_110 -= 5;
            scale_y_120 = scale_x_11c = static_cast<float>(field_378 + scale_x_11c);
            rotation_12c -= field_37c;
            field_37c *= D(0.9f);
            field_378 = D(0.9f) * field_378;
            break;
        case 6:
            if (!related_39c) { retire(); return; }
            x_ec = related_39c->x_ec;
            y_f0 = related_39c->y_f0;
            break;
        case 7:
            if (color_a_113 >= 5) {
                scale_x_11c = field_378 + scale_x_11c;
                scale_y_120 *= D(0.95f);
                color_a_113 -= 5;
                color_g_111 -= 5;
                color_b_110 -= 5;
                field_378 *= D(0.9f);
            } else {
                retire();
                return;
            }
            break;
        }
        x_ec += facing_104 * velocity_x_f4;
        y_f0 += velocity_y_f8;
        if (advance_frame()) retire();
        if (time_counter_144 != 0 || frame_timer_142 != 0 || frame_index_140 != 0 || sequence_index_13e != 2) return;
        retire();
        return;

    case 855:
        switch (sequence_index_13e) {
        case 0:
            if (color_a_113 >= 10) {
                color_a_113 -= 10;
                color_g_111 -= 10;
                color_b_110 -= 10;
                scale_y_120 = scale_x_11c = static_cast<float>(field_378 + scale_x_11c);
                rotation_12c -= field_37c;
                field_37c *= D(0.9f);
                field_378 = D(0.9f) * field_378;
            } else {
                retire();
                return;
            }
            break;
        case 1:
            if (color_a_113 >= 10) {
                color_a_113 -= 10;
                color_g_111 -= 10;
                color_b_110 -= 10;
                scale_y_120 = scale_x_11c = static_cast<float>(field_378 + scale_x_11c);
                rotation_12c -= field_37c;
                field_37c *= D(0.9f);
                field_378 = D(0.9f) * field_378;
            } else {
                retire();
                return;
            }
            break;
        case 2:
            scale_y_120 = scale_x_11c = static_cast<float>(1.0f - field_378);
            field_378 *= D(0.9f);
            if (owner_398->action_id_13c != 605 || owner_398->sequence_index_13e > 2) { retire(); return; }
            position_relative(90, 125);
            break;
        }
        if (advance_frame()) retire();
        return;

    case 856:
        switch (sequence_index_13e) {
        case 0:
            if (color_a_113 >= 10) {
                color_a_113 -= 10;
                color_g_111 -= 10;
                color_b_110 -= 10;
                scale_y_120 = scale_x_11c = static_cast<float>(field_378 + scale_x_11c);
                rotation_12c -= field_37c;
                field_37c *= D(0.9f);
                field_378 = D(0.9f) * field_378;
            } else {
                retire();
                return;
            }
            break;
        case 1:
            if (color_a_113 >= 10) {
                color_a_113 -= 10;
                color_g_111 -= 10;
                color_b_110 -= 10;
                scale_y_120 = scale_x_11c = static_cast<float>(field_378 + scale_x_11c);
                rotation_12c -= field_37c;
                field_37c *= D(0.9f);
                field_378 = D(0.9f) * field_378;
            } else {
                retire();
                return;
            }
            break;
        case 2:
            scale_y_120 = scale_x_11c = static_cast<float>(1.0f - field_378);
            field_378 *= D(0.9f);
            if (owner_398->action_id_13c != 606 || owner_398->sequence_index_13e != 4) { retire(); return; }
            position_relative(90, 25);
            break;
        }
        if (advance_frame()) retire();
        return;

    case 857: {
        switch (sequence_index_13e) {
        case 0:
            if (owner_398->action_id_13c == 607) {
                if (owner_398->sequence_index_13e >= 2) {
                    scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.9f));
                    if (color_a_113 >= 30) color_a_113 -= 30;
                    else { retire(); return; }
                } else {
                    position_relative(20, 100);
                }
            } else {
                scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.9f));
                if (color_a_113 >= 30) color_a_113 -= 30;
                else { retire(); return; }
            }
            break;
        case 1:
        case 2: {
            if (owner_398->word_184 <= 0) { retire(); return; }
            if (time_counter_144 == 1 && owner_398->action_id_13c == 607 && owner_398->sequence_index_13e <= 1 && params_35c[3] <= 45.0f) {
                field_380 = params_35c[0];
                float const wanted = -atan2_degrees(
                    static_cast<float>(target_170->y_f0 + 100.0 - y_f0),
                    static_cast<float>((target_170->x_ec - x_ec) * facing_104));
                float const delta = static_cast<float>(wanted - params_35c[0]);
                float diff = static_cast<float>(static_cast<int>(delta) % 360);
                if (diff > 180.0f) diff -= 360.0;
                if (diff < -180.0f) diff = 360.0 + diff;
                float const magnitude = static_cast<float>(fabs(diff));
                if (magnitude <= 7.0) field_380 = wanted;
                else if (diff < 0.0f) field_380 -= 7.0;
                else if (diff > 0.0f) field_380 += 7.0;
                float payload[4];
                payload[0] = field_380;
                payload[1] = 0;
                payload[3] = params_35c[3] + 1.0;
                if (sequence_index_13e == 1) {
                    payload[2] = 2;
                    SPAWN_AT(857,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                } else {
                    payload[2] = 1;
                    SPAWN_AT(857,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                }
                payload[2] = 3;
                SPAWN_AT(857,
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                    static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                next_sequence_frame();
            }
            if (time_counter_144 >= 30) {
                float payload[4];
                payload[0] = 0;
                payload[1] = 0;
                payload[2] = 4;
                payload[3] = 0;
                SPAWN_AT(857,
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                    static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                owner_398->dispatch_character_wave_handle(17);
                retire();
                return;
            }
            break;
        }
        case 3:
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.9f));
            if (time_counter_144 >= 4) {
                if (color_a_113 >= 30) color_a_113 -= 30;
                else { retire(); return; }
            }
            break;
        case 4:
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.9f));
            if (time_counter_144 >= 4) {
                byte_194 = 0;
                if (color_a_113 >= 30) color_a_113 -= 30;
                else { retire(); return; }
            }
            break;
        }
        if (advance_frame()) retire();
        return;
    }

    case 858:
        if (sequence_index_13e == 0) {
            if (word_36c == 0) {
                if (color_a_113 <= 245) color_a_113 += 10;
                else color_a_113 = 255;
                x_ec = owner_398->x_ec;
                y_f0 = owner_398->y_f0;
                if (owner_398->word_890 <= 0) word_36c = 1;
            } else {
                if (color_a_113 < 5) { retire(); return; }
                color_a_113 -= 5;
            }
        }
        if (advance_frame()) retire();
        return;

    case 859: {
        switch (sequence_index_13e) {
        case 0:
            if (word_36c != 0) { retire(); return; }
            if (owner_398->action_id_13c != 609) word_36c = 1;
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0;
            break;
        case 1:
            if (word_36c != 0) { retire(); return; }
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + D(0.02f));
            if (owner_398->action_id_13c != 609 || (owner_398->sequence_index_13e == 2 && owner_398->frame_index_140 >= 2)) word_36c = 1;
            x_ec = owner_398->x_ec + facing_104 * owner_398->frame_data_158->offset_x_98;
            y_f0 = owner_398->y_f0 - owner_398->frame_data_158->offset_y_9c;
            break;
        case 2:
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + D(0.01f));
            if (color_a_113 < 5) { retire(); return; }
            color_a_113 -= 5;
            MOVE();
            params_35c[1] *= D(0.97f);
            velocity_y_f8 *= D(0.15f);
            break;
        case 3:
            if (color_a_113 >= 2) {
                color_a_113 -= 2;
                MOVE();
                params_35c[1] *= D(0.98f);
            } else {
                retire();
                return;
            }
            break;
        }
        x_ec += facing_104 * velocity_x_f4;
        y_f0 += velocity_y_f8;
        if (advance_frame()) retire();
        if (sequence_index_13e == 0 && frame_timer_142 == 0 && frame_index_140 == 2) {
            for (float f = 0.0f; f < 20.0f; f += 1.0) {
                float payload[3];
                payload[0] = -random_float(180);
                payload[1] = static_cast<float>(random_float(40) * D(0.1f) + 18.0);
                payload[2] = 3.0f;
                SPAWN_AT(859, x_ec + facing_104 * 170, y_f0, 1, 3);
            }
        }
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
        return;
    }

    case 900: {
        if (field_190 == 5) { retire(); return; }
        switch (sequence_index_13e) {
        case 0:
            if ((owner_398->action_id_13c != 710 && owner_398->action_id_13c != 711) ||
                (owner_398->action_id_13c == 710 && owner_398->sequence_index_13e >= 2) ||
                (owner_398->action_id_13c == 711 && owner_398->sequence_index_13e >= 3)) {
                scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.9f));
                if (color_a_113 >= 30) color_a_113 -= 30;
                else { retire(); return; }
            } else {
                if (owner_398->action_id_13c == 710) position_relative(20, 100);
                if (owner_398->action_id_13c == 711) position_relative(0, 200);
            }
            break;
        case 1:
        case 2: {
            if (owner_398->word_184 <= 0) { retire(); return; }
            if (time_counter_144 == 1 &&
                ((owner_398->action_id_13c == 710 && owner_398->sequence_index_13e <= 1) ||
                 (owner_398->action_id_13c == 711 && owner_398->sequence_index_13e <= 2))) {
                field_380 = params_35c[0];
                float const wanted = -atan2_degrees(
                    static_cast<float>(target_170->y_f0 + 100.0 - y_f0),
                    static_cast<float>((target_170->x_ec - x_ec) * facing_104));
                float const delta = static_cast<float>(wanted - params_35c[0]);
                float diff = static_cast<float>(static_cast<int>(delta) % 360);
                if (diff > 180.0f) diff -= 360.0;
                if (diff < -180.0f) diff = 360.0 + diff;
                float const magnitude = static_cast<float>(fabs(diff));
                if (magnitude <= 7.0) field_380 = wanted;
                else if (diff < 0.0f) field_380 -= 7.0;
                else if (diff > 0.0f) field_380 += 7.0;
                float payload[4];
                payload[0] = field_380;
                payload[1] = 0;
                payload[3] = params_35c[3] + 1.0;
                if (sequence_index_13e == 1) {
                    payload[2] = 2;
                    SPAWN_AT(900,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                } else {
                    payload[2] = 1;
                    SPAWN_AT(900,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                }
                payload[2] = 3;
                SPAWN_AT(900,
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                    static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                next_sequence_frame();
            }
            if (time_counter_144 >= 45) {
                float payload[4];
                payload[0] = 0;
                payload[1] = 0;
                payload[2] = 4;
                payload[3] = 0;
                SPAWN_AT(900,
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 28.0 * facing_104 + x_ec),
                    static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 28.0 + y_f0), 1, 4);
                owner_398->dispatch_character_wave_handle(17);
                retire();
                return;
            }
            break;
        }
        case 3:
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.9f));
            if (time_counter_144 >= 4) {
                if (color_a_113 >= 30) color_a_113 -= 30;
                else { retire(); return; }
            }
            break;
        case 4:
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.9f));
            if (time_counter_144 >= 4) {
                byte_194 = 0;
                if (color_a_113 >= 30) color_a_113 -= 30;
                else { retire(); return; }
            }
            break;
        }
        if (advance_frame()) retire();
        return;
    }

    case 901: {
        if (OUTSIDE(1380.0f, -100.0, 1360.0f, -100.0) || field_190 == 5) { retire(); return; }
        switch (sequence_index_13e) {
        case 0:
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + D(0.2f));
            if (color_a_113 >= 15) {
                color_a_113 -= 15;
                color_g_111 -= 15;
                color_b_110 -= 15;
            } else {
                retire();
                return;
            }
            break;
        case 1:
            MOVE();
            params_35c[1] -= 0.5;
            if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8 * 0.25;
            rotation_12c = field_37c + rotation_12c;
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + D(0.02f));
            if (time_counter_144 >= 0) {
                if (color_a_113 > 5) color_a_113 -= 5;
                else { retire(); return; }
            }
            break;
        case 2:
            if (owner_398->action_id_13c != 720 || owner_398->sequence_index_13e != 3) { retire(); return; }
            x_ec = owner_398->velocity_x_f4 * facing_104 + owner_398->x_ec;
            y_f0 = owner_398->velocity_y_f8 + owner_398->y_f0;
            break;
        case 3:
        case 10:
            rotation_12c += 5.0;
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + D(0.05f));
            if (color_a_113 <= 10) { retire(); return; }
            color_a_113 -= 10;
            break;
        case 4: {
            advance_state_six_counter_conditional(0);
            if (field_190 != 0 && ++word_36c >= 5) { word_36c = 0; byte_194 = 1; field_190 = 0; }
            double const y = y_f0;
            if (y - stage_surface_height_at_x() > 10.0) retire();
            else {
                double const next_y = y_f0;
                if (next_y - stage_surface_height_at_x() < -10.0) retire();
            }
            MOVE();
            if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
            x_ec += velocity_x_f4 * facing_104;
            y_f0 = static_cast<float>(velocity_y_f8 + y_f0);
            float payload[3];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            SPAWN_AT(901, static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(40))) + x_ec - 20.0), y_f0, 1, 3);
            break;
        }
        case 5:
            scale_x_11c += D(0.05f);
            scale_y_120 *= D(0.98f);
            if (time_counter_144 >= 0) {
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_b_110 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 6:
            rotation_12c += 3.0;
            if (owner_398->action_id_13c != 720 || owner_398->sequence_index_13e >= 4) word_36c = 1;
            if (word_36c == 0) {
                if (color_a_113 < 250) color_a_113 += 5;
                else color_a_113 = 255;
                scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + D(0.05f));
                x_ec = owner_398->x_ec;
            } else {
                if (color_a_113 > 15) {
                    color_a_113 -= 15;
                    color_g_111 -= 15;
                    color_b_110 -= 15;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 7:
            advance_state_six_counter_conditional(10);
            if (time_counter_144 % 5 == 0) {
                float payload[3];
                payload[0] = rotation_12c;
                payload[1] = 0;
                payload[2] = 8;
                SPAWN(901, 1, 3);
            }
            if (field_190 != 0) { retire(); return; }
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8;
            break;
        case 8:
            if (color_a_113 > 15) {
                color_a_113 -= 15;
                color_g_111 -= 15;
                color_b_110 -= 15;
            } else {
                retire();
                return;
            }
            break;
        case 9:
            if (owner_398->action_id_13c != 721 || owner_398->sequence_index_13e != 4) { retire(); return; }
            x_ec = owner_398->velocity_x_f4 * facing_104 + owner_398->x_ec;
            y_f0 = owner_398->velocity_y_f8 + owner_398->y_f0;
            break;
        }
        if (advance_frame()) retire();
        if (time_counter_144 != 0 || frame_timer_142 != 0 || frame_index_140 != 0 || sequence_index_13e != 6) return;
        retire();
        return;
    }

    case 902:
        if (field_190 == 5) { retire(); return; }
        switch (sequence_index_13e) {
        case 0:
            if (owner_398->word_184 <= 0 || time_counter_144 >= 120) {
                float payload[3];
                payload[0] = 0;
                payload[1] = 0;
                payload[2] = 4;
                SPAWN(902, 1, 3);
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 0) {
                replace_secondary(991, 20, 10, 1, 2);
            }
            advance_state_six_counter_conditional(0);
            params_35c[1] += 0.25;
            MOVE();
            break;
        case 1:
            if (owner_398->word_184 <= 0 || time_counter_144 >= 60) {
                float payload[3];
                payload[0] = 0;
                payload[1] = 0;
                payload[2] = 4;
                SPAWN(902, 1, 3);
                retire();
                return;
            }
            if (word_36c == 0) {
                if (color_a_113 <= 245) color_a_113 += 10;
                else {
                    color_a_113 = 255;
                    byte_194 = 1;
                    word_36c = 1;
                    replace_secondary(991, 20, 10, 1, 2);
                }
            }
            advance_state_six_counter_conditional(0);
            break;
        case 2:
            scale_y_120 = scale_x_11c = static_cast<float>((1.0f - field_378) * 4.0);
            field_378 *= D(0.95f);
            if (time_counter_144 >= 15) {
                if (color_a_113 >= 5) color_a_113 -= 5;
                else { retire(); return; }
            }
            break;
        case 3:
            MOVE();
            params_35c[1] *= D(0.95f);
            if (time_counter_144 >= 15) {
                scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.99f));
                if (color_a_113 >= 5) color_a_113 -= 5;
                else { retire(); return; }
            }
            break;
        case 4:
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.95f));
            if (color_a_113 < 10) { retire(); return; }
            color_a_113 -= 10;
            break;
        case 5:
            advance_state_six_counter_conditional(10);
            if (owner_398->word_184 <= 0 || time_counter_144 >= 240 || byte_194 <= 0) {
                float payload[3];
                payload[0] = 0;
                payload[1] = 0;
                payload[2] = 4;
                SPAWN(902, 1, 3);
                retire();
                return;
            }
            MOVE();
            rotation_12c = params_35c[0];
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 < -200.0 || y_f0 > 960.0) { retire(); return; }
            break;
        }
        x_ec += facing_104 * velocity_x_f4;
        y_f0 += velocity_y_f8;
        if (advance_frame()) retire();
        return;

    case 903:
        if (field_190 == 5) { retire(); return; }
        switch (sequence_index_13e) {
        case 0:
            if (word_36c == 0) {
                scale_x_11c = static_cast<float>(scale_x_11c + D(0.3f));
                if (scale_x_11c >= 10.0f) scale_x_11c = 10;
                scale_y_120 = (1.0f - field_378) * D(0.8f) + D(0.2f);
                field_378 *= D(0.95f);
                if (owner_398->word_184 <= 0) word_36c = 1;
                if (owner_398->word_7d0 == 2) {
                    word_36c = 1;
                    float payload[3];
                    payload[0] = params_35c[0];
                    payload[1] = 40;
                    payload[2] = 1;
                    SPAWN(903, 1, 3);
                }
                x_ec = owner_398->x_ec;
                y_f0 = owner_398->y_f0 + 230.0;
            }
            if (word_36c == 1) {
                if (color_a_113 < 5) { retire(); return; }
                color_a_113 -= 5;
                color_b_110 -= 5;
                color_g_111 -= 5;
            }
            break;
        case 1:
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) {
                replace_secondary(991, 60, 10, 1, 2);
            }
            if (owner_398->word_184 <= 0) {
                byte_194 = 0;
                if (color_a_113 < 25) { retire(); return; }
                color_a_113 -= 25;
                color_b_110 -= 25;
                color_g_111 -= 25;
            } else if (time_counter_144 % 2 == 0) {
                float payload[3];
                payload[0] = random_float(360);
                payload[1] = random_float(11) + 4.0;
                payload[2] = 2;
                SPAWN(903, 1, 3);
            }
            MOVE();
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 < -200.0 || y_f0 > 960.0) { retire(); return; }
            break;
        case 2:
            MOVE();
            params_35c[1] *= D(0.95f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.99f));
            if (color_a_113 < 15) { retire(); return; }
            color_a_113 -= 15;
            color_g_111 -= 15;
            color_b_110 -= 15;
            break;
        case 3:
            advance_state_six_counter_conditional(2);
            if (owner_398->word_184 <= 0 || time_counter_144 >= 240 || byte_194 <= 0) {
                select_sequence(4);
                velocity_x_f4 = 0;
                velocity_y_f8 = 0;
            }
            MOVE();
            rotation_12c = params_35c[0];
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 < -200.0 || y_f0 > 960.0) { retire(); return; }
            break;
        case 4:
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.95f));
            if (color_a_113 < 10) { retire(); return; }
            color_a_113 -= 10;
            break;
        case 5:
            if (word_36c == 0) {
                double const horizontal = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1];
                x_ec = horizontal * facing_104 + owner_398->x_ec;
                y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * params_35c[1] + (owner_398->y_f0 + 230.0);
                params_35c[1] *= D(0.9f);
                scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.99f));
                if (owner_398->action_id_13c != 741) word_36c = 1;
                if (time_counter_144 >= 20) {
                    if (color_a_113 < 5) { retire(); return; }
                    color_a_113 -= 5;
                    color_g_111 -= 5;
                    color_b_110 -= 5;
                }
            }
            if (word_36c == 1) {
                scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * D(0.99f));
                if (color_a_113 < 5) { retire(); return; }
                color_a_113 -= 5;
                color_g_111 -= 5;
                color_b_110 -= 5;
            }
            break;
        case 6:
            scale_y_120 = scale_x_11c = static_cast<float>((1.0f - field_378) * 4.0);
            field_378 *= D(0.95f);
            if (time_counter_144 >= 15) {
                if (color_a_113 >= 5) color_a_113 -= 5;
                else { retire(); return; }
            }
            break;
        case 7: {
            float const s = 1.0f - field_378;
            scale_x_11c = s;
            scale_y_120 = s;
            field_378 *= D(0.95f);
            if (owner_398->word_7d0 != 1 || owner_398->action_id_13c != 741) word_36c = 1;
            if (word_36c == 0) {
                if (color_a_113 <= 235) color_a_113 += 20;
                else color_a_113 = 255;
                x_ec = owner_398->x_ec;
                y_f0 = owner_398->y_f0 + 230.0;
            } else {
                if (color_a_113 >= 5) color_a_113 -= 5;
                else { retire(); return; }
            }
            break;
        }
        }
        x_ec += facing_104 * velocity_x_f4;
        y_f0 += velocity_y_f8;
        if (advance_frame()) retire();
        return;

    case 980:
        update_ping_pong_motion();
        if (advance_frame()) retire();
        return;

    case 990:
        x_ec = owner_398->x_ec - facing_104 * 82;
        y_f0 = owner_398->y_f0 + 132.0;
        if (owner_398->action_id_13c != 600 || owner_398->sequence_index_13e != 1) { retire(); return; }
        if (advance_frame()) retire();
        return;

    case 998:
        if (sequence_index_13e == 0) {
            if (owner_398->action_id_13c > 153 && owner_398->action_id_13c < 158) position_relative(55, 55);
            if (owner_398->action_id_13c > 149 && owner_398->action_id_13c < 154) position_relative(35, 95);
            if (owner_398->action_id_13c == 158) position_relative(85, 90);
        }
        if (advance_frame()) {
            retire();
            owner_398->byte_7f5 = 0;
        }
        return;

    default:
        update_default_action();
        return;
    }
}

} // namespace th123
