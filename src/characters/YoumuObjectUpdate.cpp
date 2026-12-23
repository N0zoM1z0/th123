#include "characters/YoumuObjectUpdate.hpp"

namespace th123 {

#define D(x) static_cast<double>(x)
#define RND(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))
#define MOVE() motion_004.set_components(params_35c[0], params_35c[1])
#define STEP() { x_ec += facing_104 * velocity_x_f4; y_f0 += velocity_y_f8; }
#define RETIRE() { --lifetime_34c; return; }
#define FRAME_EXIT() { if (advance_frame()) --lifetime_34c; return; }
#define FADE(s) { if (color_a_113 >= (s)) color_a_113 -= (s); else RETIRE(); }
#define FADE_GT(s) { if (color_a_113 > (s)) color_a_113 -= (s); else RETIRE(); }
#define FADE_AGR(s) \
    { \
        if (color_a_113 >= (s)) { \
            color_a_113 -= (s); \
            color_g_111 -= (s); \
            color_r_112 -= (s); \
        } else \
            RETIRE(); \
    }
#define SCALE(expr) { scale_y_120 = scale_x_11c = static_cast<float>(expr); }
#define SPAWN(a, l, p, n) spawn_unparented((a), x_ec, y_f0, facing_104, (l), (p), (n))
#define OUTSIDE(xh, xl, yh, yl) (x_ec > (xh) || x_ec < (xl) || y_f0 > (yh) || y_f0 < (yl))
#define ENTRY(p) (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == (p))
#define FOLLOW_OWNER() \
    { \
        x_ec = facing_104 * owner_398->velocity_x_f4 + owner_398->x_ec; \
        y_f0 = owner_398->velocity_y_f8 + owner_398->y_f0; \
    }
#define OWNER_ACTION_IS(a, b) (owner_398->action_id_13c == (a) || owner_398->action_id_13c == (b))
#define TRAIL() \
    { \
        float pkt[3]; \
        pkt[0] = 0; \
        pkt[1] = 0; \
        pkt[2] = 1; \
        spawn_unparented(899, static_cast<float>(RND(50) - 25.0 + x_ec), static_cast<float>(RND(50) - 25.0 + y_f0), facing_104, -1, pkt, 3); \
    }
#define ORBIT_SPAWN() \
    spawn_unparented(801, static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) * 50.0 * facing_104 + x_ec), \
                     static_cast<float>(lookup_orientation_sine_quantized_abs(-pkt[0]) * 50.0 + y_f0), facing_104, 1, pkt, 4)
#define AIM_AT_TARGET() \
    { \
        params_35c[0] = -atan2_degrees(static_cast<float>(target_170->y_f0 - y_f0 + 100.0), \
                                       static_cast<float>(facing_104 * (target_170->x_ec - x_ec))); \
        if (params_35c[0] > 10.0f) params_35c[0] = 10.0f; \
        if (params_35c[0] < -10.0f) params_35c[0] = -10.0f; \
    }
#define PHANTOM_STOP() \
    { \
        velocity_x_f4 = 0.0f; \
        velocity_y_f8 = 0.0f; \
        select_sequence(0); \
        byte_358 = -1; \
        owner_398->byte_8d1 = 0; \
    }
#define PHANTOM_RESET() \
    { \
        params_35c[1] = 0.0f; \
        PHANTOM_STOP(); \
    }
#define PHANTOM_DASH_TRAIL() \
    { \
        float pkt[3]; \
        pkt[0] = params_35c[1]; \
        pkt[1] = 0; \
        pkt[2] = 1; \
        SPAWN(813, 1, pkt, 3); \
        if (time_counter_144 % 2 == 0) { \
            pkt[0] = RND(360); \
            pkt[1] = 0; \
            pkt[2] = 0; \
            spawn_unparented(813, static_cast<float>(x_ec + 50.0 - RND(100)), static_cast<float>(y_f0 + 50.0 - RND(100)), facing_104, 1, pkt, 3); \
        } \
    }
#define CLAMP_VELOCITY() \
    { \
        if (velocity_x_f4 > 30.0) velocity_x_f4 = 30.0f; \
        if (velocity_x_f4 < -30.0) velocity_x_f4 = -30.0f; \
        if (velocity_y_f8 > 30.0) velocity_y_f8 = 30.0f; \
        if (velocity_y_f8 < -30.0) velocity_y_f8 = -30.0f; \
    }
#define RADIAL_BURST(final_kind, hard_only) \
    { \
        if (owner_398->health_184 <= 0) RETIRE(); \
        if (time_counter_144 % 2 == 0 && word_36c < 8) { \
            if (word_36c == 0) field_378 = params_35c[0] + 90.0; \
            if (word_36c == 1) field_378 = params_35c[0] - 90.0; \
            if (word_36c == 2) field_378 = params_35c[0]; \
            if (word_36c == 3) field_378 = params_35c[0] + 180.0; \
            if (word_36c == 4) field_378 = params_35c[0] + 45.0; \
            if (word_36c == 5) field_378 = params_35c[0] + 135.0; \
            if (word_36c == 6) field_378 = params_35c[0] - 45.0; \
            if (word_36c == 7) field_378 = params_35c[0] - 135.0; \
            if (word_36c % 2 == 0) owner_398->dispatch_character_wave_handle(1); \
            float pkt[3]; \
            pkt[0] = 90.0 + field_378; \
            pkt[1] = 0.5f; \
            pkt[2] = 2; \
            spawn_unparented(901, static_cast<float>(lookup_orientation_cosine_quantized_abs(-field_378) * 100.0 * facing_104 + x_ec), \
                             static_cast<float>(lookup_orientation_sine_quantized_abs(-field_378) * 100.0 + y_f0), facing_104, 1, pkt, 3); \
            ++word_36c; \
        } \
        if (time_counter_144 >= params_35c[1]) { \
            float pkt[3]; \
            pkt[0] = 0; \
            pkt[1] = 0; \
            pkt[2] = 0; \
            SPAWN(901, 1, pkt, 3); \
            float fragments[3]; \
            for (int n = 0; n < 6; ++n) { \
                fragments[0] = RND(360); \
                fragments[1] = static_cast<float>(RND(50) * D(0.1f)) + 10.0; \
                fragments[2] = 1; \
                SPAWN(901, 1, fragments, 3); \
            } \
            pkt[1] = 0.5f; \
            pkt[2] = (final_kind); \
            SPAWN(901, 1, pkt, 3); \
            pkt[2] = 1; \
            SPAWN(901, 1, pkt, 3); \
            if (!(hard_only) || g_match_identifier == 3) { \
                float sparks[3]; \
                for (int n = 0; n < 4; ++n) { \
                    sparks[0] = RND(360); \
                    sparks[1] = static_cast<float>(RND(50) * D(0.1f)) + 5.0; \
                    sparks[2] = 7; \
                    SPAWN(901, 1, sparks, 3); \
                } \
            } \
            owner_398->dispatch_character_wave_handle(4); \
            RETIRE(); \
        } \
    }

void YoumuObjectUpdateView::update_action_state() {
    YoumuUpdateOwnerView *owner_ref = owner_398;

    switch (action_id_13c) {
    case 800:
        if (field_190 == 5) RETIRE();
        if (sequence_index_13e == 0) {
            if (owner_398->action_id_13c > 49 && owner_398->action_id_13c < 150) RETIRE();
            MOVE();
            STEP();
            if (time_counter_144 % 2 == 0) {
                owner_398->dispatch_character_wave_handle(0);
                float pkt[5];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 2;
                pkt[3] = 0;
                pkt[4] = params_35c[4];
                SPAWN(800, 1, pkt, 5);
                pkt[2] = 3;
                SPAWN(800, 1, pkt, 5);
                ++word_36c;
            }
            if (word_36c >= params_35c[3]) RETIRE();
        }
        if (sequence_index_13e == 1) {
            if (frame_index_140 == 0) {
                if (emit_repeated(0, 0, 3)) RETIRE();
                params_35c[1] += 0.5;
                if (field_190 != 0) {
                    next_sequence_frame();
                    byte_194 = 0;
                }
                if (OUTSIDE(1380.0f, -100.0, 1200.0f, -120.0)) RETIRE();
                MOVE();
                STEP();
            } else {
                SCALE(scale_x_11c - D(0.01f));
                FADE_AGR(15);
            }
        }
        if (sequence_index_13e == 2) {
            field_378 = static_cast<float>(field_378 + 5.0);
            if (field_378 > 90.0f) field_378 = 90.0f;
            field_37c -= D(0.005f);
            SCALE(lookup_orientation_cosine_quantized_abs(field_378) + field_37c);
            if (time_counter_144 >= 18) {
                FADE_AGR(15);
            } else {
                if (emit_repeated(0, 0, 3)) RETIRE();
            }
            if (time_counter_144 == 18) {
                float pkt[5];
                pkt[0] = 0;
                pkt[1] = 5;
                pkt[2] = 1;
                pkt[3] = 0;
                pkt[4] = params_35c[4];
                SPAWN(800, 1, pkt, 5);
            }
        }
        if (sequence_index_13e == 3) {
            SCALE(scale_x_11c + 0.25);
            FADE_AGR(20);
        }
        FRAME_EXIT();

    case 801:
        if (field_190 == 5) RETIRE();
        if (sequence_index_13e == 0) {
            if (frame_index_140 == 0) {
                if (emit_repeated(0, 0, 3)) RETIRE();
                params_35c[1] += 0.5;
                if (field_190 != 0 || time_counter_144 >= static_cast<int>(params_35c[3])) {
                    next_sequence_frame();
                    byte_194 = 0;
                }
                if (OUTSIDE(1380.0f, -100.0, 1200.0f, -120.0)) RETIRE();
                MOVE();
                STEP();
            } else {
                SCALE(scale_x_11c - D(0.01f));
                FADE_AGR(15);
            }
        }
        if (sequence_index_13e == 1) {
            SCALE(scale_x_11c * D(0.9f));
            if (time_counter_144 == 0) {
                float pkt[4];
                pkt[0] = params_35c[0];
                pkt[1] = 6;
                pkt[2] = 0;
                pkt[3] = params_35c[3];
                SPAWN(801, 1, pkt, 4);
            }
            if (time_counter_144 >= 0) FADE_AGR(15);
        }
        if (sequence_index_13e == 2) {
            SCALE(scale_x_11c + 0.25);
            FADE_AGR(40);
        }
        FRAME_EXIT();

    case 810:
        skill_index_18c = 0;
        if (field_190 == 5) RETIRE();
        if (sequence_index_13e == 0 || sequence_index_13e == 1) {
            advance_six(0);
            if (frame_index_140 == 5) {
                --word_36c;
                if (byte_194 == 0 || word_36c <= 0 || (OWNER_ACTION_IS(500, 501) && owner_398->frame_index_140 == 0)) {
                    next_sequence_frame();
                    return;
                }
            }
            int limit = 3;
            if (owner_398->level_6a4 >= 1) limit = 4;
            if (owner_398->level_6a4 >= 2) limit = 6;
            if (owner_398->level_6a4 >= 3) limit = 8;
            if (owner_398->level_6a4 >= 4) limit = 10;
            if (word_370 <= limit && word_370 < limit_1a0) {
                owner_398->dispatch_character_wave_handle(0);
                float pkt[3];
                pkt[0] = RND(30) - 15.0;
                pkt[1] = RND(5) + 7.5;
                pkt[2] = 4;
                spawn_unparented(810, static_cast<float>(RND(100) + x_ec - 50.0), static_cast<float>(y_f0 + 75.0 - RND(150)), facing_104, 1, pkt, 3);
                ++word_370;
            }
            if (emit_repeated(0, 0, 0)) RETIRE();
            rotation_12c += 30.0;
        }
        if (sequence_index_13e == 2 || sequence_index_13e == 3) {
            advance_six(0);
            if (frame_index_140 == 5) {
                --word_36c;
                if (field_190 != 0) {
                    if (field_190 == 4) byte_194 = 0;
                    if (++word_36e >= 6) {
                        word_36e = 0;
                        field_190 = 0;
                    }
                }
                if (byte_194 == 0 || word_36c <= 0 || (OWNER_ACTION_IS(500, 501) && owner_398->frame_index_140 == 0)) {
                    set_sequence_frame(7);
                    return;
                }
                if (time_counter_144 >= 15) {
                    next_sequence_frame();
                    return;
                }
            }
            if (frame_index_140 == 6) {
                --word_36c;
                if (field_190 != 0) {
                    if (field_190 == 4) byte_194 = 0;
                    if (++word_36e >= 6) {
                        word_36e = 0;
                        field_190 = 0;
                    }
                }
                if (byte_194 == 0 || word_36c <= 0 || (OWNER_ACTION_IS(500, 501) && owner_398->frame_index_140 == 0)) {
                    next_sequence_frame();
                    return;
                }
            }
            int limit = 3;
            if (owner_398->level_6a4 >= 1) limit = 4;
            if (owner_398->level_6a4 >= 2) limit = 6;
            if (owner_398->level_6a4 >= 3) limit = 8;
            if (owner_398->level_6a4 >= 4) limit = 10;
            if (word_370 <= limit && word_370 < limit_1a0) {
                owner_398->dispatch_character_wave_handle(0);
                float pkt[3];
                pkt[0] = RND(30) - 15.0;
                pkt[1] = RND(5) + 7.5;
                pkt[2] = 4;
                spawn_unparented(810, static_cast<float>(RND(100) + x_ec - 50.0), static_cast<float>(y_f0 + 75.0 - RND(150)), facing_104, 1, pkt, 3);
                pkt[0] = RND(30) - 15.0;
                pkt[1] = RND(5) + 7.5;
                spawn_unparented(810, static_cast<float>(RND(100) + x_ec - 50.0), static_cast<float>(y_f0 + 75.0 - RND(150)), facing_104, 1, pkt, 3);
                ++word_370;
            }
            if (emit_repeated(0, 0, 0)) RETIRE();
            rotation_12c += 30.0;
        }
        if (sequence_index_13e == 4) {
            if (emit_repeated(0, 0, 3)) RETIRE();
            if (field_190 != 0 || time_counter_144 >= 60) {
                select_sequence(6);
                velocity_x_f4 = 0;
                velocity_y_f8 = 0;
                byte_194 = 0;
            }
            if (OUTSIDE(1380.0f, -100.0, 1200.0f, -120.0)) RETIRE();
            MOVE();
            STEP();
        }
        if (sequence_index_13e == 5) {
            SCALE(scale_x_11c + D(0.15f));
            FADE_AGR(10);
        }
        if (sequence_index_13e == 6) {
            SCALE(scale_x_11c - D(0.01f));
            FADE_AGR(15);
        }
        velocity_x_f4 = static_cast<float>(velocity_x_f4 * D(0.95f));
        if (velocity_x_f4 < D(0.1f)) velocity_x_f4 = 0.1f;
        x_ec = x_ec + (facing_104 * velocity_x_f4);
        if (advance_frame()) --lifetime_34c;
        if (ENTRY(1)) RETIRE();
        if (ENTRY(2)) RETIRE();
        if (ENTRY(3)) RETIRE();
        if (ENTRY(4)) RETIRE();
        return;

    case 811:
        skill_index_18c = 1;
        if (field_190 == 5) RETIRE();
        if (sequence_index_13e == 0) {
            if (!OWNER_ACTION_IS(520, 521)) RETIRE();
            FOLLOW_OWNER();
        }
        if (sequence_index_13e == 1) {
            if (!OWNER_ACTION_IS(520, 521)) RETIRE();
            FOLLOW_OWNER();
        }
        if (advance_frame()) --lifetime_34c;
        if (ENTRY(1)) --lifetime_34c;
        return;

    case 812:
        skill_index_18c = 2;
        if (field_190 == 5) RETIRE();
        if (sequence_index_13e == 0) {
            if (!OWNER_ACTION_IS(540, 541)) RETIRE();
            if (owner_398->sequence_index_13e == 0) FOLLOW_OWNER();
        }
        if (sequence_index_13e == 1) {
            if (!OWNER_ACTION_IS(540, 541)) RETIRE();
            if (owner_398->sequence_index_13e == 1) FOLLOW_OWNER();
        }
        if (sequence_index_13e == 0) {
            if (!OWNER_ACTION_IS(540, 541)) RETIRE();
            if (owner_398->sequence_index_13e == 2 || owner_398->sequence_index_13e == 7) FOLLOW_OWNER();
        }
        if (advance_frame()) --lifetime_34c;
        if (ENTRY(1)) --lifetime_34c;
        if (ENTRY(2)) --lifetime_34c;
        return;

    case 813:
        switch (sequence_index_13e) {
        case 0:
            FADE(8);
            SCALE(scale_x_11c * D(0.99f));
            velocity_y_f8 -= D(0.15f);
            break;
        case 1:
            FADE(20);
            rotation_12c += 15.0;
            SCALE(scale_x_11c + D(0.05f));
            break;
        }
        STEP();
        FRAME_EXIT();

    case 815:
        skill_index_18c = 4;
        if (field_190 == 5) RETIRE();
        if (sequence_index_13e <= 1) {
            SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 10.0)) * D(0.05f) + 1.0);
            if (emit_repeated(0, 3, 5)) RETIRE();
            if (advance_six(10) || time_counter_144 >= static_cast<int>(params_35c[3]) || byte_194 <= 0) {
                byte_194 = 0;
                select_sequence(2);
                return;
            }
            if (time_counter_144 % 8 == 0 && y_f0 <= 100.0)
                emit_fighter_effect(129, x_ec, static_cast<float>(stage_surface_height() - 20.0), static_cast<unsigned char>(facing_104), -1);
            if (field_190 != 0 && byte_194 > 0) {
                if (field_190 == 4) byte_194 = 0;
                if (++word_36c >= 7) {
                    word_36c = 0;
                    field_190 = 0;
                }
            }
            if (velocity_x_f4 < 5.0f) velocity_x_f4 = 5.0f;
            if (byte_194 <= 0) {
                select_sequence(2);
                return;
            }
        }
        if (sequence_index_13e == 2) {
            velocity_x_f4 -= D(0.2f);
            if (velocity_x_f4 < 0.0f) velocity_x_f4 = 0.0f;
        }
        if (sequence_index_13e <= 4 && sequence_index_13e >= 3) {
            SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 10.0)) * D(0.05f) + 1.0);
            if (emit_repeated(0, 3, 5)) RETIRE();
            if (advance_six(10) || time_counter_144 >= static_cast<int>(params_35c[3]) || byte_194 <= 0) {
                byte_194 = 0;
                select_sequence(5);
                return;
            }
            if (time_counter_144 % 8 == 0 && y_f0 <= 100.0)
                emit_fighter_effect(129, x_ec, static_cast<float>(stage_surface_height() - 20.0), static_cast<unsigned char>(facing_104), -1);
            if (field_190 != 0 && byte_194 > 0) {
                if (field_190 == 4) byte_194 = 0;
                if (++word_36c >= 7) {
                    word_36c = 0;
                    field_190 = 0;
                }
            }
            if (velocity_x_f4 < 5.0f) velocity_x_f4 = 5.0f;
        }
        if (sequence_index_13e == 5) {
            velocity_x_f4 -= D(0.2f);
            if (velocity_x_f4 < 0.0f) velocity_x_f4 = 0.0f;
        }
        if (x_ec > 1500.0f || x_ec < -300.0f) RETIRE();
        STEP();
        if (advance_frame()) --lifetime_34c;
        if (ENTRY(3)) --lifetime_34c;
        return;

    case 817:
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (static_cast<unsigned>(selector_random_roll(100)) <= 45) {
                float pkt[3];
                pkt[0] = RND(60) - 170.0;
                pkt[1] = RND(8) + 4.0;
                pkt[2] = 4;
                spawn_unparented(817, static_cast<float>(facing_104 * 170 + x_ec), static_cast<float>(y_f0 + 30.0), facing_104, 1, pkt, 3);
            }
            if (word_36c == 0) {
                if (!OWNER_ACTION_IS(545, 546)) RETIRE();
                if (owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0) RETIRE();
                if (owner_398->frame_index_140 >= 7 || owner_398->sequence_index_13e >= 1) {
                    word_36c = 1;
                    velocity_x_f4 = owner_398->velocity_x_f4;
                }
                x_ec = owner_398->x_ec;
                y_f0 = owner_398->y_f0;
            } else {
                if (!OWNER_ACTION_IS(545, 546)) RETIRE();
                if (owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0) RETIRE();
                if (velocity_x_f4 < 0.0f) velocity_x_f4 = 0.0f;
                velocity_x_f4 = static_cast<float>(velocity_x_f4 * D(0.98f));
                x_ec += facing_104 * velocity_x_f4;
                FADE(10);
                scale_y_120 *= D(0.92f);
                scale_x_11c += D(0.05f);
            }
            break;
        case 4:
            velocity_y_f8 -= D(0.2f);
            velocity_x_f4 *= D(0.98f);
            rotation_12c += field_378;
            field_378 *= D(0.95f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(5);
            STEP();
            break;
        }
        FRAME_EXIT();

    case 818:
        switch (sequence_index_13e) {
        case 0:
            advance_six(0);
            publish_bounds(static_cast<int>(scale_x_11c * -80.0), static_cast<int>(scale_y_120 * 80.0),
                           static_cast<int>(scale_x_11c * 80.0), static_cast<int>(scale_y_120 * -80.0), 0, 0, 0);
            FADE(8);
            if (color_a_113 <= 64) byte_194 = 0;
            scale_x_11c += params_35c[1];
            params_35c[1] = static_cast<float>(params_35c[1] - D(0.15f));
            if (params_35c[1] < 0.02f) params_35c[1] = 0.02f;
            scale_y_120 = scale_x_11c;
            break;
        case 1:
            FADE(10);
            rotation_12c += field_378;
            field_378 *= D(0.98f);
            scale_x_11c += D(0.1f);
            scale_y_120 *= D(0.85f);
            break;
        case 2:
            MOVE();
            params_35c[1] *= D(0.9f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(10);
            break;
        }
        STEP();
        FRAME_EXIT();

    case 820:
        skill_index_18c = 8;
        if (field_190 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
        case 1:
            if (word_36c == 0) {
                rotation_12c += 3.0;
                if (emit_repeated(0, 1, 3)) RETIRE();
                if (time_counter_144 % 3 == 0 && sequence_index_13e == 1) {
                    float pkt[3];
                    pkt[0] = rotation_x_124;
                    pkt[1] = rotation_y_128;
                    pkt[2] = 2;
                    SPAWN(820, 1, pkt, 3);
                }
                advance_six(2);
                if (field_190 != 0) {
                    if (field_190 == 4) byte_194 = 0;
                    if (++word_36e >= 4) {
                        field_190 = 0;
                        word_36e = 0;
                    }
                }
                if (byte_194 == 0 || time_counter_144 >= 39) {
                    word_36c = 1;
                    byte_194 = 0;
                }
                params_35c[1] = static_cast<float>(params_35c[1] - 1.0);
                if (params_35c[1] < -20.0f) params_35c[1] = -20.0f;
                MOVE();
            } else {
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                SCALE(scale_x_11c + D(0.1f));
                FADE(20);
            }
            break;
        case 2:
            SCALE(scale_x_11c + D(0.05f));
            break;
        }
        STEP();
        if (advance_frame()) --lifetime_34c;
        if (ENTRY(1)) RETIRE();
        if (ENTRY(2)) RETIRE();
        return;

    case 821:
        if (field_190 == 5) RETIRE();
        if (!OWNER_ACTION_IS(565, 566)) RETIRE();
        position_relative(150, 115);
        if (advance_frame()) --lifetime_34c;
        if (frame_timer_142 == 0 && frame_index_140 == 3) scale_x_11c = 6;
        return;

    case 822:
        switch (sequence_index_13e) {
        case 0:
            rotation_12c += field_378;
            field_378 *= D(0.98f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + D(0.005f));
            MOVE();
            velocity_y_f8 *= D(0.15f);
            params_35c[1] *= D(0.98f);
            FADE(6);
            break;
        case 1:
        case 2:
            if (!OWNER_ACTION_IS(550, 551)) RETIRE();
            if (owner_398->sequence_index_13e != 4 && owner_398->sequence_index_13e != 5 &&
                owner_398->sequence_index_13e != 9 && owner_398->sequence_index_13e != 10)
                RETIRE();
            x_ec = owner_398->x_ec;
            y_f0 = (owner_398->hit_stop_196 == 0) * owner_398->velocity_y_f8 + owner_398->y_f0;
            facing_104 = owner_398->facing_104;
            break;
        }
        STEP();
        FRAME_EXIT();

    case 823:
        if (field_190 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
        case 5:
            if (emit_repeated(0, 1, 5)) RETIRE();
            advance_six(4);
            if (OUTSIDE(1480.0f, -200.0, 1300.0f, -200.0)) RETIRE();
            if (time_counter_144 % 3 == 0) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = RND(60) * D(0.1f) + 5.0;
                pkt[2] = 3;
                SPAWN(823, 1, pkt, 3);
            }
            if (byte_194 <= 0) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 4;
                SPAWN(823, 1, pkt, 3);
                for (int n = 0; n < 6; ++n) {
                    pkt[0] = RND(360);
                    pkt[1] = RND(60) * D(0.1f) + 3.0;
                    pkt[2] = 1;
                    SPAWN(823, 1, pkt, 3);
                }
                RETIRE();
            }
            SCALE(lookup_orientation_cosine_quantized_abs(static_cast<float>(time_counter_144 * 6.0)) * D(0.2f) + D(0.8f));
            field_380 = static_cast<float>(field_380 + D(0.3f));
            if (field_380 >= 30.0) field_380 = 30.0f;
            field_37c = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 12.0)) * field_380);
            motion_004.set_components(static_cast<float>(field_37c + params_35c[0]), params_35c[1]);
            rotation_12c = params_35c[0] + field_37c;
            STEP();
            break;
        case 1:
            field_378 = static_cast<float>(field_378 * D(0.9f));
            if (field_378 <= 0.02f) field_378 = 0.02f;
            SCALE(field_378 + scale_x_11c);
            if (time_counter_144 >= 2) FADE_AGR(15);
            break;
        case 2:
            scale_x_11c += D(0.01f);
            scale_y_120 *= D(0.95f);
            FADE(20);
            break;
        case 3:
            MOVE();
            params_35c[1] *= D(0.9f);
            FADE(10);
            STEP();
            break;
        case 4:
            MOVE();
            params_35c[1] *= D(0.9f);
            FADE(10);
            STEP();
            break;
        }
        FRAME_EXIT();

    case 850:
        if (field_190 == 5) RETIRE();
        if (advance_frame()) --lifetime_34c;
        if (ENTRY(1)) --lifetime_34c;
        return;

    case 851:
        if (field_190 == 5) RETIRE();
        if (owner_398->action_id_13c != 601) RETIRE();
        FOLLOW_OWNER();
        if (owner_398->hit_stop_196 == 0) FRAME_EXIT();
        return;

    case 852:
        switch (sequence_index_13e) {
        case 0:
            SCALE(scale_x_11c + D(0.4f));
            if (time_counter_144 >= 5) {
                if (color_a_113 > 25) {
                    color_a_113 -= 25;
                    color_g_111 -= 25;
                    color_b_110 -= 25;
                } else
                    RETIRE();
            }
            break;
        case 1:
            rotation_12c += field_378;
            field_378 = static_cast<float>(field_378 * D(0.98f));
            if (field_378 <= D(0.1f)) field_378 = 0.1f;
            SCALE(field_37c + scale_x_11c);
            field_37c *= D(0.9f);
            FADE_GT(5);
            break;
        }
        FRAME_EXIT();

    case 853:
        if (field_190 == 5) RETIRE();
        if (sequence_index_13e == 1) {
            motion_004.set_components(params_35c[0], 100.0f);
            scale_x_11c += D(0.2f);
            scale_y_120 -= D(0.1f);
            if (scale_y_120 <= 0.0f) RETIRE();
            STEP();
        }
        if (sequence_index_13e == 3) {
            scale_x_11c += D(0.1f);
            scale_y_120 *= D(0.98f);
            if (time_counter_144 >= 5) FADE(10);
        }
        if (advance_frame()) --lifetime_34c;
        if (ENTRY(1)) --lifetime_34c;
        if (ENTRY(2)) --lifetime_34c;
        if (ENTRY(3)) --lifetime_34c;
        return;

    case 854:
        if (field_190 == 5) RETIRE();
        if (owner_398->action_id_13c != 604) RETIRE();
        FOLLOW_OWNER();
        if (owner_398->hit_stop_196 == 0) FRAME_EXIT();
        return;

    case 855:
        switch (sequence_index_13e) {
        case 0:
            SCALE(scale_x_11c + D(0.4f));
            if (time_counter_144 >= 15) {
                if (color_a_113 > 20) {
                    color_a_113 -= 20;
                    color_g_111 -= 20;
                    color_b_110 -= 20;
                } else
                    RETIRE();
            }
            break;
        case 1:
            rotation_12c += field_378;
            field_378 = static_cast<float>(field_378 * D(0.98f));
            if (field_378 <= D(0.1f)) field_378 = 0.1f;
            SCALE(field_37c + scale_x_11c);
            field_37c *= D(0.9f);
            FADE_GT(5);
            break;
        case 2:
            motion_004.set_components(params_35c[0], 6.0f);
            scale_x_11c += D(0.05f);
            scale_y_120 *= D(0.99f);
            if (time_counter_144 >= 10) FADE_GT(5);
            STEP();
            break;
        }
        FRAME_EXIT();

    case 856:
        switch (sequence_index_13e) {
        case 0:
            SCALE(scale_x_11c + D(0.2f));
            if (frame_index_140 >= 1) FADE(15);
            break;
        case 1:
            velocity_y_f8 -= D(0.2f);
            velocity_x_f4 *= D(0.98f);
            rotation_12c += field_378;
            field_378 *= D(0.95f);
            SCALE(scale_x_11c + D(0.001f));
            if (color_a_113 >= 5) {
                color_a_113 -= 5;
                STEP();
            } else
                RETIRE();
            break;
        case 2:
            { float s = scale_y_120; scale_y_120 = s + field_378; }
            field_378 *= D(0.95f);
            scale_x_11c *= D(0.9f);
            if (time_counter_144 >= 5) FADE(15);
            break;
        case 4:
            advance_six(0);
            SCALE(scale_x_11c + D(0.2f));
            FADE(10);
            break;
        case 5:
            if (owner_398->health_184 <= 0) RETIRE();
            if (time_counter_144 >= params_35c[1]) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 4;
                SPAWN(856, 1, pkt, 3);
                pkt[2] = 0;
                spawn_unparented(856, static_cast<float>(x_ec + 100.0 - RND(200)), static_cast<float>(RND(400) + y_f0), facing_104, 1, pkt, 3);
                RETIRE();
            }
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (sequence_index_13e == 0 && frame_timer_142 == 0 && frame_index_140 == 1) {
            for (int n = 0; n < 6; ++n) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = static_cast<float>(RND(50) * D(0.1f)) + 5.0;
                pkt[2] = 1;
                SPAWN(856, 1, pkt, 3);
            }
        }
        return;

    case 857:
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
            if (word_36c % 20 == 0 && sequence_index_13e < 2) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 3;
                spawn_unparented(857, static_cast<float>(facing_104 * 110 + x_ec), y_f0, facing_104, 1, pkt, 3);
            }
            ++word_36c;
            advance_six(0);
            advance_phase(0);
            if (field_190 != 0) {
                if (++word_36e >= 5) {
                    word_36e = 0;
                    byte_194 = 1;
                    field_190 = 0;
                }
            }
            if (sequence_index_13e <= 1) {
                float pkt[3];
                pkt[0] = RND(40) - 100.0;
                pkt[1] = RND(25) + 5.0;
                pkt[2] = 4;
                spawn_unparented(857, static_cast<float>(facing_104 * (RND(150) + 25.0) + x_ec), static_cast<float>(y_f0 + 50.0), facing_104, 1, pkt, 3);
                if (owner_398->action_id_13c == 607 && owner_398->frame_index_140 < 10) {
                    position_relative(50, 0);
                } else {
                    byte_194 = 0;
                    select_sequence(2);
                }
            }
            break;
        case 3:
            SCALE(scale_x_11c + D(0.2f));
            FADE(15);
            break;
        case 4:
            velocity_y_f8 -= D(0.4f);
            velocity_x_f4 *= D(0.99f);
            rotation_12c += field_378;
            field_378 *= D(0.98f);
            if (time_counter_144 >= 60) FADE(10);
            STEP();
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (ENTRY(3)) --lifetime_34c;
        return;

    case 858:
        switch (sequence_index_13e) {
        case 0:
            if (owner_398->action_id_13c != 608) RETIRE();
            if (owner_398->word_7d2 == 1) {
                next_sequence_block();
                return;
            }
            if (selector_random_roll(6) == 0) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = RND(30) * D(0.1f);
                pkt[2] = 10;
                spawn_unparented(858, static_cast<float>(x_ec + 75.0 - RND(150)), static_cast<float>(RND(100) + (y_f0 + 50.0)), facing_104, byte_358, pkt, 3);
            }
            params_35c[0] = static_cast<float>(field_37c + params_35c[0]);
            x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] * owner_398->facing_104 + owner_398->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * (params_35c[1] * D(0.15f)) + owner_398->y_f0;
            if (lookup_orientation_sine_quantized_abs(-params_35c[0]) > 0.0f) {
                facing_104 = owner_398->facing_104;
                byte_358 = -1;
            } else {
                facing_104 = -owner_398->facing_104;
                byte_358 = 1;
            }
            params_35c[1] = static_cast<float>(lookup_orientation_sine_quantized_abs(field_378) * 300.0);
            field_378 = static_cast<float>(field_378 + 1.5);
            if (field_378 > 90.0f) field_378 = 90.0f;
            break;
        case 1:
        case 2:
            if (owner_398->action_id_13c != 608) RETIRE();
            if (owner_398->word_7d2 == 2) {
                if (lookup_orientation_cosine_quantized_abs(-params_35c[0]) > 0.0f)
                    facing_104 = -owner_398->facing_104;
                else
                    facing_104 = owner_398->facing_104;
                select_sequence(3);
                return;
            }
            params_35c[0] += field_37c;
            field_37c *= D(0.8f);
            x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] * owner_398->facing_104 + owner_398->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * (params_35c[1] * D(0.15f)) + owner_398->y_f0;
            if (lookup_orientation_sine_quantized_abs(-params_35c[0]) > 0.0f) {
                facing_104 = owner_398->facing_104;
                byte_358 = -1;
            } else {
                facing_104 = -owner_398->facing_104;
                byte_358 = 1;
            }
            params_35c[1] = static_cast<float>(lookup_orientation_sine_quantized_abs(field_378) * 300.0);
            field_378 = static_cast<float>(field_378 + 1.5);
            if (field_378 > 90.0f) field_378 = 90.0f;
            break;
        case 3:
            if (owner_398->action_id_13c != 608) RETIRE();
            params_35c[1] = static_cast<float>(params_35c[1] - field_380);
            if (params_35c[1] < 0.0f) {
                field_380 *= D(0.9f);
                if (word_374 == 0) {
                    byte_358 = -byte_358;
                    word_374 = 1;
                    if (params_35c[3] == 0.0f) {
                        owner_398->dispatch_character_wave_handle(57);
                        owner_398->dispatch_indexed_event_member(7);
                    }
                    emit_fighter_effect(7, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1);
                    if (owner_ref->field_52c == 1 && owner_398->word_526 == 0)
                        forward_hit_quantity(1875, 900, 1, 1);
                    else
                        forward_hit_quantity(1500, 900, 1, 1);
                    target_170->hit_stop_196 = 60;
                    target_170->field_1a4 = 0.0f;
                    target_170->field_1a8 = 0.0f;
                    target_170->on_hit(72);
                    float pkt[3];
                    pkt[0] = params_35c[0];
                    pkt[1] = 0.5f;
                    pkt[2] = 6;
                    spawn_unparented(858, x_ec, static_cast<float>(y_f0 + 50.0), owner_398->facing_104, byte_358, pkt, 3);
                    pkt[1] = 0.75f;
                    pkt[2] = 7;
                    spawn_unparented(858, x_ec, static_cast<float>(y_f0 + 50.0), owner_398->facing_104, byte_358, pkt, 3);
                    for (int n = 0; n < 6; ++n) {
                        pkt[0] = -RND(120) - 30.0;
                        pkt[1] = RND(17) + 3.0;
                        pkt[2] = 5;
                        spawn_unparented(858, x_ec, static_cast<float>(y_f0 + 50.0), facing_104, byte_358, pkt, 3);
                    }
                }
            }
            x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] * owner_398->facing_104 + owner_398->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * (params_35c[1] * D(0.15f)) + owner_398->y_f0;
            if (lookup_orientation_sine_quantized_abs(-params_35c[0]) > 0.0f) {
                if (params_35c[1] > 0.0f)
                    byte_358 = -1;
                else
                    byte_358 = 1;
            } else {
                if (params_35c[1] > 0.0f)
                    byte_358 = 1;
                else
                    byte_358 = -1;
            }
            break;
        case 4:
            FADE(10);
            break;
        case 5:
            rotation_12c += field_378;
            rotation_x_124 += field_37c;
            rotation_y_128 += field_380;
            field_378 *= D(0.95f);
            field_37c *= D(0.95f);
            field_380 *= D(0.95f);
            FADE(5);
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.97f));
            MOVE();
            field_384 = static_cast<float>(field_384 - D(0.1f));
            velocity_y_f8 = static_cast<float>(field_384 + velocity_y_f8);
            if (velocity_y_f8 < -3.0f) velocity_y_f8 = -3.0f;
            STEP();
            break;
        case 6:
            if (word_36c == 0) {
                SCALE(params_35c[1] + scale_x_11c);
                params_35c[1] = static_cast<float>(params_35c[1] - D(0.05f));
                if (params_35c[1] < 0.0f) params_35c[1] = 0.0f;
                if (owner_398->action_id_13c != 608) RETIRE();
                if (owner_398->sequence_index_13e == 4) word_36c = 1;
            } else {
                scale_x_11c += D(0.1f);
                scale_y_120 += D(0.1f);
                FADE(10);
            }
            break;
        case 7:
            SCALE(params_35c[1] + scale_x_11c);
            params_35c[1] = static_cast<float>(params_35c[1] - D(0.025f));
            if (params_35c[1] < 0.0f) params_35c[1] = 0.0f;
            FADE(10);
            break;
        case 8:
            scale_y_120 *= D(0.97f);
            scale_x_11c += params_35c[1];
            params_35c[1] *= D(0.95f);
            FADE(8);
            break;
        case 9:
            SCALE(params_35c[1] + scale_x_11c);
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.95f));
            if (params_35c[1] < 0.02f) params_35c[1] = 0.02f;
            FADE(5);
            break;
        case 10:
            SCALE(scale_x_11c * D(0.995f));
            FADE(5);
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.97f));
            MOVE();
            field_384 = static_cast<float>(field_384 - D(0.1f));
            velocity_y_f8 = static_cast<float>(field_384 + velocity_y_f8);
            if (velocity_y_f8 < -3.0f) velocity_y_f8 = -3.0f;
            STEP();
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (ENTRY(3)) --lifetime_34c;
        return;

    case 862:
        skill_index_18c = 1;
        if (field_190 == 5) RETIRE();
        if (sequence_index_13e == 0 && !OWNER_ACTION_IS(520, 521)) RETIRE();
        if (sequence_index_13e == 1 && owner_398->action_id_13c != 612) RETIRE();
        if (sequence_index_13e == 2) {
            SCALE(scale_x_11c + D(0.02f));
            field_378 = static_cast<float>(field_378 * D(0.99f));
            rotation_12c = field_378;
            params_35c[1] *= D(0.98f);
            field_37c += D(0.05f);
            MOVE();
            velocity_y_f8 = static_cast<float>(velocity_y_f8 * D(0.15f));
            velocity_y_f8 += field_37c;
            FADE(5);
            STEP();
        }
        if (advance_frame()) --lifetime_34c;
        if (ENTRY(1)) --lifetime_34c;
        if (ENTRY(2)) --lifetime_34c;
        return;

    case 899:
        target_170 = owner_398->target_170;
        if (sequence_index_13e != 1 && sequence_index_13e != 4 && sequence_index_13e != 6 && sequence_index_13e != 7 &&
            OWNER_ACTION_IS(602, 605)) {
            health_184 = 0;
            owner_398->command_8d2 = 0;
            select_sequence(6);
            word_36c = 0;
            word_360 = 1;
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            color_a_113 = owner_398->color_a_113;
            skill_index_18c = -1;
            owner_398->byte_8d1 = 0;
            facing_104 = owner_398->facing_104;
            if (owner_398->action_id_13c == 720 &&
                (owner_398->sequence_index_13e == 1 || owner_398->sequence_index_13e == 2)) {
                velocity_x_f4 += 1.5;
                velocity_y_f8 = 0.0f;
                if (x_ec > 1380.0f || x_ec < -100.0) velocity_x_f4 = 0.0f;
            } else if (owner_398->word_8d4 == 0) {
                if (facing_104 == 1) velocity_x_f4 = (owner_398->x_ec - 100.0 - x_ec) * D(0.025f);
                if (facing_104 == -1) velocity_x_f4 = (owner_398->x_ec + 100.0 - x_ec) * D(-0.025f);
                velocity_y_f8 = (owner_398->y_f0 + 200.0 - y_f0) * D(0.025f);
            } else {
                if (facing_104 == 1) velocity_x_f4 = (target_170->x_ec - 100.0 - x_ec) * D(0.05f);
                if (facing_104 == -1) velocity_x_f4 = (target_170->x_ec + 100.0 - x_ec) * D(-0.05f);
                velocity_y_f8 = (target_170->y_f0 + 200.0 - y_f0) * D(0.05f);
            }
            word_36c += 2;
            if (word_36c >= 360) word_36c -= 360;
            SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(word_36c)) * D(0.2f) + 1.0);
            if (word_36c % 10 == 0) TRAIL();
            if (owner_398->command_8d2 == 1) {
                health_184 = 0;
                owner_398->command_8d2 = 0;
                select_sequence(2);
                word_36c = 0;
                owner_398->dispatch_character_wave_handle(1);
                return;
            }
            if (owner_398->command_8d2 == 2) {
                health_184 = 0;
                field_190 = 0;
                byte_358 = 1;
                byte_194 = 1;
                AIM_AT_TARGET();
                params_35c[1] = 40.0f;
                owner_398->command_8d2 = 0;
                select_sequence(3);
                skill_index_18c = -1;
                word_36c = 0;
                owner_398->dispatch_character_wave_handle(2);
                return;
            }
            if (owner_398->command_8d2 == 3) {
                health_184 = 0;
                owner_398->command_8d2 = 0;
                select_sequence(5);
                word_36c = 0;
                owner_398->dispatch_character_wave_handle(1);
                return;
            }
            if (owner_398->command_8d2 == 4) {
                health_184 = 0;
                owner_398->command_8d2 = 0;
                byte_358 = 1;
                byte_194 = 1;
                field_190 = 0;
                word_36c = 0;
                AIM_AT_TARGET();
                params_35c[1] = 30.0f;
                select_sequence(8);
                skill_index_18c = 3;
                word_36c = 0;
                owner_398->dispatch_character_wave_handle(2);
                return;
            }
            if (owner_398->command_8d2 == 7) {
                health_184 = 0;
                owner_398->command_8d2 = 0;
                byte_358 = 1;
                word_36c = 1;
                byte_194 = 1;
                field_190 = 0;
                AIM_AT_TARGET();
                params_35c[1] = 40.0f;
                select_sequence(8);
                skill_index_18c = 3;
                word_36c = 0;
                owner_398->dispatch_character_wave_handle(2);
                return;
            }
            if (owner_398->command_8d2 == 5) {
                health_184 = 0;
                owner_398->command_8d2 = 0;
                select_sequence(9);
                word_36c = 0;
                owner_398->dispatch_character_wave_handle(1);
                return;
            }
            if (owner_398->command_8d2 == 6) {
                health_184 = 0;
                owner_398->command_8d2 = 0;
                select_sequence(10);
                word_36c = 0;
                field_378 = 0.0f;
                owner_398->dispatch_character_wave_handle(1);
                word_374 = 0;
                return;
            }
            if (owner_398->command_8d2 == 8) {
                health_184 = 0;
                owner_398->command_8d2 = 0;
                select_sequence(10);
                word_36c = 0;
                field_378 = 0.0f;
                owner_398->dispatch_character_wave_handle(1);
                word_374 = 1;
                return;
            }
            if (owner_398->command_8d2 == 10) {
                select_sequence(11);
                word_36c = 0;
                return;
            }
            break;
        case 1:
            FADE(13);
            SCALE(scale_x_11c * D(0.94f));
            velocity_y_f8 -= D(0.1f);
            break;
        case 2:
            owner_398->command_8d2 = 0;
            owner_398->byte_8d1 = 1;
            velocity_x_f4 *= 0.5;
            velocity_y_f8 *= 0.5;
            if (time_counter_144 >= 10 && time_counter_144 % 5 == 0 && word_36c <= 10) {
                owner_398->dispatch_character_wave_handle(0);
                float pkt[4];
                pkt[0] = static_cast<float>(word_36c * 20);
                pkt[1] = 0;
                pkt[2] = 1;
                pkt[3] = 15;
                ORBIT_SPAWN();
                pkt[0] = word_36c * 20 + 180.0;
                ORBIT_SPAWN();
                ++word_36c;
            }
            if ((owner_398->action_id_13c > 49 && owner_398->action_id_13c < 150) || time_counter_144 >= 90) {
                owner_398->byte_8d1 = 0;
                select_sequence(0);
                word_36c = 0;
                return;
            }
            break;
        case 3:
            owner_398->command_8d2 = 0;
            advance_six(0);
            if (health_184 <= -1) {
                byte_194 = 0;
                PHANTOM_RESET();
                return;
            }
            if (time_counter_144 >= 14 || x_ec > 1380.0f || x_ec < -100.0 || owner_398->is_in_hitstun()) {
                byte_194 = 0;
                PHANTOM_RESET();
                return;
            }
            {
                float pkt[3];
                pkt[0] = params_35c[1];
                pkt[1] = 0;
                pkt[2] = 4;
                SPAWN(899, 1, pkt, 3);
            }
            MOVE();
            break;
        case 4:
            FADE(20);
            rotation_12c += 15.0;
            SCALE(scale_x_11c + D(0.05f));
            break;
        case 5:
            owner_398->command_8d2 = 0;
            owner_398->byte_8d1 = 1;
            velocity_x_f4 *= 0.5;
            velocity_y_f8 *= 0.5;
            if (time_counter_144 >= 5 && time_counter_144 % 5 == 0 && word_36c <= 10) {
                owner_398->dispatch_character_wave_handle(0);
                float pkt[4];
                pkt[0] = static_cast<float>(word_36c * 25);
                pkt[1] = 0;
                pkt[2] = 1;
                pkt[3] = 8;
                ORBIT_SPAWN();
                pkt[0] = word_36c * 25 + 180.0;
                ORBIT_SPAWN();
                ++word_36c;
            }
            if ((owner_398->action_id_13c > 49 && owner_398->action_id_13c < 150) || time_counter_144 >= 90) {
                owner_398->byte_8d1 = 0;
                select_sequence(0);
                word_36c = 0;
                return;
            }
            break;
        case 6:
            owner_398->command_8d2 = 0;
            owner_398->byte_8d1 = 1;
            byte_358 = 1;
            if (!OWNER_ACTION_IS(602, 605)) {
                owner_398->byte_8d1 = 0;
                field_114 = 0;
                select_sequence(0);
                byte_358 = -1;
                word_36c = 0;
                return;
            }
            if (owner_398->word_8d6 > 0) {
                byte_358 = -1;
                color_a_113 = 128;
                select_sequence(7);
                return;
            }
            facing_104 = owner_398->facing_104;
            if (facing_104 == 1) velocity_x_f4 = (owner_398->x_ec - x_ec) * D(0.1f);
            if (facing_104 == -1) velocity_x_f4 = (owner_398->x_ec - x_ec) * D(-0.1f);
            velocity_y_f8 = (owner_398->y_f0 + 100.0 - y_f0) * D(0.1f);
            break;
        case 7:
            owner_398->command_8d2 = 0;
            owner_398->byte_8d1 = 1;
            if (owner_398->word_8d6 > 0) {
                field_114 = 1;
                apply_delayed_owner_pose(10);
                return;
            }
            owner_398->byte_8d1 = 0;
            word_360 = 0;
            field_114 = 0;
            color_a_113 = 255;
            select_sequence(0);
            word_36c = 0;
            return;
        case 8:
            owner_398->command_8d2 = 0;
            advance_six(0);
            if (field_190 == 1) owner_398->word_8d4 = (owner_398->level_6a7 + 6) * 30;
            if (word_36c == 0) {
                if (time_counter_144 < 14 && !(x_ec > 1380.0f) && !(x_ec < -100.0) && health_184 > -1 &&
                    !owner_398->is_in_hitstun()) {
                    PHANTOM_DASH_TRAIL();
                } else {
                    params_35c[1] = static_cast<float>(params_35c[1] - 4.0);
                    if (params_35c[1] <= 0.0f) {
                        PHANTOM_STOP();
                        return;
                    }
                }
            }
            if (word_36c == 1) {
                if (time_counter_144 < 14 && !(x_ec > 1380.0f) && !(x_ec < -100.0) &&
                    health_184 > -1 - owner_398->level_6a7 * 150 && !owner_398->is_in_hitstun()) {
                    PHANTOM_DASH_TRAIL();
                } else {
                    params_35c[1] = static_cast<float>(params_35c[1] - 4.0);
                    if (params_35c[1] <= 0.0f) {
                        PHANTOM_STOP();
                        return;
                    }
                }
            }
            MOVE();
            break;
        case 9:
            owner_398->command_8d2 = 0;
            owner_398->byte_8d1 = 1;
            velocity_x_f4 *= 0.5;
            velocity_y_f8 *= 0.5;
            if (time_counter_144 >= 10) {
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                if (word_36c <= 4) {
                    if (time_counter_144 % 7 == 0) {
                        float pkt[3];
                        pkt[0] = static_cast<float>(word_36c * 20);
                        pkt[1] = static_cast<float>(owner_398->level_6ab * D(0.05f) + D(0.4f));
                        pkt[2] = 0;
                        SPAWN(818, 1, pkt, 3);
                        ++word_36c;
                    }
                    if (time_counter_144 % 10 == 0) {
                        float pkt[3];
                        pkt[0] = RND(360);
                        pkt[1] = 0;
                        pkt[2] = 1;
                        SPAWN(818, 1, pkt, 3);
                    }
                    if (time_counter_144 % 2 == 0) {
                        float pkt[3];
                        pkt[0] = RND(360);
                        pkt[1] = RND(60) * D(0.1f) + 10.0;
                        pkt[2] = 2;
                        SPAWN(818, 1, pkt, 3);
                    }
                }
            }
            if ((owner_398->action_id_13c > 49 && owner_398->action_id_13c < 150) || time_counter_144 >= 120) {
                owner_398->byte_8d1 = 0;
                select_sequence(0);
                word_36c = 0;
                return;
            }
            break;
        case 10:
            owner_398->command_8d2 = 0;
            owner_398->byte_8d1 = 1;
            velocity_x_f4 *= 0.5;
            velocity_y_f8 *= 0.5;
            if (time_counter_144 >= 5) {
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                int limit;
                if (owner_398->level_6af <= 3) limit = 3;
                if (owner_398->level_6af <= 1) limit = 2;
                if (owner_398->level_6af >= 4) limit = 4;
                if (word_36c <= limit && time_counter_144 % 7 == 0) {
                    float pkt[3];
                    pkt[0] = word_374 == 0 ? static_cast<float>(30.0 - field_378)
                                           : static_cast<float>(static_cast<float>(30.0 - limit * 10.0) + field_378);
                    pkt[1] = 15;
                    pkt[2] = 5;
                    if (owner_398->level_6af >= 3) pkt[2] = 0;
                    SPAWN(823, 1, pkt, 3);
                    ++word_36c;
                    field_378 += 10.0;
                    owner_398->dispatch_character_wave_handle(0);
                }
            }
            if ((owner_398->action_id_13c > 49 && owner_398->action_id_13c < 150) || time_counter_144 >= 150) {
                owner_398->byte_8d1 = 0;
                select_sequence(0);
                word_36c = 0;
                return;
            }
            break;
        case 11:
            skill_index_18c = -1;
            owner_398->byte_8d1 = 0;
            facing_104 = -1;
            velocity_x_f4 = ((640.0 - x_ec) / 30.0) * -1.0;
            velocity_y_f8 = (350.0 - y_f0) / 30.0;
            CLAMP_VELOCITY();
            word_36c += 2;
            if (word_36c >= 360) word_36c -= 360;
            SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(word_36c)) * D(0.2f) + 1.0);
            if (word_36c % 10 == 0) TRAIL();
            if (owner_398->action_id_13c != 740) {
                owner_398->command_8d2 = 0;
                select_sequence(0);
                return;
            }
            if (owner_398->sequence_index_13e == 2) {
                next_sequence_block();
                return;
            }
            break;
        case 12:
            word_36c += 2;
            if (word_36c >= 360) word_36c -= 360;
            SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(word_36c)) * D(0.2f) + 1.0);
            if (word_36c % 10 == 0) TRAIL();
            if (owner_398->action_id_13c != 740) {
                owner_398->command_8d2 = 0;
                select_sequence(0);
                return;
            }
            velocity_x_f4 = facing_104 * ((owner_398->x_ec - x_ec) / 30.0);
            velocity_y_f8 = (owner_398->y_f0 - y_f0) / 30.0;
            CLAMP_VELOCITY();
            {
                // Neither switch assigns these for unsupported identifiers.
                int ring_period;
                float ring_shot_count;
                switch (g_match_identifier) {
                case 3:
                    ring_period = 90;
                    ring_shot_count = 20;
                    break;
                case 2:
                    ring_period = 90;
                    ring_shot_count = 16;
                    break;
                case 1:
                    ring_period = 120;
                    ring_shot_count = 12;
                    break;
                case 0:
                    ring_period = 150;
                    ring_shot_count = 8;
                    break;
                }
                if (time_counter_144 % ring_period == 0) {
                    float pkt[3];
                    float n = 0;
                    if (0.0 < ring_shot_count) do {
                        pkt[0] = n * 360.0 / ring_shot_count;
                        pkt[1] = RND(15) * D(0.1f) + 3.0;
                        pkt[2] = 3;
                        SPAWN(930, 1, pkt, 3);
                        n += 1.0;
                    } while (n < ring_shot_count);
                    pkt[2] = 7;
                    SPAWN(930, 1, pkt, 3);
                    owner_398->dispatch_character_wave_handle(1);
                }
                int slash_period;
                switch (g_match_identifier) {
                case 3:
                    slash_period = 120;
                    break;
                case 2:
                    slash_period = 120;
                    break;
                case 1:
                    slash_period = 120;
                    break;
                case 0:
                    slash_period = 180;
                    break;
                }
                if (time_counter_144 % slash_period == 0) {
                    float pkt[3];
                    pkt[0] = RND(80) - 40.0;
                    pkt[1] = 0;
                    pkt[2] = 0;
                    spawn_unparented(930, target_170->x_ec, static_cast<float>(target_170->y_f0 + 100.0), facing_104, 1, pkt, 3);
                    owner_398->dispatch_character_wave_handle(50);
                }
            }
            break;
        }
        STEP();
        FRAME_EXIT();

    case 848:
        switch (sequence_index_13e) {
        case 0:
            if (owner_398->action_id_13c != 302) RETIRE();
            position_relative(0, 0);
            break;
        case 1:
            if (owner_398->action_id_13c == 304)
                position_relative(0, 0);
            else
                RETIRE();
            break;
        }
        if (owner_398->hit_stop_196 == 0 && advance_frame()) RETIRE();
        if (frame_timer_142 == 0 && frame_index_140 == 0) --lifetime_34c;
        return;

    case 900:
        switch (sequence_index_13e) {
        case 0:
            scale_x_11c += D(0.01f);
            if (word_36c == 0) {
                if (owner_398->health_184 <= 0) {
                    word_36c = 2;
                    return;
                }
                scale_y_120 = static_cast<float>(scale_y_120 + D(0.1f));
                if (scale_y_120 >= 1.0f) {
                    word_36c = 1;
                    scale_y_120 = 1.0f;
                    byte_194 = 1;
                }
            }
            if (word_36c == 1) {
                if (owner_398->health_184 <= 0 || time_counter_144 >= 90) {
                    word_36c = 2;
                    return;
                }
                publish_bounds(0, 10, static_cast<int>(scale_x_11c * 330.0), -10, static_cast<int>(params_35c[0]), 0, 0);
                advance_six(0);
                advance_phase(0);
                if (field_190 != 0) {
                    if (++word_36e >= 10) {
                        word_36e = 0;
                        byte_194 = 1;
                        field_190 = 0;
                    }
                }
                if (word_370 == 0 && owner_398->action_id_13c == 710 && owner_398->word_7d0 == 1) {
                    word_370 = 1;
                    float x = static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * (scale_x_11c * 300.0) * facing_104 + x_ec);
                    float y = static_cast<float>(scale_x_11c * 300.0 * lookup_orientation_sine_quantized_abs(-params_35c[0]) + y_f0);
                    float pkt[3];
                    pkt[0] = -atan2_degrees(static_cast<float>(target_170->y_f0 + 100.0 - y),
                                            static_cast<float>(facing_104 * (target_170->x_ec - x)));
                    pkt[1] = 2;
                    pkt[2] = 1;
                    spawn_unparented(900, x, y, facing_104, 1, pkt, 3);
                    pkt[1] = 0.5f;
                    pkt[2] = 4;
                    spawn_unparented(900, x, y, facing_104, 1, pkt, 3);
                    pkt[1] = 0.75f;
                    pkt[2] = 4;
                    spawn_unparented(900, x, y, facing_104, 1, pkt, 3);
                    if (g_match_identifier != 0) {
                        field_37c = RND(9);
                        float count = (g_match_identifier == 1) ? 10.0f : 18.0f;
                        float n = 0;
                        if (0.0 < count) {
                            do {
                                pkt[0] = static_cast<float>(n * (360.0 / count) + field_37c);
                                pkt[1] = 5;
                                pkt[2] = 2;
                                spawn_unparented(900, x, y, facing_104, 1, pkt, 3);
                                n += 1.0;
                            } while (n < count);
                        }
                        pkt[2] = 3;
                        spawn_unparented(900, x, y, facing_104, 1, pkt, 3);
                    }
                }
            }
            if (word_36c == 2) {
                byte_194 = 0;
                scale_y_120 *= D(0.98f);
                FADE(15);
            }
            break;
        case 1:
            scale_x_11c += D(0.1f);
            if (word_36c == 0) {
                if (owner_398->health_184 <= 0) {
                    word_36c = 2;
                    return;
                }
                scale_y_120 = static_cast<float>(scale_y_120 + D(0.2f));
                if (scale_y_120 >= 1.0f) {
                    word_36c = 1;
                    scale_y_120 = 1.0f;
                    byte_194 = 1;
                }
            }
            if (word_36c == 1) {
                if (owner_398->health_184 <= 0 || time_counter_144 >= 90) {
                    word_36c = 2;
                    return;
                }
                publish_bounds(0, 10, static_cast<int>(scale_x_11c * 330.0), -10, static_cast<int>(params_35c[0]), 0, 0);
                advance_six(0);
                advance_phase(0);
                if (field_190 != 0) {
                    word_36c = 2;
                    byte_194 = 0;
                }
            }
            if (word_36c == 2) {
                byte_194 = 0;
                scale_y_120 *= D(0.99f);
                FADE(5);
            }
            MOVE();
            STEP();
            break;
        case 2:
            if (frame_index_140 == 0) {
                if (owner_398->health_184 <= 0) {
                    next_sequence_frame();
                    byte_194 = 0;
                }
                params_35c[1] += D(0.01f);
                if (field_190 != 0) {
                    next_sequence_frame();
                    byte_194 = 0;
                }
                if (OUTSIDE(1380.0f, -100.0, 1200.0f, -120.0)) RETIRE();
                MOVE();
                STEP();
            } else {
                SCALE(scale_x_11c - D(0.01f));
                FADE_AGR(15);
            }
            break;
        case 3:
            SCALE(scale_x_11c * D(0.95f));
            FADE_AGR(15);
            break;
        case 4:
            scale_x_11c += params_35c[1];
            params_35c[1] *= D(0.95f);
            scale_y_120 = scale_x_11c;
            FADE_AGR(10);
            break;
        case 5:
            MOVE();
            params_35c[1] = static_cast<float>(params_35c[1] - 0.5);
            if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8 * 0.25;
            rotation_12c = field_37c + rotation_12c;
            SCALE(scale_x_11c + D(0.02f));
            if (time_counter_144 >= 0) FADE_GT(5);
            break;
        }
        FRAME_EXIT();

    case 901:
        switch (sequence_index_13e) {
        case 0:
            SCALE(scale_x_11c + D(0.35f));
            FADE(15);
            break;
        case 1:
            velocity_y_f8 -= D(0.2f);
            velocity_x_f4 *= D(0.98f);
            rotation_12c += field_378;
            field_378 *= D(0.95f);
            SCALE(scale_x_11c + D(0.001f));
            FADE(5);
            STEP();
            break;
        case 2:
            MOVE();
            STEP();
            scale_x_11c += D(0.1f);
            scale_y_120 *= D(0.98f);
            if (time_counter_144 >= 10) FADE(20);
            break;
        case 3:
        case 4:
            SCALE(params_35c[1] + scale_x_11c);
            params_35c[1] *= D(0.95f);
            advance_six(0);
            FADE(10);
            break;
        case 5:
            RADIAL_BURST(3, 0);
            break;
        case 6:
            if (owner_398->health_184 <= 0) RETIRE();
            if (time_counter_144 % word_36e == 0 && word_36c < word_370) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = 20;
                pkt[2] = 5;
                SPAWN(901, 1, pkt, 3);
                ++word_36c;
                if (word_36c >= word_370) RETIRE();
            }
            turn_heading(0.0f, 360.0f, 100.0f);
            MOVE();
            STEP();
            break;
        case 7:
            if (frame_index_140 == 0) {
                if (owner_398->health_184 <= 0) {
                    next_sequence_frame();
                    byte_194 = 0;
                }
                params_35c[1] = static_cast<float>(params_35c[1] * D(0.98f));
                if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
                if (field_190 != 0) {
                    next_sequence_frame();
                    byte_194 = 0;
                }
                if (OUTSIDE(1380.0f, -100.0, 1200.0f, -120.0)) RETIRE();
                MOVE();
                STEP();
            } else {
                SCALE(scale_x_11c - D(0.01f));
                FADE_AGR(15);
            }
            break;
        case 8:
            RADIAL_BURST(4, 1);
            break;
        }
        FRAME_EXIT();

    case 902:
        switch (sequence_index_13e) {
        case 0:
            SCALE(scale_x_11c + D(0.2f));
            if (frame_index_140 >= 1) FADE(15);
            break;
        case 1:
            velocity_y_f8 -= D(0.1f);
            velocity_x_f4 *= D(0.98f);
            rotation_12c += field_378;
            field_378 *= D(0.98f);
            SCALE(scale_x_11c + D(0.001f));
            if (time_counter_144 >= 120 || byte_194 <= 0) FADE(5);
            STEP();
            break;
        case 2:
            { float s = scale_y_120; scale_y_120 = s + field_378; }
            field_378 *= D(0.95f);
            scale_x_11c *= D(0.98f);
            if (time_counter_144 >= 5) FADE(5);
            break;
        case 3:
            scale_x_11c += params_35c[1];
            params_35c[1] *= D(0.95f);
            scale_y_120 *= D(0.99f);
            if (time_counter_144 >= 10) FADE(10);
            break;
        case 4:
            advance_six(0);
            SCALE(scale_x_11c + D(0.2f));
            FADE(10);
            break;
        case 5:
            if (owner_398->health_184 <= 0) RETIRE();
            if (time_counter_144 % 4 == 0) {
                float pkt[3];
                pkt[0] = 10.0 - RND(45);
                pkt[1] = 0;
                pkt[2] = 2;
                field_378 = static_cast<float>(y_f0 + 20.0 - RND(40));
                spawn_unparented(902, static_cast<float>(RND(100) + x_ec - 50.0), field_378, facing_104,
                                 static_cast<signed char>(2 * (field_378 <= y_f0) - 1), pkt, 3);
            }
            if (time_counter_144 % 5 == 0) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 4;
                SPAWN(902, 1, pkt, 3);
                pkt[2] = 0;
                spawn_unparented(902, static_cast<float>(x_ec + 100.0 - RND(200)), static_cast<float>(RND(200) + y_f0), facing_104, 1, pkt, 3);
            }
            if (time_counter_144 % 10 == 0) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = RND(15) * D(0.01f) + D(0.2f);
                pkt[2] = 3;
                spawn_unparented(902, static_cast<float>(x_ec + 100.0 - RND(200)), y_f0, facing_104, 1, pkt, 3);
            }
            MOVE();
            STEP();
            if (x_ec < -100.0 || x_ec > 1380.0f) RETIRE();
            break;
        case 6:
        case 7:
        case 8:
            if (word_36c % 20 == 0 && (sequence_index_13e == 6 || sequence_index_13e == 7)) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 9;
                spawn_unparented(902, static_cast<float>(facing_104 * 110 + x_ec), y_f0, facing_104, 1, pkt, 3);
            }
            ++word_36c;
            advance_six(0);
            advance_phase(0);
            if (field_190 != 0) {
                if (++word_36e >= 15) {
                    word_36e = 0;
                    byte_194 = 1;
                    field_190 = 0;
                }
            }
            if (sequence_index_13e == 7) {
                if (time_counter_144 % 5 == 0) {
                    float pkt[3];
                    pkt[0] = RND(20) - 90.0;
                    pkt[1] = RND(15) + 20.0;
                    pkt[2] = 10;
                    spawn_unparented(902, static_cast<float>(facing_104 * (RND(150) + 25.0) + x_ec), static_cast<float>(y_f0 + 50.0), facing_104, 1, pkt, 3);
                }
                if (time_counter_144 >= params_35c[1] || owner_398->health_184 <= 0) {
                    byte_194 = 0;
                    next_sequence_block();
                    return;
                }
            }
            break;
        case 9:
            SCALE(scale_x_11c + D(0.2f));
            FADE(15);
            break;
        case 10:
            velocity_y_f8 = static_cast<float>(velocity_y_f8 - D(0.4f));
            if (velocity_y_f8 < -3.0f) velocity_y_f8 = -3.0f;
            velocity_x_f4 *= D(0.99f);
            if (field_378 > 0.0f && field_378 < 0.5f) field_378 = 0.5f;
            if (field_378 < 0.0f && field_378 > -0.5f) field_378 = -0.5f;
            rotation_12c += field_378;
            field_378 *= D(0.98f);
            if (time_counter_144 >= 300 || byte_194 <= 0 || owner_398->health_184 <= 0) {
                byte_194 = 0;
                FADE(5);
            }
            STEP();
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (ENTRY(9)) RETIRE();
        if (sequence_index_13e == 0 && frame_timer_142 == 0 && frame_index_140 == 1) {
            for (int n = 0; n < 3; ++n) {
                float pkt[3];
                pkt[0] = -RND(90) - 45.0;
                pkt[1] = static_cast<float>(RND(70) * D(0.1f)) + 10.0;
                pkt[2] = 1;
                SPAWN(902, 1, pkt, 3);
            }
        }
        return;

    case 930:
        switch (sequence_index_13e) {
        case 0:
            if (word_36c == 0) {
                if (owner_398->health_184 <= 0) {
                    word_36c = 1;
                    return;
                }
                scale_x_11c += D(0.2f);
                scale_y_120 += D(0.005f);
                if (time_counter_144 >= 60) {
                    float pkt[3];
                    pkt[0] = rotation_12c;
                    pkt[1] = 0;
                    pkt[2] = 6;
                    SPAWN(930, 1, pkt, 3);
                    owner_398->dispatch_character_wave_handle(51);
                    scale_y_120 = 3.0f;
                    byte_194 = 1;
                    next_sequence_block();
                    return;
                }
            } else {
                scale_y_120 *= D(0.99f);
                FADE(15);
            }
            break;
        case 1:
            velocity_y_f8 *= D(0.9f);
            velocity_x_f4 *= D(0.98f);
            if (time_counter_144 < 10 && owner_398->health_184 > 0) {
                owner_398->slash_active_8e8 = 1;
                owner_398->slash_x_8dc = x_ec;
                owner_398->slash_y_8e0 = y_f0;
                owner_398->slash_angle_8e4 = rotation_12c;
            } else {
                owner_398->slash_active_8e8 = 0;
                FADE(15);
            }
            break;
        case 2:
            if (frame_index_140 == 0) {
                if (time_counter_144 >= 300 || byte_194 <= 0 || owner_398->health_184 <= 0) {
                    next_sequence_frame();
                    byte_194 = 0;
                    return;
                }
            } else {
                byte_194 = 0;
                SCALE(scale_x_11c * D(0.95f));
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                FADE(5);
            }
            if (x_ec < -100.0 || x_ec > 1380.0f || y_f0 < -200.0 || y_f0 > 1000.0) RETIRE();
            STEP();
            break;
        case 3:
            if (word_36c == 0) {
                if (g_match_identifier != 0 && owner_398->slash_active_8e8 != 0) {
                    float const dx = x_ec - owner_398->slash_x_8dc;
                    float const dy = y_f0 - owner_398->slash_y_8e0;
                    double const yy = square_float_value(dy);
                    double const distance = square_float_value(dx) + yy;
                    double const sine_y = lookup_orientation_sine_quantized_abs(owner_398->slash_angle_8e4) * dy;
                    float const projected = static_cast<float>(lookup_orientation_cosine_quantized_abs(owner_398->slash_angle_8e4) * dx + sine_y);
                    // Squared perpendicular distance to the active slash's line.
                    if (distance - square_float_value(projected) <= 2500.0) {
                        float fragment_count;
                        switch (g_match_identifier) {
                        case 1:
                            fragment_count = 3;
                            break;
                        case 2:
                            fragment_count = 5;
                            break;
                        case 3:
                            fragment_count = 7;
                            break;
                        }
                        float pkt[3];
                        pkt[0] = 0;
                        pkt[1] = 0;
                        pkt[2] = 4;
                        SPAWN(930, 1, pkt, 3);
                        int n = 0;
                        if (0.0 < fragment_count) {
                            do {
                                pkt[0] = RND(360);
                                pkt[1] = RND(20) * D(0.1f) + 3.0;
                                pkt[2] = 2;
                                SPAWN(930, 1, pkt, 3);
                                ++n;
                            } while (n < fragment_count);
                        }
                        RETIRE();
                    }
                }
                if (time_counter_144 >= 300 || byte_194 <= 0 || owner_398->health_184 <= 0) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 4;
                    SPAWN(930, 1, pkt, 3);
                    word_36c = 1;
                    scale_y_120 = scale_x_11c = 2.0f;
                }
            } else {
                byte_194 = 0;
                SCALE(scale_x_11c * D(0.95f));
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                FADE(5);
            }
            if (x_ec < -100.0 || x_ec > 1380.0f || y_f0 < -200.0 || y_f0 > 1000.0) RETIRE();
            STEP();
            break;
        case 4:
            SCALE(scale_x_11c + D(0.2f));
            FADE(10);
            break;
        case 6:
            scale_x_11c += 0.5;
            { float s = scale_y_120; scale_y_120 = s + field_378; }
            field_378 *= D(0.95f);
            if (color_a_113 < 5 || time_counter_144 < 15) RETIRE();
            color_a_113 -= 5;
            break;
        case 7:
            SCALE(scale_x_11c + D(0.2f));
            FADE(15);
            break;
        }
        FRAME_EXIT();

    case 980:
        update_ping_pong_motion();
        FRAME_EXIT();

    case 999:
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
            owner_398->x_ec = x_ec;
            if (x_ec > 1480.0f || x_ec < -200.0) RETIRE();
            if (sequence_index_13e >= 1) velocity_y_f8 -= gravity_100;
            break;
        case 3: {
            velocity_y_f8 = static_cast<float>(velocity_y_f8 - D(0.1f));
            double const next_y = velocity_y_f8 + y_f0;
            if (next_y <= stage_surface_height()) {
                owner_398->word_86c = 1;
                y_f0 = stage_surface_height();
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                gravity_100 = 0.0f;
                select_sequence(4);
                return;
            }
            break;
        }
        case 5:
            if (owner_398->word_86e == 1) {
                next_sequence_block();
                facing_104 = 1;
                return;
            }
            break;
        case 6:
        case 7:
            if (sequence_index_13e >= 7) velocity_y_f8 -= gravity_100;
            break;
        }
        STEP();
        if (advance_frame()) --lifetime_34c;
        if (ENTRY(1)) {
            velocity_x_f4 = 17.5f;
            velocity_y_f8 = 15.0f;
            gravity_100 = 0.2f;
        }
        if (ENTRY(7)) {
            velocity_x_f4 = 10.0f;
            velocity_y_f8 = 14.0f;
            gravity_100 = 0.05f;
        }
        return;

    default:
        update_default_action();
        return;
    }
}

} // namespace th123
