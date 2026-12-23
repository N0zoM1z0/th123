#include "characters/UtsuhoObjectUpdate.hpp"

#define D(x) static_cast<double>(x)
#define RND(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))
#define MOVE() motion_004.set_components(params_35c[0], params_35c[1])
#define STEP() { x_ec += facing_104 * velocity_x_f4; y_f0 += velocity_y_f8; }
#define RETIRE() { --lifetime_34c; return; }
// Pulls the object toward the owner's emitter point.
#define HOME_ON_EMITTER() \
    { \
        velocity_x_f4 = (facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec - x_ec) * D(0.2f) * \
                        facing_104; \
        velocity_y_f8 = (owner_398->y_f0 - owner_398->frame_158->offset_y_9c - y_f0) * D(0.2f); \
    }
// Ends the sustained core unless the owner is still casting or only moving.
#define OWNER_KEEPS_CORE(id) \
    ((id) == 211 || (id) == 212 || (id) == 200 || (id) == 202 || (id) == 214 || (id) == 217)
#define EMIT_SPARK(action) \
    { \
        float pkt[3]; \
        pkt[0] = RND(360); \
        pkt[1] = 0; \
        pkt[2] = 5.0f; \
        spawn_parented((action), x_ec, y_f0, facing_104, -1, pkt, 3); \
    }
#define FADE_GLOW(s) \
    { \
        FADE(s); \
        color_b_110 -= (s); \
        color_g_111 -= (s); \
    }
// Bends the owner's drift toward the opponent while the beam core is held.
#define STEER_OWNER_DRIFT() \
    { \
        field_380 = static_cast<float>( \
            absolute_scalar_float(static_cast<float>(x_ec - target_170->x_ec)) / 50.0); \
        if (field_380 >= 7.0) field_380 = 7.0f; \
        if (field_380 <= -7.0) field_380 = -7.0f; \
        owner_398->field_74c = field_380; \
        if ((target_170->x_ec > x_ec && target_170->facing_104 == 1) || \
            (target_170->x_ec < x_ec && target_170->facing_104 == -1)) \
            owner_398->field_74c = -field_380; \
    }
#define PUBLISH_CORE_BOUNDS() \
    publish_bounds(static_cast<int>(scale_x_11c * -200.0), static_cast<int>(scale_y_120 * 200.0), \
                   static_cast<int>(scale_x_11c * 200.0), static_cast<int>(scale_y_120 * -200.0), 0, 0, 0)
#define FOLLOW_EMITTER() \
    { \
        facing_104 = owner_398->facing_104; \
        x_ec = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec; \
        y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c; \
    }
#define RETIRE_OUT_OF_ARENA() \
    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -100.0) RETIRE()
// Steers the fireball by its angular velocity while it accelerates.
#define CURVE_FLIGHT() \
    { \
        if (owner_398->is_in_hitstun()) word_36c = 1; \
        params_35c[0] += params_35c[3]; \
        params_35c[1] = static_cast<float>(params_35c[1] + 0.5); \
        MOVE(); \
    }
#define FIZZLE() \
    { \
        velocity_y_f8 = velocity_x_f4 = 0; \
        SCALE(scale_x_11c * D(0.9f)); \
        FADE(20); \
    }
// Fires the next shot of the spread from the control rod.
#define ROD_SHOT(offset) \
    { \
        owner_398->dispatch_character_wave_handle(0); \
        float pkt[3]; \
        pkt[0] = field_378 * 10.0 - (offset) + owner_398->field_7f0; \
        pkt[1] = 17.5f; \
        pkt[2] = 4.0f; \
        SPAWN(800, 1, pkt, 3); \
        field_378 += 1.0; \
    }
// Bursts the control-rod orb into a ring of fragments.
#define ORB_BURST(phase) \
    { \
        float pkt[3]; \
        pkt[0] = word_370; \
        pkt[1] = 0; \
        pkt[2] = 1.0f; \
        SPAWN(920, 1 - 2 * (lookup_orientation_sine_quantized_abs(phase) > 0.0f), pkt, 3); \
        pkt[2] = 4.0f; \
        SPAWN(920, -1, pkt, 3); \
        for (float n = 0; n < 8.0f; n += 1.0) { \
            pkt[0] = RND(30) + n * 45.0; \
            pkt[1] = RND(40) * D(0.1f) + 12.0; \
            pkt[2] = 5.0f; \
            SPAWN(920, 1 - 2 * (lookup_orientation_sine_quantized_abs(-pkt[0]) > 0.0f), pkt, 3); \
        } \
    }
// Advances the orbit center and radius while the orb is still being held.
#define GROW_ORBIT(turn) \
    { \
        field_380 = static_cast<float>(field_380 + 1.5); \
        if (field_380 > 90.0f) field_380 = 90.0f; \
        params_35c[1] = lookup_orientation_sine_quantized_abs(field_380) * 300.0; \
        params_35c[0] += (turn); \
        field_378 = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec; \
        field_37c = owner_398->y_f0 - owner_398->frame_158->offset_y_9c; \
        if (lookup_orientation_sine_quantized_abs(params_35c[0]) > 0.0f) \
            byte_358 = -1; \
        else \
            byte_358 = 1; \
        set_orbit_position(params_35c[1], params_35c[0], 0.0f, field_378, field_37c, 1.0f, 0.1f); \
    }
// Arms one hit each time the orbit crosses the front of its ellipse.
#define ARM_ON_CROSSING(width) \
    { \
        if (absolute_scalar_float(lookup_orientation_sine_quantized_abs(params_35c[0])) < (width)) { \
            if (word_36e == 0) { \
                word_36e = 1; \
                byte_194 = 1; \
            } \
        } else { \
            byte_194 = 0; \
            word_36e = 0; \
        } \
        set_orbit_position(params_35c[1], params_35c[0], 0.0f, field_378, field_37c, 1.0f, 0.1f); \
        SCALE(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 0.25 + 1.0); \
    }
#define ORB_FADE() \
    { \
        velocity_y_f8 = velocity_x_f4 = 0; \
        byte_194 = 0; \
        SCALE(scale_x_11c * D(0.97f)); \
        FADE(10); \
    }
// Rides the orbit around the recorded center.
#define RIDE_ORBIT() \
    { \
        params_35c[0] = static_cast<float>(params_35c[3] + params_35c[0]); \
        x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] * facing_104 + field_378; \
        y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * params_35c[1] + field_37c; \
    }
#define FIZZLE_GLOW() \
    { \
        SCALE(scale_x_11c * D(0.98f)); \
        velocity_y_f8 = velocity_x_f4 = 0; \
        byte_194 = 0; \
        FADE_GLOW(10); \
    }
#define SPARK_BURST() \
    { \
        word_36e = 1; \
        float pkt[3]; \
        pkt[0] = 0; \
        pkt[1] = 0.2f; \
        pkt[2] = 3.0f; \
        SPAWN(930, 1, pkt, 3); \
        for (int n = 0; n < 12; ++n) { \
            pkt[0] = RND(360); \
            pkt[1] = RND(15) + 7.5; \
            pkt[2] = 4.0f; \
            SPAWN(930, 1, pkt, 3); \
        } \
    }
#define FRAME_EXIT() { if (advance_frame()) --lifetime_34c; return; }
#define FADE(s) { if (color_a_113 >= (s)) color_a_113 -= (s); else RETIRE(); }
#define SCALE(expr) { scale_y_120 = scale_x_11c = static_cast<float>(expr); }
#define SPAWN(a, l, p, n) spawn_unparented((a), x_ec, y_f0, facing_104, (l), (p), (n))
// Shrinks the flame and restarts it at full opacity when the fade runs out.
#define FLICKER_FADE() \
    { \
        if (color_a_113 >= 8) { \
            color_a_113 -= 8; \
        } else { \
            color_a_113 = 255; \
            SCALE(1.0f); \
            field_378 = 0.1f; \
        } \
    }
// Sprays dust along the ground until it passes the length of the beam.
#define GROUND_DUST(length) \
    { \
        for (int n = 0; n < 40; ++n) { \
            emit_fighter_effect(201, static_cast<float>(RND(15) + (facing_104 * n * 30 + x_ec)), y_f0, \
                                facing_104, 1); \
            if ((length) > n * 30) n = 40; \
        } \
    }
#define SPARK_PAIR() \
    { \
        float pkt[3]; \
        pkt[0] = RND(360); \
        pkt[1] = RND(15) + 10.0; \
        pkt[2] = 3; \
        SPAWN(803, 1, pkt, 3); \
        pkt[0] = RND(360); \
        pkt[1] = RND(15) + 15.0; \
        SPAWN(803, 1, pkt, 3); \
    }
// Follows the tip of the beam that owns this spark emitter.
#define FOLLOW_BEAM_TIP() \
    { \
        float const reach = related_39c->field_37c; \
        x_ec = lookup_orientation_cosine_quantized_abs(-related_39c->rotation_12c) * reach * \
                   related_39c->facing_104 + related_39c->x_ec; \
        y_f0 = lookup_orientation_sine_quantized_abs(-related_39c->rotation_12c) * reach + related_39c->y_f0; \
    }
// Releases a full ring of embers with evenly spaced headings.
#define EMBER_RING() \
    { \
        for (float n = 0; n < spread; n += 1.0) { \
            pkt[0] = n * (360.0 / spread); \
            SPAWN(820, 1, pkt, 3); \
        } \
    }
#define EMBER_STREAM(action, distance, variant) \
    { \
        float ember[3]; \
        ember[0] = RND(360); \
        ember[1] = RND(150) + (distance); \
        ember[2] = (variant); \
        spawn_parented((action), x_ec, y_f0, facing_104, 1, ember, 3); \
    }
// Fans seven flares out around the facing direction.
#define FLARE_FAN(action) \
    { \
        for (int n = 0; n < 7; ++n) { \
            pkt[0] = RND(180) - 90.0; \
            pkt[1] = RND(12) + 8.0; \
            pkt[2] = 5; \
            SPAWN((action), 1, pkt, 3); \
        } \
    }
// Kicks up one puff of dust around the object.
#define DUST_PUFF() \
    { \
        float pkt[3]; \
        pkt[0] = RND(360); \
        pkt[1] = static_cast<float>(RND(10) * D(0.1f)) + 1.0; \
        pkt[2] = 2.0f; \
        spawn_unparented(848, static_cast<float>(x_ec + 100.0 - RND(200)), \
                         static_cast<float>(y_f0 + 50.0 + RND(150)), facing_104, 1, pkt, 3); \
    }
#define RND_SPREAD(n, half) static_cast<float>(static_cast<unsigned>(selector_random_roll(n) - (half)))
// Recomputes the position on the polar path kept in the spawn parameters.
#define POLAR_POSITION() \
    { \
        x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] * facing_104 + field_37c; \
        y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * params_35c[1] + field_380; \
    }
#define FOLLOW_RELATED() \
    { \
        x_ec = related_39c->x_ec; \
        y_f0 = related_39c->y_f0; \
    }

namespace th123 {

void UtsuhoObjectUpdateView::update_action_state() {
    switch (action_id_13c) {
    case 800:
        if (field_190 == 5 || x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -100.0) RETIRE();
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 0, 4)) RETIRE();
            SCALE(lookup_orientation_sine(time_counter_144 * 6) * D(0.3f) + 1.0);
            MOVE();
            params_35c[1] *= D(1.03f);
            advance_six(5);
            if (time_counter_144 > 180 || field_190 != 0) {
                owner_398->dispatch_character_wave_handle(1);
                next_sequence_block();
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                SCALE(1.0f);
                return;
            }
            break;
        case 1:
            SCALE(scale_x_11c * D(0.98f));
            if (time_counter_144 >= 4) FADE(12);
            break;
        case 2:
            if (related_39c == 0) RETIRE();
            rotation_x_124 += 3.0;
            rotation_y_128 -= 7.0;
            FOLLOW_RELATED();
            SCALE(scale_x_11c + field_378);
            field_378 *= D(0.94f);
            FLICKER_FADE();
            if (related_39c->sequence_index_13e == 1) RETIRE();
            break;
        case 3:
            if (related_39c == 0) RETIRE();
            rotation_x_124 -= 3.0;
            rotation_y_128 += 7.0;
            FOLLOW_RELATED();
            SCALE(scale_x_11c + field_378);
            field_378 *= D(0.96f);
            FLICKER_FADE();
            if (related_39c->sequence_index_13e == 1) RETIRE();
            break;
        case 4:
            if (emit_repeated(0, 0, 4)) RETIRE();
            if (scale_x_11c < 1.0f) scale_x_11c += D(0.1f);
            scale_x_11c = static_cast<float>(scale_x_11c + D(0.025f));
            if (scale_x_11c >= 2.0f) scale_x_11c = 2.0f;
            scale_y_120 = scale_x_11c;
            publish_bounds(static_cast<int>(scale_x_11c * -60.0), static_cast<int>(scale_y_120 * 10.0), 0,
                           static_cast<int>(scale_y_120 * -10.0), static_cast<short>(params_35c[0]), 0, 0);
            advance_six(5);
            if (byte_194 == 0) {
                if (word_36c == 0) {
                    owner_398->dispatch_character_wave_handle(1);
                    word_36c = 1;
                }
                scale_x_11c *= D(0.9f);
                scale_y_120 *= D(0.9f);
                params_35c[1] = static_cast<float>(params_35c[1] * D(0.98f));
                MOVE();
                FADE(10);
            } else if (static_cast<unsigned>(selector_random_roll(100)) <= 25) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = RND(7) + 3.0;
                pkt[2] = 7;
                SPAWN(800, 1, pkt, 3);
            }
            if (x_ec > 1480.0f || x_ec < -200.0 || y_f0 > 1280.0f || y_f0 < -300.0f) RETIRE();
            break;
        case 5:
            if (word_36c == 0) {
                if (owner_398->action_id_13c != 400 && owner_398->action_id_13c != 402 &&
                    owner_398->action_id_13c != 404 && owner_398->action_id_13c != 406) {
                    word_36c = 1;
                    release_secondary();
                    return;
                }
                if (owner_398->sequence_index_13e <= 2) {
                    facing_104 = owner_398->facing_104;
                    velocity_x_f4 = (facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec -
                                     x_ec) * facing_104 * 0.75;
                    velocity_y_f8 = (owner_398->y_f0 - owner_398->frame_158->offset_y_9c - y_f0) * 0.75;
                    STEP();
                } else {
                    word_36c = 1;
                }
                if (owner_398->byte_89c != 0) {
                    if (owner_398->sequence_index_13e == 2) word_36e = 1;
                    next_sequence_block();
                    return;
                }
            } else {
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                SCALE(scale_x_11c * D(0.9f));
                FADE(20);
            }
            break;
        case 6:
            if (word_36c == 0) {
                if (owner_398->action_id_13c != 400 && owner_398->action_id_13c != 402 &&
                    owner_398->action_id_13c != 404 && owner_398->action_id_13c != 406) {
                    word_36c = 1;
                    release_secondary();
                    return;
                }
                if (owner_398->sequence_index_13e == 3) {
                    word_36c = 1;
                } else {
                    facing_104 = owner_398->facing_104;
                    velocity_x_f4 = (facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec -
                                     x_ec) * facing_104 * 0.75;
                    velocity_y_f8 = (owner_398->y_f0 - owner_398->frame_158->offset_y_9c - y_f0) * 0.75;
                }
                if (word_36e == 0) {
                    if (time_counter_144 % 2 == 0 && field_378 <= 4.0f) {
                        owner_398->dispatch_character_wave_handle(0);
                        float pkt[3];
                        pkt[0] = static_cast<float>(field_378 * 10.0 - 20.0 + owner_398->field_7f0);
                        pkt[1] = 17.5f;
                        pkt[2] = 4;
                        SPAWN(800, 1, pkt, 3);
                        field_378 += 1.0;
                    }
                    if (field_378 >= 5.0f) word_36c = 1;
                } else {
                    if (time_counter_144 % 2 == 0 && field_378 <= 8.0f) {
                        owner_398->dispatch_character_wave_handle(0);
                        float pkt[3];
                        pkt[0] = static_cast<float>(field_378 * 10.0 - 40.0 + owner_398->field_7f0);
                        pkt[1] = 17.5f;
                        pkt[2] = 4;
                        SPAWN(800, 1, pkt, 3);
                        field_378 += 1.0;
                    }
                    if (field_378 >= 9.0f) word_36c = 1;
                }
            } else {
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                SCALE(scale_x_11c * D(0.9f));
                FADE(20);
            }
            break;
        case 7:
            params_35c[1] *= D(0.92f);
            SCALE(scale_x_11c * D(0.92f));
            if (params_35c[1] <= 0.5f) params_35c[1] = 0.5f;
            MOVE();
            FADE(10);
            break;
        }
        STEP();
        FRAME_EXIT();

    case 801:
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 0, 4)) RETIRE();
            SCALE(lookup_orientation_sine(time_counter_144 * 6) * D(0.3f) + 1.0);
            rotation_12c = RND(360);
            MOVE();
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.92f));
            if (params_35c[1] < 2.0f) params_35c[1] = 2.0f;
            advance_six(15);
            advance_phase(5);
            if (time_counter_144 > 240 || field_190 != 0 ||
                (owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0 &&
                 owner_398->frame_timer_142 == 0 &&
                 (owner_398->action_id_13c == 401 || owner_398->action_id_13c == 405))) {
                owner_398->dispatch_character_wave_handle(1);
                next_sequence_block();
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                SCALE(1.0f);
                return;
            }
            break;
        case 1:
            SCALE(scale_x_11c * D(0.9f));
            if (time_counter_144 >= 4) FADE(12);
            break;
        case 2:
            if (related_39c == 0) RETIRE();
            FOLLOW_RELATED();
            SCALE(scale_x_11c + field_378);
            field_378 *= D(0.94f);
            FLICKER_FADE();
            if (related_39c->sequence_index_13e == 1) RETIRE();
            break;
        case 3:
            if (related_39c == 0) RETIRE();
            rotation_x_124 -= 3.0;
            rotation_y_128 += 7.0;
            FOLLOW_RELATED();
            SCALE(scale_x_11c + field_378);
            field_378 *= D(0.96f);
            FLICKER_FADE();
            if (related_39c->sequence_index_13e == 1) RETIRE();
            break;
        case 4:
            if (related_39c == 0 || related_39c->sequence_index_13e != 0) RETIRE();
            if (field_190 != 0) {
                if (++word_36c >= 30) {
                    word_36c = 0;
                    field_190 = 0;
                }
            }
            set_orbit_position(static_cast<float>(150.0 - field_378), static_cast<float>(time_counter_144 * 6.0),
                               field_37c, related_39c->x_ec, related_39c->y_f0, 1.0f, 0.5f);
            field_378 *= D(0.95f);
            field_37c += 1.0;
            break;
        case 5:
            if (related_39c == 0 || related_39c->sequence_index_13e != 0) RETIRE();
            if (field_190 != 0) {
                if (++word_36c >= 30) {
                    word_36c = 0;
                    field_190 = 0;
                }
            }
            set_orbit_position(static_cast<float>(150.0 - field_378), static_cast<float>(time_counter_144 * -6.0),
                               field_37c, related_39c->x_ec, related_39c->y_f0, 1.0f, 0.5f);
            field_378 *= D(0.95f);
            field_37c -= 1.0;
            break;
        }
        STEP();
        FRAME_EXIT();

    case 802:
        if (field_190 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 4, 5)) RETIRE();
            params_35c[1] = static_cast<float>(params_35c[1] + 1.0);
            if (params_35c[1] >= 30.0) params_35c[1] = 30.0f;
            MOVE();
            advance_six(0);
            if (field_190 == 4) byte_194 = 0;
            if (field_190 == 8 && word_36c == 0) params_35c[1] = 2.0f;
            if (field_190 != 0) {
                if (word_36c >= 3) {
                    word_36c = 0;
                    field_190 = 0;
                }
                ++word_36c;
            }
            if (byte_194 <= 0) {
                if (color_a_113 >= 7) {
                    color_a_113 -= 7;
                    color_b_110 -= 7;
                    color_g_111 -= 7;
                }
                scale_x_11c += D(0.05f);
                scale_y_120 *= D(0.94f);
            } else {
                if (time_counter_144 % 4 == 0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = params_35c[0];
                    pkt[2] = 3;
                    SPAWN(802, 1, pkt, 3);
                }
                if (time_counter_144 % 10 == 0) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 4;
                    spawn_unparented(802, static_cast<float>(RND(200) + x_ec - 100.0),
                                     static_cast<float>(RND(200) + y_f0 - 100.0), facing_104, 1, pkt, 3);
                }
            }
            if (x_ec > 1880.0 || x_ec < -600.0f) RETIRE();
            STEP();
            FRAME_EXIT();
        case 2:
            SCALE(scale_x_11c + field_378);
            field_378 = static_cast<float>(field_378 * D(0.9f));
            if (field_378 <= 0.005) field_378 = 0.005f;
            if (time_counter_144 >= 10) {
                FADE(10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            }
            break;
        case 3:
            motion_004.set_components(params_35c[0], field_378);
            field_378 = static_cast<float>(field_378 * D(0.9f));
            if (field_378 < 0.25f) field_378 = 0.25f;
            SCALE(scale_x_11c * D(0.995f));
            if (time_counter_144 >= 5) {
                FADE(10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            }
            x_ec += facing_104 * velocity_x_f4 *
                    (lookup_orientation_cosine_quantized_abs(static_cast<float>(90.0 - params_35c[1])) * 0.25 + 0.75);
            y_f0 += velocity_y_f8 -
                    (lookup_orientation_sine_quantized_abs(static_cast<float>(90.0 - params_35c[1])) * 0.25 + 0.75);
            break;
        case 4:
            field_378 = static_cast<float>(field_378 * D(0.9f));
            if (field_378 < 0.005f) field_378 = 0.005f;
            SCALE(scale_x_11c + field_378);
            if (time_counter_144 >= 5) {
                FADE(10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            }
            break;
        case 5:
            if (related_39c == 0) RETIRE();
            FOLLOW_RELATED();
            if (related_39c->byte_194 <= 0) {
                FADE(40);
                SCALE(scale_x_11c * D(0.85f));
            } else {
                color_a_113 = static_cast<unsigned char>(
                    lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 15.0)) * 55.0 + 200.0);
            }
            break;
        case 6:
            if (emit_repeated(0, 0, 1)) RETIRE();
            if (related_39c == 0) RETIRE();
            field_378 = static_cast<float>(field_378 + 5.0);
            set_orbit_position(static_cast<float>(field_378 + 100.0),
                               static_cast<float>(params_35c[1] - time_counter_144 * 6.0), params_35c[0],
                               related_39c->x_ec, related_39c->y_f0, 0.25f, 1.0f);
            if (lookup_orientation_cosine_quantized_abs(static_cast<float>(params_35c[1] - time_counter_144 * 6.0)) >= 0.0f)
                byte_358 = -1;
            else
                byte_358 = 1;
            SCALE(1.0 - lookup_orientation_cosine_quantized_abs(
                            static_cast<float>(params_35c[1] - time_counter_144 * 6.0)) * 0.25);
            if (related_39c->byte_194 <= 0) RETIRE();
            STEP();
            break;
        }
        FRAME_EXIT();

    case 803:
        switch (sequence_index_13e) {
        case 0:
            rotation_12c = RND(360);
            if (emit_repeated(0, 1, 4)) RETIRE();
            if (related_39c == 0) {
                SCALE(scale_x_11c * D(0.85f));
                if (scale_x_11c < 0.01f) RETIRE();
            } else {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
                if (related_39c->word_36c != 0) {
                    SCALE(scale_x_11c * D(0.85f));
                    if (scale_x_11c < 0.01f) RETIRE();
                } else {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(15) + 10.0;
                    pkt[2] = 3;
                    SPAWN(803, 1, pkt, 3);
                }
            }
            break;
        case 1:
            field_378 -= 20.0;
            field_37c = static_cast<float>(field_37c + 35.0);
            if (word_36c == 0) {
                publish_bounds(0, static_cast<int>(scale_y_120 * 60.0), static_cast<int>(field_37c),
                               static_cast<int>(scale_y_120 * -60.0), static_cast<int>(params_35c[0]), 0, 0);
                advance_six(0);
                if (field_190 != 0) {
                    if (field_190 == 4) byte_194 = 0;
                    if (++word_36e >= 3) {
                        field_190 = 0;
                        word_36e = 0;
                    }
                }
                if (byte_194 <= 0) {
                    word_36c = 1;
                    return;
                }
                if (owner_398->action_id_13c == 411 &&
                    ((owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 < 17) ||
                     (owner_398->sequence_index_13e == 2 && owner_398->frame_index_140 < 12))) {
                    x_ec = facing_104 * 137 + owner_398->x_ec;
                    y_f0 = static_cast<float>(owner_398->y_f0 + 136.0);
                } else if (owner_398->action_id_13c == 415 &&
                           ((owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 < 17) ||
                            (owner_398->sequence_index_13e == 2 && owner_398->frame_index_140 < 12))) {
                    x_ec = facing_104 * 137 + owner_398->x_ec;
                    y_f0 = static_cast<float>(owner_398->y_f0 + 149.0);
                } else if (owner_398->action_id_13c == 412 &&
                           ((owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 < 14) ||
                            (owner_398->sequence_index_13e == 2 && owner_398->frame_index_140 < 9))) {
                    x_ec = facing_104 * 106 + owner_398->x_ec;
                    y_f0 = static_cast<float>(owner_398->y_f0 + 161.0);
                } else if (owner_398->action_id_13c == 416 &&
                           ((owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 < 17) ||
                            (owner_398->sequence_index_13e == 2 && owner_398->frame_index_140 < 12))) {
                    x_ec = facing_104 * 65 + owner_398->x_ec;
                    y_f0 = static_cast<float>(owner_398->y_f0 + 43.0);
                } else {
                    word_36c = 1;
                    return;
                }
                if (owner_398->action_id_13c > 49 && owner_398->action_id_13c < 150) {
                    GROUND_DUST(scale_x_11c * 256.0);
                    RETIRE();
                }
            } else {
                byte_194 = 0;
                scale_y_120 = static_cast<float>(scale_y_120 * D(0.85f));
                if (scale_y_120 <= 0.01f) RETIRE();
            }
            break;
        case 2:
            rotation_12c = RND(360);
            if (related_39c == 0) RETIRE();
            FOLLOW_BEAM_TIP();
            if (related_39c->word_36c != 0) {
                scale_x_11c = scale_y_120 = static_cast<float>(scale_y_120 * D(0.8f));
                if (scale_y_120 <= 0.01f) RETIRE();
            } else {
                SPARK_PAIR();
            }
            break;
        case 3:
            MOVE();
            params_35c[1] *= D(0.9f);
            scale_x_11c *= D(1.02f);
            scale_y_120 *= D(0.925f);
            FADE(7);
            color_b_110 -= 7;
            color_g_111 -= 7;
            STEP();
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (sequence_index_13e == 1) setup_hitbox_bounds(field_378, 0.0f, field_37c, 256.0f);
        return;

    case 804:
        if (sequence_index_13e == 0) {
            MOVE();
            STEP();
            SCALE(RND(60) * D(0.01f) + D(0.7f));
            if (field_190 == 6) {
                field_190 = 0;
                byte_194 += 1;
            }
            if (field_190 != 0 || velocity_y_f8 + y_f0 <= stage_surface_height()) {
                next_sequence_block();
                SCALE(2.0f);
                return;
            }
        }
        if (sequence_index_13e == 1) {
            ++word_36c;
            SCALE(scale_x_11c * D(0.85f));
            FADE(10);
        }
        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -100.0) RETIRE();
        FRAME_EXIT();

    case 809:
        if (field_190 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
            params_35c[1] = static_cast<float>(params_35c[1] + 1.0);
            if (params_35c[1] >= 30.0) params_35c[1] = 30.0f;
            MOVE();
            advance_six(0);
            if (field_190 == 4 && word_36c == 0) params_35c[1] = 2.0f;
            if (field_190 != 0) {
                if (word_36c >= 3) {
                    word_36c = 0;
                    field_190 = 0;
                }
                ++word_36c;
            }
            if (byte_194 <= 0) {
                if (color_a_113 >= 7) {
                    color_a_113 -= 7;
                    color_b_110 -= 7;
                    color_g_111 -= 7;
                }
                scale_x_11c += D(0.05f);
                scale_y_120 *= D(0.94f);
            } else {
                if (time_counter_144 % 4 == 0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = params_35c[0];
                    pkt[2] = 3;
                    SPAWN(809, 1, pkt, 3);
                }
                if (time_counter_144 % 10 == 0) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 4;
                    spawn_unparented(809, static_cast<float>(RND(200) + x_ec - 100.0),
                                     static_cast<float>(RND(200) + y_f0 - 100.0), facing_104, 1, pkt, 3);
                }
            }
            if (y_f0 <= stage_surface_height()) {
                owner_398->dispatch_character_wave_handle(11);
                publish_layout_scalar(10.0f);
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 7;
                spawn_unparented(821, x_ec, stage_surface_height(), facing_104, 1, pkt, 3);
                pkt[2] = 8;
                spawn_unparented(821, x_ec, stage_surface_height(), facing_104, -1, pkt, 3);
                for (float n = 0; n < 8.0f; n += 1.0) {
                    pkt[0] = RND(20) + n * 45.0;
                    pkt[1] = RND(5) + 15.0;
                    pkt[2] = 9;
                    spawn_unparented(821, x_ec, stage_surface_height(), facing_104,
                                     1 - 2 * (lookup_orientation_sine_quantized_abs(pkt[0]) > 0.0f), pkt, 3);
                }
                RETIRE();
            }
            STEP();
            break;
        case 2:
            SCALE(scale_x_11c + field_378);
            field_378 = static_cast<float>(field_378 * D(0.9f));
            if (field_378 <= 0.005) field_378 = 0.005f;
            if (time_counter_144 >= 10) {
                FADE(10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            }
            break;
        case 3:
            motion_004.set_components(params_35c[0], field_378);
            field_378 = static_cast<float>(field_378 * D(0.9f));
            if (field_378 < 0.25f) field_378 = 0.25f;
            SCALE(scale_x_11c * D(0.995f));
            if (time_counter_144 >= 5) {
                FADE(10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            }
            x_ec += facing_104 * velocity_x_f4 *
                    (lookup_orientation_cosine_quantized_abs(static_cast<float>(90.0 - params_35c[1])) * 0.25 + 0.75);
            y_f0 += velocity_y_f8 -
                    (lookup_orientation_sine_quantized_abs(static_cast<float>(90.0 - params_35c[1])) * 0.25 + 0.75);
            break;
        case 4:
            field_378 = static_cast<float>(field_378 * D(0.9f));
            if (field_378 < 0.005f) field_378 = 0.005f;
            SCALE(scale_x_11c + field_378);
            if (time_counter_144 >= 5) {
                FADE(10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            }
            break;
        case 5:
            if (related_39c == 0) RETIRE();
            FOLLOW_RELATED();
            if (related_39c->byte_194 <= 0) {
                FADE(40);
                SCALE(scale_x_11c * D(0.85f));
            } else {
                color_a_113 = static_cast<unsigned char>(
                    lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 15.0)) * 55.0 + 200.0);
            }
            break;
        }
        FRAME_EXIT();

    case 810:
        switch (sequence_index_13e) {
        case 0:
        case 4:
        case 5:
            if (word_36e == 0) {
                if (color_a_113 != 255) {
                    if (color_a_113 >= 225) {
                        color_a_113 = 255;
                        byte_194 = 99;
                    } else {
                        color_a_113 += 30;
                    }
                }
                params_35c[0] += (2.0 - params_35c[1] / 240.0) * 6.0;
                params_35c[1] *= D(0.96f);
                field_378 = static_cast<float>(field_378 + D(0.45f));
                field_37c += field_378;
                x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * (params_35c[1] + field_380) *
                           facing_104 + owner_398->x_ec;
                y_f0 = owner_398->y_f0 + 100.0 + field_37c;
                if (lookup_orientation_sine_quantized_abs(params_35c[0]) > 0.0f)
                    byte_358 = -1;
                else
                    byte_358 = 1;
                SCALE(lookup_orientation_sine_quantized_abs(-params_35c[0]) * D(0.2f) + 1.0);
                advance_six(0);
                if (field_190 != 0) {
                    if (++word_36c >= 10) {
                        word_36c = 0;
                        field_190 = 0;
                    }
                }
                if (time_counter_144 % 3 == 0) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 2.0f;
                    spawn_unparented(810, static_cast<float>(RND(20) + x_ec - 10.0),
                                     static_cast<float>(RND(20) + y_f0 - 10.0), facing_104, byte_358, pkt, 3);
                }
                if ((owner_398->action_id_13c != 500 && owner_398->action_id_13c != 501) ||
                    time_counter_144 >= static_cast<int>(params_35c[3])) {
                    word_36e = 1;
                    byte_194 = 0;
                    return;
                }
            } else {
                SCALE(scale_x_11c * D(0.9f));
                FADE(10);
            }
            break;
        case 1:
            rotation_12c += 2.0;
            if (related_39c == 0) RETIRE();
            byte_358 = related_39c->byte_358;
            color_a_113 = related_39c->color_a_113;
            FOLLOW_RELATED();
            if (related_39c->word_36e != 0) RETIRE();
            SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 3.0)) * D(0.3f) + 1.0);
            break;
        case 2:
            rotation_12c += field_378;
            SCALE(scale_x_11c + field_37c);
            break;
        case 3:
            if (word_36e == 0) {
                if (owner_398->action_id_13c != 500 && owner_398->action_id_13c != 501) {
                    word_36e = 1;
                    return;
                }
                if (owner_398->sequence_index_13e > 1) word_36e = 1;
                x_ec = owner_398->x_ec;
                y_f0 = stage_surface_height();
                if (color_a_113 <= 235)
                    color_a_113 += 20;
                else
                    color_a_113 = 255;
            } else {
                SCALE(scale_x_11c * D(0.99f));
                FADE(10);
            }
            break;
        case 6:
            if (time_counter_144 % 4 == 3) rotation_12c = RND(360);
            if (word_36c == 0) {
                if (color_a_113 <= 230)
                    color_a_113 += 25;
                else
                    color_a_113 = 255;
                advance_six(0);
                if (field_190 != 0) {
                    if (++word_36e >= 10) {
                        word_36e = 0;
                        field_190 = 0;
                        byte_194 = 1;
                    }
                }
                if (owner_398->action_id_13c != 500 && owner_398->action_id_13c != 501) RETIRE();
                if (owner_398->sequence_index_13e <= 1) {
                    x_ec = owner_398->frame_158->offset_x_98 * owner_398->facing_104 + owner_398->x_ec;
                    y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c;
                } else {
                    word_36c = 1;
                    byte_194 = 0;
                }
            } else {
                SCALE(scale_x_11c * D(0.95f));
                FADE(13);
                color_r_112 -= 13;
                color_g_111 -= 13;
            }
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3)
            --lifetime_34c;
        return;

    case 811:
        switch (sequence_index_13e) {
        case 2: {
            if (field_190 == 5) RETIRE();
            if (owner_398->action_id_13c < 505 || owner_398->action_id_13c > 508 ||
                owner_398->sequence_index_13e != 0)
                RETIRE();
            rotation_12c = RND(360);
            float const nozzle_x = owner_398->x_ec;
            float nozzle_y = static_cast<float>(owner_398->y_f0 + 120.0);
            if (owner_398->action_id_13c >= 507) nozzle_y = static_cast<float>(owner_398->y_f0 + 125.0);
            y_f0 = nozzle_y;
            x_ec = nozzle_x;
            scale_x_11c = static_cast<float>(scale_x_11c + D(0.2f));
            if (scale_x_11c > 2.5f) scale_x_11c = 2.5f;
            scale_y_120 = static_cast<float>(scale_x_11c);
            int const reach = static_cast<int>(scale_y_120 * -50.0);
            publish_bounds(reach, static_cast<int>(scale_y_120 * 50.0), static_cast<int>(scale_x_11c * 50.0), reach,
                           static_cast<int>(params_35c[0]), 0, 0);
            break;
        }
        case 1: {
            if (field_190 == 5) RETIRE();
            if (owner_398->action_id_13c < 505 || owner_398->action_id_13c > 508 ||
                owner_398->sequence_index_13e != 1)
                RETIRE();
            float nozzle_x = facing_104 * 45 + owner_398->x_ec;
            float nozzle_y = static_cast<float>(owner_398->y_f0 + 115.0);
            float angle;
            if (owner_398->hit_stop_196 == 0) {
                angle = static_cast<float>((time_counter_144 * 11.25) + params_35c[0]);
                field_378 = static_cast<float>(field_378 + D(0.15f));
                if (field_378 > 1.5f) field_378 = 1.5f;
            }
            angle = -angle;
            nozzle_y += lookup_orientation_sine_quantized_abs(angle) * 75.0;
            nozzle_x = lookup_orientation_cosine_quantized_abs(angle) * 10.0 * facing_104 + nozzle_x;
            if (lookup_orientation_cosine_quantized_abs(angle) > 0.0f)
                byte_358 = -1;
            else
                byte_358 = 1;
            rotation_12c = lookup_orientation_sine_quantized_abs(angle) * 30.0;
            SCALE(1.0 - lookup_orientation_cosine_quantized_abs(angle) * D(0.15f));
            scale_x_11c *= field_378;
            scale_y_120 *= field_378;
            y_f0 = nozzle_y;
            x_ec = nozzle_x;
            break;
        }
        case 0: {
            if (field_190 == 5) RETIRE();
            if (owner_398->action_id_13c < 505 || owner_398->action_id_13c > 508 ||
                owner_398->sequence_index_13e != 1)
                RETIRE();
            rotation_12c = RND(360);
            float const nozzle_x = facing_104 * 50 + owner_398->x_ec;
            y_f0 = static_cast<float>(owner_398->y_f0 + 115.0);
            x_ec = nozzle_x;
            break;
        }
        }
        if (owner_398->hit_stop_196 == 0 && advance_frame()) --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2)
            --lifetime_34c;
        return;

    case 812:
        switch (sequence_index_13e) {
        case 0: {
            float const aim_x = static_cast<float>(owner_398->frame_158->offset_x_88) * owner_398->facing_104 +
                                owner_398->x_ec;
            float const aim_y = owner_398->y_f0 - owner_398->frame_158->offset_y_8c;
            rotation_12c = RND(360);
            velocity_x_f4 = (aim_x - x_ec) * 0.5 * facing_104;
            velocity_y_f8 = (aim_y - y_f0) * 0.5;
            float pkt[3];
            pkt[0] = RND(360);
            pkt[1] = RND(10) * D(0.1f) + 0.5;
            pkt[2] = 2.0f;
            SPAWN(812, 1, pkt, 3);
            if (time_counter_144 % 3 == 0 && owner_398->sequence_index_13e < 3) {
                pkt[0] = RND(360);
                pkt[1] = RND(10) * D(0.1f) + 0.5;
                pkt[2] = 1.0f;
                spawn_unparented(812, static_cast<float>(x_ec + 25.0 - RND(50)),
                                 static_cast<float>(y_f0 + 25.0 - RND(50)), facing_104, 1, pkt, 3);
            }
            if (owner_398->action_id_13c != 510 && owner_398->action_id_13c != 511) RETIRE();
            if (owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 >= 5) RETIRE();
            if (owner_398->sequence_index_13e == 3) {
                if (owner_398->time_counter_144 <= 60) {
                    SCALE(RND(15) * D(0.1f) + 2.5);
                    if (time_counter_144 % 3 == 0) {
                        float pkt[3];
                        pkt[0] = -RND(180);
                        pkt[1] = RND(25) + 25.0;
                        pkt[2] = 3.0f;
                        spawn_unparented(812,
                                         lookup_orientation_cosine_quantized_abs(-pkt[0]) * (pkt[1] * 2.0f) *
                                                 facing_104 + x_ec,
                                         lookup_orientation_sine_quantized_abs(-pkt[0]) * (pkt[1] * 2.0f) + y_f0,
                                         facing_104, 1, pkt, 3);
                    }
                } else {
                    SCALE(scale_x_11c * D(0.85f));
                }
            }
            if (owner_398->sequence_index_13e == 4) RETIRE();
            break;
        }
        case 1:
            SCALE(scale_x_11c + D(0.02f));
            break;
        case 2:
            SCALE(scale_x_11c + D(0.05f));
            velocity_y_f8 = static_cast<float>(velocity_y_f8 + 0.75);
            if (velocity_y_f8 > 12.5f) velocity_y_f8 = 12.5f;
            FADE(12);
            color_g_111 -= 12;
            color_b_110 -= 12;
            break;
        case 3:
            MOVE();
            params_35c[1] *= D(0.8f);
            SCALE(scale_x_11c + D(0.03f));
            break;
        }
        STEP();
        if (advance_frame()) --lifetime_34c;
        if ((time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) ||
            (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 4))
            --lifetime_34c;
        return;

    case 815:
        skill_index_18c = 1;
        switch (sequence_index_13e) {
        case 0:
            rotation_12c = RND(360);
            if (emit_repeated(0, 1, 4)) RETIRE();
            if (related_39c == 0 ||
                (x_ec = related_39c->x_ec, y_f0 = related_39c->y_f0, related_39c->word_36c != 0)) {
                SCALE(scale_x_11c * D(0.85f));
                if (scale_x_11c < 0.01f) RETIRE();
            } else {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = RND(15) + 10.0;
                pkt[2] = 3;
                SPAWN(803, 1, pkt, 3);
            }
            break;
        case 1:
            field_378 -= 20.0;
            field_37c = static_cast<float>(field_37c + 45.0);
            if (word_36c == 0) {
                publish_bounds(-100, 80, static_cast<int>(field_37c), -80, static_cast<int>(params_35c[0]), 0, 0);
                advance_six(0);
                if (field_190 != 0) {
                    if (++word_36e >= 3) {
                        field_190 = 0;
                        word_36e = 0;
                    }
                }
                if (byte_194 <= 0) {
                    word_36c = 1;
                    return;
                }
                if ((owner_398->action_id_13c == 520 || owner_398->action_id_13c == 521) &&
                    (owner_398->sequence_index_13e == 1 || owner_398->sequence_index_13e == 2 ||
                     owner_398->sequence_index_13e == 6 || owner_398->sequence_index_13e == 7)) {
                    x_ec = facing_104 * 137 + owner_398->x_ec;
                    y_f0 = static_cast<float>(owner_398->y_f0 + 136.0);
                } else if ((owner_398->action_id_13c == 522 || owner_398->action_id_13c == 523) &&
                           (owner_398->sequence_index_13e == 1 || owner_398->sequence_index_13e == 2 ||
                            owner_398->sequence_index_13e == 6 || owner_398->sequence_index_13e == 7)) {
                    x_ec = facing_104 * 137 + owner_398->x_ec;
                    y_f0 = static_cast<float>(owner_398->y_f0 + 149.0);
                } else {
                    word_36c = 1;
                    return;
                }
                if (owner_398->is_in_hitstun()) {
                    GROUND_DUST(field_37c);
                    RETIRE();
                }
            } else {
                byte_194 = 0;
                scale_y_120 = static_cast<float>(scale_y_120 * D(0.85f));
                if (scale_y_120 <= 0.01f) RETIRE();
            }
            break;
        case 2:
            rotation_12c = RND(360);
            if (related_39c == 0) RETIRE();
            FOLLOW_BEAM_TIP();
            if (related_39c->word_36c != 0) {
                scale_x_11c = scale_y_120 = static_cast<float>(scale_y_120 * D(0.8f));
                if (scale_y_120 <= 0.01f) RETIRE();
            } else {
                SPARK_PAIR();
            }
            break;
        case 3:
            MOVE();
            params_35c[1] *= D(0.9f);
            scale_x_11c *= D(1.02f);
            scale_y_120 *= D(0.925f);
            FADE(7);
            color_b_110 -= 7;
            color_g_111 -= 7;
            STEP();
            break;
        case 4:
            rotation_12c = RND(360);
            if (emit_repeated(0, 4, 5)) RETIRE();
            if (related_39c == 0 ||
                (x_ec = related_39c->x_ec, y_f0 = related_39c->y_f0, related_39c->word_36c != 0)) {
                SCALE(scale_x_11c * D(0.85f));
                if (scale_x_11c < 0.01f) RETIRE();
            }
            break;
        case 5: {
            field_378 -= 20.0;
            rotation_12c = params_35c[0] = static_cast<float>(params_35c[0] * D(0.9f));
            float const ground = static_cast<float>(
                lookup_orientation_tangent(static_cast<float>(90.0 - params_35c[0])) * y_f0);
            field_37c = sqrt_float_value(static_cast<float>(y_f0 * y_f0 + ground * ground));
            if (params_35c[0] < 5.0f) word_36c = 1;
            if (word_36c == 0) {
                if ((owner_398->action_id_13c == 520 || owner_398->action_id_13c == 521) &&
                    (owner_398->sequence_index_13e == 1 || owner_398->sequence_index_13e == 2 ||
                     owner_398->sequence_index_13e == 6 || owner_398->sequence_index_13e == 7)) {
                    x_ec = facing_104 * 137 + owner_398->x_ec;
                    y_f0 = static_cast<float>(owner_398->y_f0 + 136.0);
                } else if ((owner_398->action_id_13c == 522 || owner_398->action_id_13c == 523) &&
                           (owner_398->sequence_index_13e == 1 || owner_398->sequence_index_13e == 2 ||
                            owner_398->sequence_index_13e == 6 || owner_398->sequence_index_13e == 7)) {
                    x_ec = facing_104 * 137 + owner_398->x_ec;
                    y_f0 = static_cast<float>(owner_398->y_f0 + 146.0);
                } else {
                    word_36c = 1;
                    return;
                }
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 8.0f;
                spawn_unparented(815, ground * facing_104 + x_ec, 0.0f, facing_104, 1, pkt, 3);
                if (time_counter_144 % 3 == 0 && ground <= 1280.0f) {
                    pkt[0] = 0.2f;
                    pkt[1] = 7.0f;
                    if (owner_398->skill_level_6a5 >= 3) pkt[1] = 9.0f;
                    spawn_unparented(815, ground * facing_104 + x_ec, 0.0f, facing_104, 1, pkt, 3);
                }
                if (owner_398->is_in_hitstun()) RETIRE();
            } else {
                byte_194 = 0;
                scale_y_120 = static_cast<float>(scale_y_120 * D(0.85f));
                if (scale_y_120 <= 0.01f) RETIRE();
            }
            break;
        }
        case 6:
            if (owner_398->is_in_hitstun()) RETIRE();
            rotation_12c = RND(360);
            if (related_39c == 0) RETIRE();
            FOLLOW_BEAM_TIP();
            if (related_39c->word_36c != 0) {
                scale_x_11c = scale_y_120 = static_cast<float>(scale_y_120 * D(0.8f));
                if (scale_y_120 <= 0.01f) RETIRE();
            } else {
                SPARK_PAIR();
            }
            break;
        case 7:
        case 9:
            advance_six(0);
            if (frame_index_140 >= 1) SCALE(scale_x_11c + D(0.01f));
            if (frame_index_140 <= 11 && emit_repeated(0, 1, 2)) RETIRE();
            break;
        case 8:
            SCALE(scale_x_11c + D(0.025f));
            FADE(8);
            color_g_111 -= 8;
            color_b_110 -= 8;
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (sequence_index_13e == 1 || sequence_index_13e == 5)
            setup_hitbox_bounds(field_378, 0.0f, field_37c, 256.0f);
        if ((sequence_index_13e == 7 || sequence_index_13e == 9) && frame_timer_142 == 0 && frame_index_140 == 1) {
            owner_398->publish_layout_scalar(8.0f);
            float pkt[3];
            pkt[0] = 0;
            pkt[1] = 0;
            pkt[2] = 8.0f;
            spawn_unparented(821, x_ec, stage_surface_height(), facing_104, -1, pkt, 3);
            for (float n = 0; n < 8.0f; n += 1.0) {
                pkt[0] = RND(20) + n * 45.0;
                pkt[1] = RND(5) + 25.0;
                pkt[2] = 9;
                spawn_unparented(821, x_ec, stage_surface_height(), facing_104,
                                 1 - 2 * (lookup_orientation_sine_quantized_abs(pkt[0]) > 0.0f), pkt, 3);
            }
        }
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 8)
            --lifetime_34c;
        return;

    case 816:
        skill_index_18c = 5;
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            advance_six(0);
            if (sequence_index_13e == 0 || sequence_index_13e == 1 || sequence_index_13e == 3 ||
                sequence_index_13e == 4) {
                if (emit_repeated(0, 3, 5)) RETIRE();
                if (time_counter_144 % 2 == 0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(3) + 15.0;
                    pkt[2] = 7;
                    spawn_unparented(816, x_ec, sample_stage_height(x_ec), facing_104,
                                     1 - 2 * (lookup_orientation_sine_quantized_abs(pkt[0]) >= 0.0f), pkt, 3);
                }
            }
            if (sequence_index_13e == 1 || sequence_index_13e == 4) {
                int limit = 2;
                if (owner_398->skill_level_6a9 >= 2) limit = 8;
                if (owner_398->skill_level_6a9 >= 4) limit = 20;
                if (time_counter_144 >= limit || byte_194 <= 0) {
                    next_sequence_block();
                    return;
                }
            }
            break;
        case 6:
            if (word_36c == 0) {
                if (owner_398->action_id_13c == 525 || owner_398->action_id_13c == 526) {
                    x_ec = owner_398->x_ec;
                    y_f0 = owner_398->y_f0;
                    if (owner_398->frame_index_140 >= 14) word_36c = 1;
                } else {
                    word_36c = 1;
                }
            } else {
                SCALE(scale_x_11c - D(0.05f));
                FADE(15);
                color_r_112 -= 15;
                color_g_111 -= 15;
            }
            break;
        case 7:
            rotation_12c += field_378;
            field_378 *= D(0.9f);
            MOVE();
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.94f));
            if (params_35c[1] < 2.0f) params_35c[1] = 2.0f;
            field_378 = static_cast<float>(field_378 + 1.0);
            velocity_y_f8 += field_378;
            FADE(8);
            color_b_110 -= 8;
            color_g_111 -= 8;
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8 * D(0.2f);
            break;
        case 8:
            if (word_36c == 0) {
                if (related_39c != 0) {
                    FOLLOW_RELATED();
                    if (related_39c->sequence_index_13e == 2 || related_39c->sequence_index_13e == 5) word_36c = 1;
                } else {
                    word_36c = 1;
                }
            } else {
                SCALE(scale_x_11c - D(0.05f));
                FADE(15);
                color_r_112 -= 15;
                color_g_111 -= 15;
            }
            break;
        case 9:
            SCALE(scale_x_11c + D(0.15f));
            FADE(15);
            color_r_112 -= 15;
            color_g_111 -= 15;
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if ((time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) ||
            (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 6))
            --lifetime_34c;
        return;

    case 817:
        if (field_190 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0;
            if (owner_398->action_id_13c < 530 || owner_398->action_id_13c > 534) RETIRE();
            if (owner_398->sequence_index_13e >= 2) RETIRE();
            break;
        case 1:
            SCALE(scale_x_11c + params_35c[1]);
            params_35c[1] *= D(0.95f);
            FADE(10);
            if (color_g_111 >= 20) {
                color_g_111 -= 20;
                color_r_112 -= 20;
            }
            break;
        case 2:
            SCALE(scale_x_11c + D(0.01f));
            rotation_12c = field_378;
            field_378 *= D(0.99f);
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.98f));
            MOVE();
            velocity_x_f4 = static_cast<float>(velocity_x_f4 * 0.25);
            velocity_x_f4 += field_37c;
            field_37c *= D(0.92f);
            FADE(7);
            STEP();
            break;
        case 3:
            if (emit_repeated(0, 3, 5)) RETIRE();
            MOVE();
            params_35c[1] = static_cast<float>(params_35c[1] - 0.5);
            if (params_35c[1] < 2.0f) params_35c[1] = 2.0f;
            STEP();
            advance_six(0);
            if (field_190 != 0) {
                if (++word_36c > 2) {
                    word_36c = 0;
                    field_190 = 0;
                }
            }
            if (time_counter_144 >= 30) {
                field_108 = static_cast<float>(frame_158->offset_x_98);
                field_10c = static_cast<float>(-frame_158->offset_y_9c);
                byte_194 = 0;
                SCALE(scale_x_11c * D(0.98f));
                                if (color_a_113 < 10) RETIRE(); color_a_113 -= 10;
                if (color_g_111 >= 20) {
                    color_g_111 -= 20;
                    color_r_112 -= 20;
                }
            }
            break;
        case 4:
        case 5:
        case 6:
            if (owner_398->action_id_13c < 530 || owner_398->action_id_13c > 534) RETIRE();
            if (word_36c == 0) {
                x_ec = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec;
                y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c;
                scale_x_11c = static_cast<float>(scale_x_11c + D(0.2f));
                if (scale_x_11c > 1.0f) {
                    scale_x_11c = 1.0f;
                    if (word_36e == 0) byte_194 = 3;
                    word_36e = 1;
                }
                scale_y_120 = scale_x_11c;
                facing_104 = owner_398->facing_104;
                if (owner_398->sequence_index_13e >= 4) word_36c = 1;
                advance_six(0);
                if (field_190 != 0) {
                    if (field_190 == 4) byte_194 = 0;
                    if (++word_370 > 2) {
                        word_370 = 0;
                        field_190 = 0;
                    }
                }
            } else {
                byte_194 = 0;
                SCALE(scale_x_11c * D(0.9f));
                FADE(20);
                color_g_111 -= 20;
                color_r_112 -= 20;
            }
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2)
            --lifetime_34c;
        return;

    case 820:
        if (field_190 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
            if (word_36c == 0) {
                if (emit_repeated(0, 3, 5)) RETIRE();
                x_ec = facing_104 * 38 + owner_398->x_ec;
                y_f0 = static_cast<float>(owner_398->y_f0 + 294.0 + field_378);
                field_378 += 0.5;
                if (owner_398->action_id_13c < 540 || owner_398->action_id_13c > 544) {
                    word_36c = 1;
                    return;
                }
                advance_six(0);
                advance_phase(0);
                if (field_190 != 0) {
                    if (++word_36e >= 7) {
                        word_36e = 0;
                        field_190 = 0;
                    }
                }
                if (owner_398->sequence_index_13e == 2) {
                    owner_398->dispatch_character_wave_handle(62);
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    float spread = 12.0f;
                    if (owner_398->skill_level_6a6 >= 1) spread = 18.0f;
                    if (owner_398->skill_level_6a6 >= 3) spread = 24.0f;
                    if (sequence_index_13e == 0) {
                        pkt[1] = 1.0f;
                        pkt[2] = 3.0f;
                        SPAWN(820, 1, pkt, 3);
                        pkt[1] = 1.0f;
                        pkt[2] = 4.0f;
                        SPAWN(820, 1, pkt, 3);
                        pkt[1] = 1.0f;
                        pkt[2] = 7.0f;
                        EMBER_RING();
                    }
                    if (sequence_index_13e == 1) {
                        pkt[1] = 2.0f;
                        pkt[2] = 3.0f;
                        SPAWN(820, 1, pkt, 3);
                        pkt[1] = 2.0f;
                        pkt[2] = 4.0f;
                        SPAWN(820, 1, pkt, 3);
                        pkt[2] = 9.0f;
                        SPAWN(820, 1, pkt, 3);
                        pkt[1] = 2.0f;
                        pkt[2] = 7.0f;
                        EMBER_RING();
                        pkt[1] = 3.0f;
                        EMBER_RING();
                    }
                    if (sequence_index_13e == 2) {
                        pkt[1] = 3.0f;
                        pkt[2] = 3.0f;
                        SPAWN(820, 1, pkt, 3);
                        pkt[1] = 3.0f;
                        pkt[2] = 4.0f;
                        SPAWN(820, 1, pkt, 3);
                        pkt[2] = 9.0f;
                        SPAWN(820, 1, pkt, 3);
                        SPAWN(820, 1, pkt, 3);
                        SPAWN(820, 1, pkt, 3);
                        pkt[1] = 4.0f;
                        pkt[2] = 7.0f;
                        EMBER_RING();
                        pkt[1] = 5.0f;
                        EMBER_RING();
                        pkt[1] = 6.0f;
                        EMBER_RING();
                    }
                    RETIRE();
                }
                if (sequence_index_13e == 0) {
                    rotation_12c += 10.0;
                    if (time_counter_144 % 3 == 0) EMBER_STREAM(820, 50.0, 6.0f);
                    int limit = 40;
                    if (owner_398->skill_level_6a6 >= 2) limit = 35;
                    if (owner_398->skill_level_6a6 >= 3) limit = 30;
                    if (owner_398->skill_level_6a6 >= 4) limit = 25;
                    if (time_counter_144 >= limit) {
                        float pkt[3];
                        pkt[0] = 0;
                        pkt[1] = 1.0f;
                        pkt[2] = 4.0f;
                        SPAWN(820, 1, pkt, 3);
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index_13e == 1) {
                    rotation_12c += 5.0;
                    if (time_counter_144 % 3 == 0) EMBER_STREAM(820, 100.0, 6.0f);
                    if (time_counter_144 % 6 == 0) EMBER_STREAM(820, 100.0, 5.0f);
                    int limit = 60;
                    if (owner_398->skill_level_6a6 >= 2) limit = 50;
                    if (owner_398->skill_level_6a6 >= 2) limit = 40;
                    if (owner_398->skill_level_6a6 >= 4) limit = 30;
                    if (time_counter_144 >= limit) {
                        float pkt[3];
                        pkt[0] = 0;
                        pkt[1] = 2.0f;
                        pkt[2] = 4.0f;
                        SPAWN(820, 1, pkt, 3);
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index_13e == 2) {
                    rotation_12c += 2.0;
                    if (time_counter_144 % 2 == 0) EMBER_STREAM(820, 125.0, 6.0f);
                    if (time_counter_144 % 4 == 0) EMBER_STREAM(820, 150.0, 5.0f);
                }
            } else {
                byte_194 = 0;
                SCALE(scale_x_11c * D(0.9f));
                FADE(10);
            }
            break;
        case 3:
            SCALE(scale_x_11c * D(0.95f));
            FADE(15);
            break;
        case 4:
        case 9:
            SCALE(params_35c[1] * field_378 + scale_x_11c);
            field_378 *= D(0.95f);
            FADE(5);
            break;
        case 5:
            params_35c[1] *= D(0.9f);
            scale_x_11c *= D(0.98f);
            if (related_39c == 0) RETIRE();
            x_ec = lookup_orientation_cosine_quantized_abs(static_cast<float>(180.0 - params_35c[0])) *
                       params_35c[1] * facing_104 + related_39c->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(static_cast<float>(180.0 - params_35c[0])) *
                       params_35c[1] + related_39c->y_f0;
            if (time_counter_144 >= 20) FADE(10);
            break;
        case 6:
            params_35c[1] *= D(0.95f);
            SCALE(scale_x_11c * D(0.99f));
            if (related_39c == 0) RETIRE();
            x_ec = lookup_orientation_cosine_quantized_abs(static_cast<float>(180.0 - params_35c[0])) *
                       params_35c[1] * facing_104 + related_39c->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(static_cast<float>(180.0 - params_35c[0])) *
                       params_35c[1] + related_39c->y_f0;
            if (params_35c[1] <= 100.0) FADE(5);
            break;
        case 7:
            if (emit_repeated(0, 0, 2)) RETIRE();
            if (params_35c[1] == 1.0f) {
                if (time_counter_144 < 40 && byte_194 > 0) {
                    field_378 += 0.5;
                } else {
                    next_sequence_block();
                    return;
                }
            }
            if (params_35c[1] == 2.0f || params_35c[1] == 3.0f) {
                if (time_counter_144 < 60 && byte_194 > 0) {
                    field_378 += 0.5;
                } else {
                    next_sequence_block();
                    return;
                }
            }
            if (params_35c[1] == 4.0f || params_35c[1] == 5.0f || params_35c[1] == 6.0f) {
                if (time_counter_144 < 90 && byte_194 > 0) {
                    field_378 += 0.5;
                } else {
                    next_sequence_block();
                    return;
                }
            }
            motion_004.set_components(params_35c[0], field_378);
            STEP();
            break;
        case 8:
            SCALE(scale_x_11c * D(0.85f));
            FADE(25);
            break;
        }
        FRAME_EXIT();

    case 821:
        if (field_190 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
            if (word_36c == 0) {
                if (emit_repeated(0, 3, 5)) RETIRE();
                velocity_x_f4 = (owner_398->frame_158->offset_x_98 * owner_398->facing_104 + owner_398->x_ec - x_ec) *
                                facing_104 * 0.5;
                velocity_y_f8 = (owner_398->y_f0 - owner_398->frame_158->offset_y_9c + field_378 - y_f0) * 0.5;
                field_378 += 1.5;
                STEP();
                if (owner_398->action_id_13c < 545 || owner_398->action_id_13c > 549) {
                    word_36c = 1;
                    return;
                }
                if (owner_398->sequence_index_13e == 2 && owner_398->frame_index_140 == 2) {
                    owner_398->dispatch_character_wave_handle(52);
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    if (sequence_index_13e == 0) {
                        pkt[0] = 45.0f;
                        pkt[1] = 60.0f;
                        if (owner_398->action_id_13c == 546) pkt[0] = 30.0f;
                        pkt[2] = 3.0f;
                        SPAWN(821, 1, pkt, 3);
                    }
                    RETIRE();
                }
                if (sequence_index_13e == 0) {
                    rotation_12c = RND(360);
                    if (time_counter_144 % 3 == 0) EMBER_STREAM(821, 50.0, 6.0f);
                    if (time_counter_144 % 20 == 0) {
                        float pkt[3];
                        pkt[0] = 0;
                        pkt[1] = 1.0f;
                        pkt[2] = 4.0f;
                        SPAWN(821, 1, pkt, 3);
                    }
                    if (time_counter_144 % 6 == 0) EMBER_STREAM(821, 100.0, 5.0f);
                }
            } else {
                byte_194 = 0;
                SCALE(scale_x_11c * D(0.9f));
                FADE(10);
            }
            break;
        case 3:
            if (emit_repeated(0, 3, 5)) RETIRE();
            MOVE();
            scale_x_11c = static_cast<float>(scale_x_11c + D(0.2f));
            if (scale_x_11c > 2.0f) scale_x_11c = 2.0f;
            scale_y_120 = static_cast<float>(scale_y_120 * D(0.98f));
            if (scale_y_120 < 0.25f) scale_y_120 = 0.25f;
            if (y_f0 <= stage_surface_height()) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 7.0f;
                spawn_unparented(821, x_ec, stage_surface_height(), facing_104, 1, pkt, 3);
                pkt[2] = 8.0f;
                spawn_unparented(821, x_ec, stage_surface_height(), facing_104, -1, pkt, 3);
                for (float n = 0; n < 8.0f; n += 1.0) {
                    pkt[0] = RND(20) + n * 45.0;
                    pkt[1] = RND(5) + 15.0;
                    pkt[2] = 9;
                    spawn_unparented(821, x_ec, stage_surface_height(), facing_104,
                                     1 - 2 * (lookup_orientation_sine_quantized_abs(pkt[0]) > 0.0f), pkt, 3);
                }
                owner_398->dispatch_character_wave_handle(53);
                RETIRE();
            }
            if (x_ec < -100.0 || x_ec > 1380.0f) RETIRE();
            STEP();
            break;
        case 4:
            SCALE(params_35c[1] * field_378 + scale_x_11c);
            field_378 *= D(0.95f);
            FADE(5);
            break;
        case 5:
            params_35c[1] *= D(0.9f);
            scale_x_11c *= D(0.98f);
            if (related_39c == 0) RETIRE();
            x_ec = lookup_orientation_cosine_quantized_abs(static_cast<float>(180.0 - params_35c[0])) *
                       params_35c[1] * facing_104 + related_39c->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(static_cast<float>(180.0 - params_35c[0])) *
                       params_35c[1] + related_39c->y_f0;
            if (time_counter_144 >= 20) FADE(10);
            break;
        case 6:
            params_35c[1] *= D(0.95f);
            SCALE(scale_x_11c * D(0.99f));
            if (related_39c == 0) RETIRE();
            x_ec = lookup_orientation_cosine_quantized_abs(static_cast<float>(180.0 - params_35c[0])) *
                       params_35c[1] * facing_104 + related_39c->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(static_cast<float>(180.0 - params_35c[0])) *
                       params_35c[1] + related_39c->y_f0;
            if (params_35c[1] <= 100.0) FADE(5);
            break;
        case 7:
            advance_six(0);
            break;
        case 8:
            SCALE(scale_x_11c + D(0.2f));
            FADE(20);
            break;
        case 9:
            params_35c[1] = static_cast<float>(params_35c[1] - 0.5);
            if (params_35c[1] < 2.0f) params_35c[1] = 2.0f;
            rotation_12c += field_378;
            field_378 *= D(0.98f);
            SCALE(scale_x_11c + D(0.025f));
            MOVE();
            FADE(7);
            color_b_110 -= 7;
            color_g_111 -= 7;
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8 * D(0.2f);
            break;
        case 10:
        case 13:
            field_378 += 20.0;
            scale_x_11c = static_cast<float>(1.0 + (time_counter_144 % 2) * D(0.1f));
            scale_x_11c *= field_37c;
            field_37c = static_cast<float>(field_37c + D(0.2f));
            if (field_37c >= 1.0f) field_37c = 1.0f;
            advance_six(0);
            advance_phase(3);
            if (time_counter_144 >= 10) {
                SCALE(4.0f);
                field_378 = RND(256);
                next_sequence_block();
                return;
            }
            break;
        case 11:
        case 14:
            field_378 += 15.0;
            advance_six(0);
            advance_phase(3);
            scale_x_11c *= D(0.9f);
            scale_y_120 += D(0.1f);
            if (time_counter_144 >= 5)
                byte_194 = 0;
            else
                scale_x_11c -= D(0.005f);
            if (time_counter_144 >= 15) {
                FADE(20);
                color_b_110 -= 20;
                color_g_111 -= 20;
            }
            if (advance_frame()) --lifetime_34c; if (sequence_index_13e >= 10 && sequence_index_13e <= 14 && sequence_index_13e != 12) set_sprite_uv_size(field_378, 0.0f); if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 8) --lifetime_34c; return;
        case 12:
            if (related_39c == 0) RETIRE();
            if ((related_39c->sequence_index_13e == 11 || related_39c->sequence_index_13e == 14) &&
                related_39c->time_counter_144 >= 10) {
                SCALE(scale_x_11c * D(0.95f));
                FADE(10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            }
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (sequence_index_13e >= 10 && sequence_index_13e <= 14 && sequence_index_13e != 12)
            set_sprite_uv_size(field_378, 0.0f);
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 8)
            --lifetime_34c;
        return;

    case 822:
        if (field_190 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
            SCALE(field_378 + scale_x_11c);
            field_378 = static_cast<float>(field_378 - D(0.02f));
            if (field_378 <= 0.005f) field_378 = 0.005f;
            FADE(10);
            color_b_110 -= 10;
            color_g_111 -= 10;
            break;
        case 1:
            if (word_36c == 0) {
                if (emit_repeated(0, 1, 6)) RETIRE();
                rotation_12c = RND(360);
                if (owner_398->action_id_13c >= 550 && owner_398->action_id_13c <= 554) {
                    if (owner_398->sequence_index_13e == 2 && owner_398->frame_index_140 == 3) {
                        owner_398->dispatch_character_wave_handle(64);
                        if (owner_398->byte_7f4 != 0) {
                            float pkt[3];
                            pkt[0] = params_35c[3];
                            pkt[1] = 0;
                            pkt[2] = 6.0f;
                            SPAWN(822, 1, pkt, 3);
                            FLARE_FAN(822);
                            RETIRE();
                        } else {
                            float pkt[3];
                            pkt[0] = params_35c[3];
                            pkt[1] = 17.5f;
                            pkt[2] = 2.0f;
                            if (owner_398->skill_level_6af >= 2) pkt[2] = 3.0f;
                            if (owner_398->skill_level_6af >= 3) pkt[2] = 4.0f;
                            SPAWN(822, 1, pkt, 3);
                            pkt[2] = 0;
                            SPAWN(822, 1, pkt, 3);
                            FLARE_FAN(822);
                            RETIRE();
                        }
                    }
                    if (owner_398->sequence_index_13e >= 3) word_36c = 1;
                } else {
                    word_36c = 1;
                }
                if (scale_x_11c < 1.0f) {
                    scale_x_11c = static_cast<float>(scale_x_11c + D(0.1f));
                    if (scale_x_11c >= 1.0f) scale_x_11c = 1.0f;
                    scale_y_120 = scale_x_11c;
                }
            } else {
                SCALE(scale_x_11c * D(0.9f));
                FADE(15);
                color_b_110 -= 15;
                color_g_111 -= 15;
            }
            STEP();
            break;
        case 2:
        case 3:
        case 4:
            if (emit_repeated(0, 1, 6)) RETIRE();
            MOVE();
            advance_six(0);
            advance_phase(1);
            if (byte_194 <= 0) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 9.0f;
                SPAWN(822, 1, pkt, 3);
                RETIRE();
            }
            if (static_cast<unsigned>(selector_random_roll(100)) <= 25) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = RND(7) + 6.0;
                pkt[2] = 7.0f;
                SPAWN(800, 1, pkt, 3);
            }
            STEP();
            break;
        case 5:
            MOVE();
            params_35c[1] *= D(0.95f);
            FADE(6);
            color_b_110 -= 6;
            color_g_111 -= 6;
            SCALE(scale_x_11c * D(0.99f));
            STEP();
            break;
        case 6:
            field_378 -= 20.0;
            field_37c = static_cast<float>(field_37c + 45.0);
            if (word_36c == 0) {
                publish_bounds(-100, 80, static_cast<int>(field_37c), -80, static_cast<int>(params_35c[0]), 0, 0);
                rotation_12c = params_35c[0];
                advance_six(0);
                if (field_190 != 0) {
                    if (field_190 == 4) byte_194 = 0;
                    if (++word_36e >= 3) {
                        field_190 = 0;
                        word_36e = 0;
                    }
                }
                if (byte_194 <= 0) {
                    word_36c = 1;
                    return;
                }
                if (owner_398->action_id_13c > 549 && owner_398->action_id_13c < 555 &&
                    owner_398->sequence_index_13e != 3 &&
                    !(owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0)) {
                    if (emit_repeated(0, 1, 6)) RETIRE();
                } else {
                    word_36c = 1;
                    return;
                }
            } else {
                byte_194 = 0;
                scale_y_120 = static_cast<float>(scale_y_120 * D(0.85f));
                if (scale_y_120 <= 0.01f) RETIRE();
            }
            break;
        case 7:
            rotation_12c = RND(360);
            if (related_39c == 0) RETIRE();
            FOLLOW_BEAM_TIP();
            if (related_39c->word_36c != 0) {
                scale_x_11c = scale_y_120 = static_cast<float>(scale_y_120 * D(0.8f));
                if (scale_y_120 <= 0.01f) RETIRE();
            } else {
                SPARK_PAIR();
            }
            break;
        case 8:
            rotation_12c = RND(360);
            if (emit_repeated(0, 1, 4)) RETIRE();
            if (related_39c == 0) {
                SCALE(scale_x_11c * D(0.85f));
                if (scale_x_11c < 0.01f) RETIRE();
            } else {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
                if (related_39c->word_36c != 0) {
                    SCALE(scale_x_11c * D(0.85f));
                    if (scale_x_11c < 0.01f) RETIRE();
                } else {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(15) + 10.0;
                    pkt[2] = 3;
                    SPAWN(803, 1, pkt, 3);
                }
            }
            break;
        case 9:
            SCALE(scale_x_11c * D(0.95f));
            FADE(15);
            break;
        case 10:
            SCALE(scale_x_11c + D(0.05f));
            FADE(10);
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (sequence_index_13e == 6) setup_hitbox_bounds(field_378, 0.0f, field_37c, 256.0f);
        if ((time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) ||
            (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 4) ||
            (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 5))
            --lifetime_34c;
        return;

    case 825:
        switch (sequence_index_13e) {
        case 0: {
            float const muzzle_x = static_cast<float>(owner_398->frame_158->offset_x_98) * owner_398->facing_104;
            float const muzzle_y = static_cast<float>(owner_398->frame_158->offset_y_9c);
            if (owner_398->action_id_13c < 560 || owner_398->action_id_13c > 563) RETIRE();
            field_378 = owner_398->field_7ec - 90.0;
            if (time_counter_144 * 5 >= 5) {
                params_35c[1] = 120.0f;
                int shots = 0;
                if (owner_398->skill_level_6a7 >= 1) shots = 1;
                if (owner_398->skill_level_6a7 >= 3) shots = 2;
                if (owner_398->skill_level_6a7 >= 4) shots = 3;
                if (owner_398->sequence_index_13e == 1 ||
                    (owner_398->sequence_index_13e == 2 && word_36c < shots)) {
                    if (time_counter_144 % 7 == 0) {
                        float pkt[3];
                        pkt[0] = params_35c[0] + field_378;
                        pkt[1] = 0;
                        pkt[2] = 1.0f;
                        SPAWN(825, 1, pkt, 3);
                        owner_398->dispatch_character_wave_handle(61);
                        if (sequence_index_13e == 2) ++word_374;
                        if (owner_398->sequence_index_13e == 2) ++word_36c;
                    }
                } else {
                    SCALE(scale_x_11c * D(0.85f));
                    FADE(15);
                    color_b_110 -= 15;
                }
            } else {
                params_35c[1] = static_cast<float>(
                    lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 5.0)) * 120.0);
            }
            x_ec = (lookup_orientation_cosine_quantized_abs(static_cast<float>(-field_378 - params_35c[0])) *
                        params_35c[1] + muzzle_x) * facing_104 + owner_398->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(static_cast<float>(-field_378 - params_35c[0])) *
                       params_35c[1] + (owner_398->y_f0 - muzzle_y);
            break;
        }
        case 1:
            if (emit_repeated(0, 0, 2)) RETIRE();
            if (time_counter_144 >= 30) {
                float pkt[3];
                pkt[0] = params_35c[0];
                pkt[1] = 2.0f;
                pkt[2] = 2.0f;
                if (owner_398->skill_level_6a7 >= 2) pkt[2] = 4.0f;
                SPAWN(825, 1, pkt, 3);
                owner_398->dispatch_character_wave_handle(67);
                RETIRE();
            }
            break;
        case 2:
        case 4:
            if (emit_repeated(0, 0, 2)) RETIRE();
            SCALE(lookup_orientation_sine(time_counter_144 * 6) * D(0.3f) + 1.0);
            MOVE();
            params_35c[1] += 0.75;
            if (time_counter_144 <= (owner_398->skill_level_6a7 + 3) * 10 && field_190 == 0) {
                STEP();
                break;
            }
            if (field_190 != 0) owner_398->dispatch_character_wave_handle(1);
            select_sequence(3);
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 0.0f;
            SCALE(1.0f);
            return;
        case 3:
            SCALE(scale_x_11c * D(0.98f));
            if (time_counter_144 >= 4) FADE(12);
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 4)
            --lifetime_34c;
        return;

    case 826:
        switch (sequence_index_13e) {
        case 0: {
            if (emit_repeated(0, 2, 5)) RETIRE();
            rotation_12c += 4.0;
            float duration = 120.0f;
            if (owner_398->skill_level_6ab >= 1) duration = 180.0f;
            if (owner_398->skill_level_6ab >= 3) duration = 240.0f;
            if (owner_398->skill_level_6ab >= 4) duration = 300.0f;
            float delta_x = owner_398->x_ec - field_378;
            float const delta_y = static_cast<float>(owner_398->y_f0 + 125.0 - field_37c);
            float distance = sqrt_float_value(static_cast<float>(delta_x * delta_x + delta_y * delta_y));
            if (distance > 60.0) distance = 60.0f;
            delta_x = atan2_degrees(delta_y, static_cast<float>(facing_104 * delta_x));
            double const step = distance * 0.5;
            field_378 += lookup_orientation_cosine_quantized_abs(delta_x) * step * facing_104;
            field_37c += lookup_orientation_sine_quantized_abs(delta_x) * step;
            field_380 += 3.0;
            field_384 += 5.0;
            field_388 += 4.75;
            if (field_384 >= 175.0f) field_384 = 175.0f;
            x_ec = lookup_orientation_cosine_quantized_abs(static_cast<float>(params_35c[1] + field_380)) *
                       field_384 * facing_104 + field_378;
            y_f0 = lookup_orientation_sine_quantized_abs(static_cast<float>(params_35c[1] + field_380)) *
                       field_384 * 0.25 + field_37c;
            if (lookup_orientation_sine_quantized_abs(static_cast<float>(params_35c[1] + field_380)) > 0.0f)
                byte_358 = -1;
            else
                byte_358 = 1;
            if (time_counter_144 % 45 == 0) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 1.0f;
                spawn_parented(826, x_ec, y_f0, facing_104, 1, pkt, 3);
            }
            if (time_counter_144 % 3 == 0) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 4.0f;
                SPAWN(826, byte_358, pkt, 3);
            }
            if (time_counter_144 >= duration || byte_194 <= 0) {
                float pkt[3];
                for (int n = 0; n < 7; ++n) {
                    pkt[0] = RND(360);
                    pkt[1] = RND(8) + 4.0;
                    pkt[2] = 2.0f;
                    spawn_unparented(826,
                                     lookup_orientation_cosine_quantized_abs(-pkt[0]) * (pkt[1] * 2.0f) *
                                             facing_104 + x_ec,
                                     lookup_orientation_sine_quantized_abs(-pkt[0]) * pkt[1] + y_f0, facing_104, 1,
                                     pkt, 3);
                }
                RETIRE();
            }
            break;
        }
        case 1:
            if (related_39c != 0) FOLLOW_RELATED();
            SCALE(scale_x_11c + D(0.05f));
            FADE(5);
            break;
        case 2:
            MOVE();
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.94f));
            if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
            if (time_counter_144 >= 45) FADE(5);
            STEP();
            break;
        case 3:
            rotation_12c = RND(360);
            if (word_36c == 0) {
                x_ec = owner_398->x_ec;
                y_f0 = owner_398->y_f0 + 125.0;
                SCALE(scale_x_11c + D(0.08f));
                if (owner_398->action_id_13c >= 565 && owner_398->action_id_13c <= 569) {
                    if (owner_398->sequence_index_13e >= 1) word_36c = 1;
                } else {
                    word_36c = 1;
                }
            } else {
                SCALE(scale_x_11c + D(0.2f));
                FADE(35);
            }
            break;
        case 4:
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        }
        if (advance_frame()) --lifetime_34c;
        return;

    case 827:
        switch (sequence_index_13e) {
        case 0:
            rotation_12c = static_cast<float>(rotation_12c + 2.0);
            if (word_36e == 0) {
                if (time_counter_144 % 10 == 0) {
                    float pkt[3];
                    pkt[0] = rotation_12c;
                    pkt[1] = 0;
                    pkt[2] = 7.0f;
                    SPAWN(827, 1, pkt, 3);
                }
                if (emit_repeated(0, 3, 5)) RETIRE();
                if (word_36c != 0) {
                    ++word_36c;
                    if (word_36c % (8 - owner_398->skill_level_6af) == 2) {
                        float pkt[3];
                        float const aim = -atan2_degrees(
                            static_cast<float>(owner_398->y_f0 + 140.0 - y_f0),
                            static_cast<float>((owner_398->facing_104 * 10 + owner_398->x_ec - x_ec) * facing_104));
                        pkt[0] = static_cast<float>(aim + 180.0);
                        pkt[1] = 25.0f;
                        pkt[2] = 1.0f;
                        SPAWN(827, 1, pkt, 3);
                        pkt[1] = 0.25f;
                        pkt[2] = 3.0f;
                        SPAWN(827, 1, pkt, 3);
                        owner_398->dispatch_character_wave_handle(66);
                    }
                    if (word_36c >= 60) word_36e = 1;
                } else {
                    if ((owner_398->action_id_13c == 571 || owner_398->action_id_13c == 573) &&
                        owner_398->sequence_index_13e == 1)
                        word_36c = 1;
                    if (time_counter_144 >= 420) word_36e = 1;
                }
            } else {
                FADE(7);
            }
            break;
        case 1:
            if (emit_repeated(0, 0, 3)) RETIRE();
            if (field_190 != 0) {
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                next_sequence_block();
                release_secondary();
                return;
            }
            MOVE();
            STEP();
            if (x_ec < -100.0 || x_ec > 1380.0f || y_f0 < -300.0f || y_f0 > 1000.0) RETIRE();
            break;
        case 2:
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 3:
        case 5:
            SCALE(scale_x_11c + params_35c[1]);
            params_35c[1] = static_cast<float>(params_35c[1] - D(0.02f));
            if (params_35c[1] <= 0.02f) params_35c[1] = 0.02f;
            FADE(15);
            break;
        case 4:
            if (owner_398->action_id_13c < 570 || owner_398->action_id_13c > 573) RETIRE();
            if (owner_398->sequence_index_13e != 0) RETIRE();
            x_ec = owner_398->frame_158->offset_x_98 * owner_398->facing_104 + owner_398->x_ec;
            y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c;
            break;
        case 6:
            if (related_39c != 0) {
                if (color_a_113 <= 235)
                    color_a_113 += 20;
                else
                    color_a_113 = 255;
                rotation_12c -= 5.0;
                if (related_39c->word_36c > 0)
                    rotation_y_128 += facing_104;
                else
                    rotation_y_128 += facing_104;
                rotation_x_124 += 1.0;
                FOLLOW_RELATED();
            } else {
                rotation_12c -= 5.0;
                rotation_y_128 += facing_104;
                rotation_x_124 += 1.0;
                SCALE(scale_x_11c * D(0.98f));
                FADE(10);
            }
            break;
        case 7:
            SCALE(scale_x_11c + D(0.015f));
            FADE(10);
            break;
        }
        FRAME_EXIT();

    case 848:
        switch (sequence_index_13e) {
        case 0:
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0;
            if (owner_398->action_id_13c != 322 && owner_398->action_id_13c != 418 &&
                owner_398->action_id_13c != 696)
                RETIRE();
            break;
        case 1:
            if (owner_398->action_id_13c != 306 && owner_398->action_id_13c != 408) RETIRE();
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0;
            facing_104 = owner_398->facing_104;
            break;
        case 2:
            MOVE();
            params_35c[1] = static_cast<float>(params_35c[1] - 0.5);
            if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8 * 0.25;
            rotation_12c += field_37c;
            SCALE(scale_x_11c + D(0.02f));
            if (time_counter_144 >= 0) {
                if (color_a_113 > 5)
                    color_a_113 -= 5;
                else
                    RETIRE();
            }
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8 * 0.25;
            break;
        case 3:
            if (owner_398->action_id_13c != 307) RETIRE();
            if (owner_398->sequence_index_13e != 1) RETIRE();
            x_ec = owner_398->velocity_x_f4 * facing_104 + owner_398->x_ec;
            y_f0 = owner_398->velocity_y_f8 + owner_398->y_f0;
            facing_104 = owner_398->facing_104;
            break;
        case 4:
            advance_six(0);
            if (field_190 != 0) owner_398->field_190 = field_190;
            if (owner_398->action_id_13c != 308) RETIRE();
            if (owner_398->sequence_index_13e != 0 &&
                (owner_398->sequence_index_13e >= 5 ||
                 (owner_398->sequence_index_13e == 6 && owner_398->frame_index_140 <= 4))) {
                x_ec = owner_398->velocity_x_f4 * facing_104 + owner_398->x_ec;
                y_f0 = owner_398->velocity_y_f8 + owner_398->y_f0;
                facing_104 = owner_398->facing_104;
            } else {
                RETIRE();
            }
            break;
        }
        if (owner_398->hit_stop_196 != 0) return;
        if (advance_frame()) --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1)
            --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2)
            --lifetime_34c;
        if (sequence_index_13e == 1) {
            if (frame_timer_142 == 0 && frame_index_140 == 3) DUST_PUFF();
            if (frame_timer_142 == 0 && frame_index_140 == 4) DUST_PUFF();
            if (frame_timer_142 == 0 && frame_index_140 == 5) DUST_PUFF();
            if (frame_timer_142 == 0 && frame_index_140 == 6) DUST_PUFF();
        }
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 5)
            --lifetime_34c;
        return;

    case 849:
        if (sequence_index_13e == 0) {
            x_ec = facing_104 * 109 + owner_398->x_ec;
            y_f0 = owner_398->y_f0 + 84.0;
            if (owner_398->action_id_13c != 500) RETIRE();
            if (owner_398->sequence_index_13e != 1) RETIRE();
        }
        if (sequence_index_13e == 1) {
            x_ec = facing_104 * 61 + owner_398->x_ec;
            y_f0 = owner_398->y_f0 + 232.0;
            if (owner_398->action_id_13c != 520 && owner_398->action_id_13c != 521) RETIRE();
            if (owner_398->sequence_index_13e != 1) RETIRE();
        }
        if (sequence_index_13e == 2) {
            x_ec = facing_104 * 61 + owner_398->x_ec;
            y_f0 = owner_398->y_f0 + 232.0;
            if (owner_398->action_id_13c != 606) RETIRE();
            if (owner_398->sequence_index_13e != 1) RETIRE();
        }
        if (sequence_index_13e == 3 || sequence_index_13e == 4 || sequence_index_13e == 5) {
            skill_index_18c = 5;
            if (field_190 == 6) {
                byte_194 += 1;
                field_190 = 0;
            }
            if (field_190 != 0) {
                if (++word_36c > 5) {
                    field_190 = 0;
                    word_36c = 0;
                }
            }
            position_relative(38, 54);
            if (!(owner_398->action_id_13c == 525 && owner_398->sequence_index_13e == 1) &&
                !(owner_398->action_id_13c == 526 && owner_398->sequence_index_13e == 1))
                RETIRE();
        }
        if (owner_398->hit_stop_196 != 0) return;
        FRAME_EXIT();

    case 850:
        switch (sequence_index_13e) {
        case 1:
            if (x_ec > 1880.0 || x_ec < -600.0f || y_f0 < -600.0f) RETIRE();
            if (time_counter_144 % 5 == 0) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 2.0f;
                spawn_unparented(850, static_cast<float>(RND(150) + x_ec - 75.0),
                                 static_cast<float>(RND(200) + y_f0 - 100.0), facing_104, 1, pkt, 3);
            }
            if (time_counter_144 % 2 == 0) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 5.0f;
                spawn_unparented(850, static_cast<float>(RND(400) + x_ec - 200.0),
                                 static_cast<float>(RND(400) + y_f0 - 200.0), facing_104, 1, pkt, 3);
            }
            params_35c[1] = static_cast<float>(params_35c[1] + 0.5);
            MOVE();
            STEP();
            break;
        case 2:
            scale_x_11c = scale_y_120 = static_cast<float>(scale_y_120 * D(0.8f));
            break;
        case 3:
            SCALE(scale_x_11c * D(0.95f));
            if (time_counter_144 >= 12) {
                byte_194 = 0;
                FADE(10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            } else {
                publish_bounds(static_cast<int>(scale_x_11c) * -130, static_cast<int>(scale_y_120) * 130,
                               static_cast<int>(scale_x_11c) * 130, static_cast<int>(scale_y_120) * -130, 0, 0, 0);
                advance_six(0);
            }
            break;
        case 4:
            scale_y_120 += D(0.2f);
            scale_x_11c += D(0.2f);
            rotation_12c += 3.0;
            break;
        case 5:
            scale_y_120 += D(0.05f);
            scale_x_11c += D(0.05f);
            rotation_12c += field_378;
            velocity_x_f4 = static_cast<float>(velocity_x_f4 + 0.5);
            if (velocity_x_f4 > 10.0f) velocity_x_f4 = 10.0f;
            x_ec += facing_104 * velocity_x_f4;
            break;
        case 6:
            scale_y_120 += D(0.025f);
            scale_x_11c += D(0.025f);
            FADE(10);
            color_b_110 -= 10;
            color_g_111 -= 10;
            break;
        case 7:
            if (x_ec > 1880.0 || x_ec < -600.0f || y_f0 < -600.0f) RETIRE();
            if (time_counter_144 % 2 == 0) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 5.0f;
                spawn_unparented(850, RND_SPREAD(200, 100) * scale_x_11c + x_ec,
                                 RND_SPREAD(200, 100) * scale_y_120 + y_f0, facing_104, 1, pkt, 3);
            }
            if (time_counter_144 % 3 == 0) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 4.0f;
                spawn_unparented(802, RND_SPREAD(300, 150) * scale_x_11c + x_ec,
                                 RND_SPREAD(300, 150) * scale_y_120 + y_f0, facing_104, 1, pkt, 3);
            }
            if (time_counter_144 % 2 == 0) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = params_35c[0];
                pkt[2] = 3.0f;
                SPAWN(802, 1, pkt, 3);
            }
            publish_bounds(static_cast<int>(scale_x_11c) * -48, static_cast<int>(scale_y_120) * 48,
                           static_cast<int>(scale_x_11c) * 48, static_cast<int>(scale_y_120) * -48, 0, 0, 0);
            advance_six(0);
            if (field_190 != 0) {
                if (++word_36c >= 5) {
                    word_36c = 0;
                    field_190 = 0;
                }
            }
            if (byte_194 <= 0) {
                SCALE(scale_x_11c * D(0.92f));
                params_35c[1] *= D(0.9f);
                FADE(10);
                color_g_111 -= 10;
                color_b_110 -= 10;
            } else {
                SCALE(scale_x_11c + field_378);
                field_378 = static_cast<float>(field_378 - D(0.01f));
                if (field_378 <= 0.005f) field_378 = 0.005f;
                params_35c[1] += 0.5;
            }
            MOVE();
            STEP();
            break;
        case 8:
            SCALE(scale_x_11c * D(0.98f));
            FADE(4);
            color_g_111 -= 4;
            color_b_110 -= 4;
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.99f));
            MOVE();
            STEP();
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) {
            publish_bounds(static_cast<int>(scale_x_11c) * -130, static_cast<int>(scale_y_120) * 130,
                           static_cast<int>(scale_x_11c) * 130, static_cast<int>(scale_y_120) * -130, 0, 0, 0);
            SCALE(RND(75) * D(0.01f) + 1.0);
            owner_398->dispatch_character_wave_handle(100);
            float pkt[3];
            pkt[0] = 0;
            pkt[1] = 0;
            pkt[2] = 4.0f;
            SPAWN(850, 1, pkt, 3);
        }
        if ((time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 5) ||
            (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 6))
            --lifetime_34c;
        return;

    case 851:
        switch (sequence_index_13e) {
        case 0:
            if (owner_398->action_id_13c == 601 && owner_398->sequence_index_13e < 3 && word_36c == 0) {
                x_ec = facing_104 * 122 + owner_398->x_ec;
                y_f0 = static_cast<float>(owner_398->y_f0 + 138.0);
                if (owner_398->sequence_index_13e == 1) {
                    SCALE(scale_x_11c + D(0.01f));
                } else {
                    if (time_counter_144 % 20 == 0) {
                        float pkt[3];
                        pkt[0] = 0;
                        pkt[1] = 0;
                        pkt[2] = 1.0f;
                        spawn_parented(851, x_ec, y_f0, facing_104, 1, pkt, 3);
                    }
                    SCALE(1.0f);
                }
            } else {
                word_36c = 1;
            }
            if (word_36c != 0) {
                SCALE(scale_x_11c * D(0.9f));
                FADE(5);
                color_b_110 -= 5;
                color_g_111 -= 5;
            }
            break;
        case 1:
            if (related_39c == 0) RETIRE();
            if (related_39c->word_36c == 0) {
                FOLLOW_RELATED();
                SCALE(scale_x_11c + D(0.1f));
            }
            FADE(5);
            color_b_110 -= 5;
            color_g_111 -= 5;
            break;
        case 2:
            scale_x_11c = scale_y_120 = static_cast<float>(scale_y_120 * D(0.8f));
            break;
        case 3:
            if (time_counter_144 < 90 && byte_194 != 0) {
                scale_x_11c = static_cast<float>(scale_x_11c * D(1.02f));
                publish_bounds(static_cast<int>(scale_x_11c) * -130, static_cast<int>(scale_y_120) * 130,
                               static_cast<int>(scale_x_11c) * 130, static_cast<int>(scale_y_120) * -130, 0, 0, 0);
                advance_six(0);
            } else {
                byte_194 = 0;
                scale_x_11c *= D(0.98f);
                FADE(5);
                color_b_110 -= 5;
                color_g_111 -= 5;
            }
            scale_y_120 = scale_x_11c;
            velocity_x_f4 = static_cast<float>(velocity_x_f4 + 1.0);
            x_ec += facing_104 * velocity_x_f4;
            if (x_ec > 1880.0 || x_ec < -600.0f) RETIRE();
            break;
        case 4:
            scale_y_120 += D(0.2f);
            scale_x_11c += D(0.2f);
            rotation_12c += 3.0;
            break;
        case 5:
            scale_y_120 += D(0.05f);
            scale_x_11c += D(0.05f);
            rotation_12c += field_378;
            velocity_x_f4 = static_cast<float>(velocity_x_f4 + 1.5);
            if (velocity_x_f4 > 15.0) velocity_x_f4 = 15.0f;
            x_ec += facing_104 * velocity_x_f4;
            break;
        case 6:
            scale_y_120 += D(0.2f);
            scale_x_11c += D(0.2f);
            FADE(20);
            color_b_110 -= 20;
            color_g_111 -= 20;
            break;
        case 7:
            if (owner_398->action_id_13c != 601) RETIRE();
            facing_104 = owner_398->facing_104;
            x_ec = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec;
            y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c;
            if (time_counter_144 <= 30) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = RND(250) + 100.0;
                pkt[2] = 9.0f;
                spawn_parented(851, x_ec, y_f0, facing_104, 1, pkt, 3);
            }
            SCALE(scale_x_11c + params_35c[1]);
            params_35c[1] = static_cast<float>(params_35c[1] - D(0.1f));
            if (params_35c[1] <= D(0.025f)) params_35c[1] = 0.025f;
            if (owner_398->sequence_index_13e == 2) {
                byte_194 = 1;
                params_35c[1] = 0.5f;
                select_sequence(10);
                return;
            }
            break;
        case 8:
            if (owner_398->action_id_13c != 601) RETIRE();
            if (word_36c == 0) {
                if (related_39c != 0) {
                    FOLLOW_RELATED();
                    scale_x_11c = related_39c->scale_x_11c;
                    scale_y_120 = related_39c->scale_y_120;
                    if (related_39c->sequence_index_13e == 10) word_36c = 1;
                }
            } else {
                word_360 = 0;
                SCALE(scale_x_11c + D(0.2f));
                FADE(15);
            }
            break;
        case 9:
            if (owner_398->action_id_13c != 601) RETIRE();
            if (related_39c != 0) {
                if (related_39c->sequence_index_13e != 7) RETIRE();
                x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] * facing_104 +
                       related_39c->x_ec;
                y_f0 = related_39c->y_f0 -
                       lookup_orientation_sine_quantized_abs(-params_35c[0]) * params_35c[1];
                params_35c[1] *= D(0.98f);
            }
            SCALE(scale_x_11c * D(0.9f));
            FADE(8);
            break;
        case 10:
            word_360 = 0;
            if (owner_398->action_id_13c != 601 || owner_398->sequence_index_13e >= 3) word_36c = 1;
            if (word_36c == 0) {
                publish_bounds(static_cast<int>(scale_x_11c) * -60, static_cast<int>(scale_y_120) * 48,
                               static_cast<int>(scale_x_11c) * 60, static_cast<int>(scale_y_120) * -48, 0, 0, 0);
                advance_six(0);
                advance_phase(0);
                if (field_190 != 0) {
                    if (++word_36e >= 4) {
                        word_36e = 0;
                        field_190 = 0;
                        byte_194 = 1;
                    }
                }
                scale_x_11c += params_35c[1] * 3.0;
                scale_y_120 += params_35c[1] * 3.0;
                x_ec = (owner_398->frame_158->offset_x_98 + scale_x_11c * 60.0) * facing_104 + owner_398->x_ec;
                y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c;
                params_35c[1] = static_cast<float>(params_35c[1] - D(0.05f));
                if (params_35c[1] <= D(0.05f)) params_35c[1] = 0.05f;
            } else {
                byte_194 = 0;
                FADE(8);
                color_g_111 -= 8;
                color_b_110 -= 8;
            }
            break;
        case 11:
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.9f));
            MOVE();
            scale_x_11c *= D(0.95f);
            scale_y_120 *= D(0.95f);
            FADE(8);
            STEP();
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) {
            publish_bounds(static_cast<int>(scale_x_11c) * -130, static_cast<int>(scale_y_120) * 130,
                           static_cast<int>(scale_x_11c) * 130, static_cast<int>(scale_y_120) * -130, 0, 0, 0);
            SCALE(RND(50) * D(0.01f) + 0.5);
            velocity_x_f4 = 10.0f;
            owner_398->dispatch_character_wave_handle(100);
            float pkt[3];
            pkt[0] = 0;
            pkt[1] = 0;
            pkt[2] = 4.0f;
            SPAWN(851, 1, pkt, 3);
        }
        if ((time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 5) ||
            (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 6))
            --lifetime_34c;
        return;

    case 852:
        if (sequence_index_13e == 0) {
            advance_six(0);
            if (scale_y_120 < 1.5f) {
                scale_y_120 += 0.25;
            } else if (time_counter_144 % 3 == 0) {
                byte_194 = 1;
                field_190 = 0;
            }
            x_ec = facing_104 * 25 + owner_398->x_ec;
            y_f0 = owner_398->y_f0 + 150.0;
            if (owner_398->action_id_13c != 602 || owner_398->sequence_index_13e != 1) next_sequence_block();
            if (time_counter_144 > 90) next_sequence_block();
            scale_y_120 += D(0.001f);
        }
        if (sequence_index_13e == 1) {
            scale_y_120 *= 0.75;
            scale_x_11c += D(0.2f);
            if (time_counter_144 == 40) RETIRE();
            motion_004.set_components(-30.0f, 10.0f);
            STEP();
        }
        if (sequence_index_13e == 2) {
            x_ec = facing_104 * 25 + owner_398->x_ec;
            y_f0 = owner_398->y_f0 + 150.0;
            if (owner_398->action_id_13c != 602 || owner_398->sequence_index_13e != 1) next_sequence_block();
            if (time_counter_144 > 70) next_sequence_block();
        }
        if (sequence_index_13e == 3) {
            scale_y_120 -= D(0.01f);
            scale_x_11c -= D(0.01f);
            if (color_a_113 > 10)
                color_a_113 -= 10;
            else
                RETIRE();
        }
        if (sequence_index_13e == 4) {
            x_ec = facing_104 * 25 + owner_398->x_ec;
            y_f0 = owner_398->y_f0 + 150.0;
            scale_y_120 += D(0.15f);
            scale_x_11c += D(0.15f);
            if (color_a_113 > 20)
                color_a_113 -= 20;
            else
                RETIRE();
        }
        if (sequence_index_13e == 5) {
            motion_004.set_components(-30.0f, 60.0f);
            STEP();
            rotation_12c += 30.0;
            scale_y_120 += D(0.4f);
            scale_x_11c += D(0.4f);
            if (color_a_113 > 20)
                color_a_113 -= 20;
            else
                RETIRE();
        }
        FRAME_EXIT();

    case 853:
        switch (sequence_index_13e) {
        case 2:
            if (word_36c == 0) {
                advance_six(0);
                if (related_39c != 0) {
                    word_360 = related_39c->word_360;
                    if (field_190 == 0 && related_39c->word_370 > 0) field_190 = 1;
                    if (field_190 != 0 && related_39c->word_370 == 0) field_190 = 0;
                    related_39c->field_190 = field_190;
                    float const angle = static_cast<float>(related_39c->field_378 + params_35c[0]);
                    field_378 = angle;
                    params_35c[1] += field_37c;
                    field_37c = static_cast<float>(field_37c - D(0.3f));
                    if (field_37c < 0.0f) field_37c = 0.0f;
                    field_380 = lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 6.0)) *
                                    D(0.15f) + 1.0;
                    x_ec = lookup_orientation_cosine_quantized_abs(-angle) *
                               (params_35c[1] * facing_104 * field_380) + related_39c->x_ec;
                    y_f0 = lookup_orientation_sine_quantized_abs(-angle) *
                               (params_35c[1] * facing_104 * field_380) + related_39c->y_f0;
                    color_g_111 = static_cast<unsigned char>(
                        lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 2.0 + angle)) *
                            127.0 + 127.0);
                    color_b_110 = static_cast<unsigned char>(
                        lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 2.0 + angle)) *
                            127.0 + 127.0);
                    SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(angle * 2.0)) * D(0.1f) + 1.0);
                    if (related_39c->word_36c == 1 && word_36e == 0) {
                        byte_194 = 99;
                        word_36e = 1;
                    }
                } else {
                    word_36c = 1;
                }
            } else {
                word_360 = 0;
                byte_194 = 0;
                SCALE(scale_x_11c * D(0.98f));
                FADE(10);
            }
            break;
        case 1:
            if (word_36c == 0) {
                if (related_39c == 0) RETIRE();
                word_360 = related_39c->word_360;
                FOLLOW_RELATED();
                float const phase = related_39c->field_378;
                rotation_x_124 = (time_counter_144 * D(0.6f)) + phase * 2.0;
                rotation_y_128 = time_counter_144 * D(0.6f) + phase;
                color_g_111 = static_cast<unsigned char>(
                    lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 2.0 + phase * 3.0)) *
                        127.0 + 127.0);
                color_b_110 = static_cast<unsigned char>(
                    lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 2.0 + phase * 3.0)) *
                        127.0 + 127.0);
                if (related_39c->word_36c != 0) word_36c = 1;
            } else {
                word_360 = 0;
                FADE(20);
            }
            break;
        case 0:
            MOVE();
            field_378 += 6.0;
            if (word_36c == 0) {
                if (owner_398->action_id_13c != 603 && owner_398->action_id_13c != 653) RETIRE();
                if (owner_398->sequence_index_13e == 3 && owner_398->frame_index_140 == 2) {
                    word_36c = 1;
                    float angle = -atan2_degrees(
                        static_cast<float>(target_170->y_f0 + 100.0 - y_f0),
                        static_cast<float>((target_170->x_ec - x_ec) * facing_104));
                    if (angle < -20.0f)
                        angle = -20.0f;
                    else if (angle > 20.0f)
                        angle = 20.0f;
                    params_35c[0] = angle;
                    params_35c[1] = 30.0f;
                    word_360 = 0;
                }
            }
            if (word_36c == 1) {
                if (owner_398->action_id_13c != 603 && owner_398->action_id_13c != 653 &&
                    owner_398->action_id_13c >= 600 && owner_398->action_id_13c <= 689)
                    RETIRE();
                params_35c[1] = static_cast<float>(params_35c[1] - 0.5);
                if (params_35c[1] <= 0.0f && word_36e == 0) {
                    word_36e = 1;
                    turn_heading(180.0f, 60.0f, 100.0f);
                }
            }
            if (field_190 != 0 && word_370 <= 0) word_370 = 15;
            word_370 += -1;
            STEP();
            break;
        }
        if (advance_frame()) --lifetime_34c;
        return;

    case 854:
        switch (sequence_index_13e) {
        case 0:
            if (word_36e == 0) {
                advance_six(0);
                advance_phase(0);
                if (field_190 != 0 && ++word_372 >= 15) {
                    word_372 = 0;
                    field_190 = 0;
                    byte_194 = 1;
                }
                if (field_380 < 1.0f) {
                    field_380 = static_cast<float>(field_380 + D(0.1f));
                    if (field_380 > 1.0f) {
                        field_380 = 1.0f;
                        byte_194 = 99;
                    }
                }
                SCALE((lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 4.0)) * D(0.1f) +
                       1.0) * field_380);
                params_35c[0] += field_378;
                field_378 = static_cast<float>(field_378 + D(0.05f));
                if (field_378 >= 10.0f) field_378 = 10.0f;
                word_36c += 2;
                if (word_36c > 90) word_36c = 90;
                field_37c = lookup_orientation_sine_quantized_abs(static_cast<float>(word_36c)) * 270.0;
                field_384 += field_388;
                field_388 += D(0.05f);
                x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * field_37c * facing_104 +
                       owner_398->x_ec;
                y_f0 = owner_398->y_f0 + 100.0 -
                       lookup_orientation_sine_quantized_abs(-params_35c[0]) * field_37c * D(0.15f) + field_384;
                if (lookup_orientation_sine_quantized_abs(params_35c[0]) > 0.0f)
                    byte_358 = -1;
                else
                    byte_358 = 1;
                if (owner_398->action_id_13c != 604 || owner_398->sequence_index_13e > 2) word_36e = 1;
                if (time_counter_144 % 20 == 0) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 1.0f;
                    spawn_parented(854, x_ec, y_f0, facing_104, byte_358, pkt, 3);
                }
            } else {
                byte_194 = 0;
                SCALE(scale_x_11c * D(0.8f));
                FADE(5);
                color_b_110 -= 5;
                color_g_111 -= 5;
            }
            break;
        case 1:
            SCALE(scale_x_11c + D(0.03f));
            FADE(5);
            color_b_110 -= 5;
            color_g_111 -= 5;
            if (related_39c == 0) RETIRE();
            FOLLOW_RELATED();
            byte_358 = related_39c->byte_358;
            if (related_39c->word_36e != 0) RETIRE();
            break;
        case 2:
            rotation_12c += 3.0;
            if (owner_398->action_id_13c != 604) RETIRE();
            if (owner_398->sequence_index_13e > 2) word_36e = 1;
            if (word_36e == 0) {
                if (scale_x_11c < 1.0f) SCALE(scale_x_11c + D(0.025f));
                x_ec = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec;
                y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c;
            } else {
                SCALE(scale_x_11c * D(0.98f));
                FADE(5);
                color_b_110 -= 5;
                color_g_111 -= 5;
            }
            break;
        case 3:
            rotation_12c -= 3.0;
            if (owner_398->action_id_13c != 604) RETIRE();
            if (owner_398->sequence_index_13e > 2) word_36e = 1;
            if (word_36e == 0) {
                if (scale_x_11c < 1.0f) SCALE(scale_x_11c + D(0.025f));
                x_ec = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec;
                y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c;
            } else {
                SCALE(scale_x_11c * D(0.98f));
                FADE(10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            }
            break;
        case 4:
            rotation_12c = RND(360);
            if (owner_398->action_id_13c != 604) RETIRE();
            if (owner_398->sequence_index_13e > 2) word_36e = 1;
            if (word_36e == 0) {
                x_ec = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec;
                y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c;
            } else {
                SCALE(scale_x_11c * D(0.95f));
                FADE(10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            }
            break;
        case 5:
            if (word_36e == 0) {
                advance_six(0);
                advance_phase(0);
                if (field_190 != 0 && ++word_372 >= 15) {
                    word_372 = 0;
                    field_190 = 0;
                }
                if (field_380 < 1.0f) {
                    field_380 = static_cast<float>(field_380 + D(0.1f));
                    if (field_380 > 1.0f) {
                        field_380 = 1.0f;
                        byte_194 = 99;
                    }
                }
                SCALE((lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 4.0)) * D(0.1f) +
                       1.0) * field_380);
                params_35c[0] -= field_378;
                field_378 = static_cast<float>(field_378 + D(0.05f));
                if (field_378 >= 8.0f) field_378 = 8.0f;
                word_36c += 2;
                if (word_36c > 90) word_36c = 90;
                field_37c = lookup_orientation_sine_quantized_abs(static_cast<float>(word_36c)) * 450.0;
                field_384 += field_388;
                field_388 += D(0.05f);
                x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * field_37c * facing_104 +
                       owner_398->x_ec;
                y_f0 = owner_398->y_f0 + 100.0 -
                       lookup_orientation_sine_quantized_abs(-params_35c[0]) * field_37c * D(0.15f) + field_384;
                if (lookup_orientation_sine_quantized_abs(params_35c[0]) > 0.0f)
                    byte_358 = -1;
                else
                    byte_358 = 1;
                if (owner_398->action_id_13c != 604 || owner_398->sequence_index_13e > 2) word_36e = 1;
                if (time_counter_144 % 20 == 0) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 1.0f;
                    spawn_parented(854, x_ec, y_f0, facing_104, byte_358, pkt, 3);
                }
            } else {
                byte_194 = 0;
                SCALE(scale_x_11c * D(0.8f));
                FADE(5);
                color_b_110 -= 5;
                color_g_111 -= 5;
            }
            break;
        }
        FRAME_EXIT();

    case 855:
        switch (sequence_index_13e) {
        case 0:
            rotation_12c = field_37c + rotation_12c;
            aux_154->field_e8 = x_ec;
            if (word_36c == 0) {
                if (owner_398->action_id_13c != 605 && owner_398->action_id_13c != 655) {
                    word_36c = 2;
                    return;
                }
                x_ec = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec;
                y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c + field_378;
                scale_x_11c += params_35c[1];
                params_35c[1] = static_cast<float>(params_35c[1] - D(0.065f));
                if (params_35c[1] <= D(0.015f)) params_35c[1] = 0.015f;
                scale_y_120 = scale_x_11c;
                field_378 += 2.0;
                if (owner_398->sequence_index_13e == 3 && owner_398->frame_index_140 >= 2) {
                    word_36c = 1;
                    turn_heading(0.0f, 180.0f, 100.0f);
                    if (params_35c[0] <= 30.0) params_35c[0] = 30.0f;
                    if (params_35c[0] >= 75.0f) params_35c[0] = 75.0f;
                    params_35c[1] = 3.5f;
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 1.0f;
                    pkt[2] = 5.0f;
                    spawn_parented(855, x_ec, 0.0f, facing_104, -1, pkt, 3);
                    owner_398->dispatch_character_wave_handle(106);
                }
            } else if (word_36c == 1) {
                MOVE();
                if (byte_194 <= 0 || y_f0 <= 0.0f) word_36c = 2;
            } else {
                velocity_x_f4 *= D(0.95f);
                velocity_y_f8 *= D(0.95f);
                field_37c *= D(0.95f);
                byte_194 = 0;
                SCALE(scale_x_11c * D(0.98f));
                FADE(6);
                color_g_111 -= 6;
                color_r_112 -= 6;
            }
            if (word_36c < 2) {
                advance_six(0);
                if (field_190 != 0 && ++word_36e >= 3) {
                    word_36e = 0;
                    field_190 = 0;
                }
                if (scale_x_11c > 0.5f)
                    publish_bounds(static_cast<int>(scale_x_11c * -65.0), static_cast<int>(scale_y_120 * 65.0),
                                   static_cast<int>(scale_x_11c * 65.0), static_cast<int>(scale_y_120 * -65.0),
                                   0, 0, 0);
                if (time_counter_144 % 2 == 0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(5) * scale_x_11c + 5.0;
                    pkt[2] = 2.0f;
                    spawn_parented(855, x_ec, y_f0, facing_104, 1, pkt, 3);
                }
                if (time_counter_144 % 15 == 0) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = scale_x_11c;
                    pkt[2] = 3.0f;
                    spawn_parented(855, x_ec, y_f0, facing_104, -1, pkt, 3);
                }
            }
            STEP();
            break;
        case 1:
            if (related_39c == 0) RETIRE();
            FOLLOW_RELATED();
            scale_x_11c = related_39c->scale_x_11c;
            scale_y_120 = related_39c->scale_y_120;
            if (related_39c->word_36c == 2) {
                FADE(12);
                color_g_111 -= 12;
                color_r_112 -= 12;
            }
            break;
        case 2:
            if (related_39c == 0) RETIRE();
            x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * field_378 * facing_104 +
                   related_39c->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * field_378 + related_39c->y_f0;
            field_378 += params_35c[1];
            params_35c[1] *= D(0.96f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(10);
            color_g_111 -= 10;
            color_r_112 -= 10;
            break;
        case 3:
            SCALE(scale_x_11c + D(0.1f));
            FADE(10);
            break;
        case 4:
            if (owner_398->action_id_13c != 605 && owner_398->action_id_13c != 655) RETIRE();
            SCALE(scale_x_11c * D(0.95f));
            rotation_12c = RND(360);
            HOME_ON_EMITTER();
            if (owner_398->sequence_index_13e >= 2) RETIRE();
            STEP();
            break;
        case 5:
            if (word_36c == 0) {
                if (related_39c != 0) {
                    x_ec = related_39c->x_ec;
                    y_f0 = 0.0f;
                    if (related_39c->y_f0 >= 555.0f) {
                        color_a_113 = 0;
                        SCALE(0.0f);
                    } else if (related_39c->y_f0 <= 300.0f) {
                        color_b_110 = color_g_111 = color_a_113 = 255;
                        scale_x_11c = scale_y_120 = 4.0f;
                    } else {
                        color_a_113 = static_cast<unsigned char>(555 - static_cast<int>(related_39c->y_f0));
                        color_g_111 = static_cast<unsigned char>(555 - static_cast<int>(related_39c->y_f0));
                        color_b_110 = static_cast<unsigned char>(555 - static_cast<int>(related_39c->y_f0));
                        SCALE((255.0 - related_39c->y_f0 + 300.0) / 255.0 * 4.0);
                    }
                    if (scale_x_11c > related_39c->scale_x_11c) {
                        scale_x_11c = related_39c->scale_x_11c;
                        scale_y_120 = related_39c->scale_y_120;
                    }
                } else {
                    word_36c = 1;
                }
            } else {
                FADE(15);
                color_g_111 -= 15;
                color_b_110 -= 15;
            }
            break;
        }
        FRAME_EXIT();

    case 856:
        switch (sequence_index_13e) {
        case 0:
            rotation_12c += 3.0;
            if (word_36c == 0) {
                if (owner_398->action_id_13c != 606) {
                    word_36c = 2;
                    return;
                }
                x_ec = (owner_398->frame_158->offset_x_98 + field_378) * facing_104 + owner_398->x_ec;
                y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c;
                field_37c *= D(0.9f);
                scale_x_11c = static_cast<float>(scale_x_11c + D(0.05f));
                if (scale_x_11c > word_36e + 1.0f) scale_x_11c = word_36e + 1.0f;
                scale_y_120 = scale_x_11c;
                field_378 = static_cast<float>(field_378 + 1.0f);
                field_378 += field_37c;
                owner_398->field_74c = scale_x_11c * 1.5;
                if ((target_170->x_ec > x_ec && target_170->facing_104 == 1) ||
                    (target_170->x_ec < x_ec && target_170->facing_104 == -1))
                    owner_398->field_74c = static_cast<float>(-scale_x_11c * 1.5);
                if (owner_398->sequence_index_13e == 4) word_36c = 2;
                ++word_370;
                if (word_370 >= 60) {
                    if (word_36e < 4) {
                        if (owner_398->byte_5e6 > 0) {
                            owner_398->call_469c70(0, 1, 0);
                            owner_398->dispatch_character_wave_handle(108);
                            emit_fighter_effect(115, x_ec, y_f0, facing_104, 1);
                            ++word_36e;
                            word_370 = 0;
                        } else if (word_370 >= (word_36e + 6) * 10) {
                            word_36c = 2;
                            owner_398->select_sequence(4);
                            return;
                        }
                    } else if (word_370 >= (word_36e + 6) * 10) {
                        word_36c = 2;
                        owner_398->select_sequence(4);
                        return;
                    }
                }
            } else if (word_36c == 1) {
                if (byte_194 <= 0 || y_f0 <= 0.0f) word_36c = 2;
            } else {
                velocity_x_f4 *= D(0.95f);
                velocity_y_f8 *= D(0.95f);
                field_37c *= D(0.95f);
                byte_194 = 0;
                SCALE(scale_x_11c * D(0.98f));
                FADE(6);
                color_g_111 -= 6;
                color_r_112 -= 6;
            }
            if (word_36c < 2) {
                advance_six(0);
                if (field_190 != 0 && ++word_372 >= 5) {
                    word_372 = 0;
                    field_190 = 0;
                }
                if (scale_x_11c > D(0.2f))
                    publish_bounds(static_cast<int>(scale_x_11c * -65.0), static_cast<int>(scale_y_120 * 65.0),
                                   static_cast<int>(scale_x_11c * 65.0), static_cast<int>(scale_y_120 * -65.0),
                                   0, 0, 0);
                if (time_counter_144 % 2 == 0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(15) * scale_x_11c + scale_x_11c * 65.0;
                    pkt[2] = 2.0f;
                    spawn_parented(856,
                                   static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) * pkt[1] *
                                                          facing_104 + x_ec),
                                   static_cast<float>(lookup_orientation_sine_quantized_abs(-pkt[0]) * pkt[1] + y_f0),
                                   facing_104, 1, pkt, 3);
                }
                if (time_counter_144 % 15 == 0) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = scale_x_11c + scale_x_11c;
                    pkt[2] = 3.0f;
                    spawn_parented(856, x_ec, y_f0, facing_104, -1, pkt, 3);
                }
            }
            STEP();
            break;
        case 1:
            if (related_39c == 0) RETIRE();
            FOLLOW_RELATED();
            scale_x_11c = related_39c->scale_x_11c;
            scale_y_120 = related_39c->scale_y_120;
            if (related_39c->word_36c == 2) {
                FADE(12);
                color_g_111 -= 12;
                color_r_112 -= 12;
            }
            break;
        case 2:
            if (related_39c == 0) RETIRE();
            x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] * facing_104 +
                   related_39c->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * params_35c[1] + related_39c->y_f0;
            params_35c[1] *= D(0.96f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(10);
            color_g_111 -= 10;
            color_r_112 -= 10;
            break;
        case 3:
            if (related_39c != 0) FOLLOW_RELATED();
            SCALE(scale_x_11c * D(0.96f));
            FADE(10);
            break;
        case 4:
            if (owner_398->action_id_13c != 606) RETIRE();
            SCALE(scale_x_11c * D(1.02f));
            rotation_12c = RND(360);
            HOME_ON_EMITTER();
            if (owner_398->sequence_index_13e >= 3) RETIRE();
            STEP();
            break;
        case 5:
            if (word_36c == 0) {
                if (related_39c != 0) {
                    x_ec = related_39c->x_ec;
                    y_f0 = 0.0f;
                    scale_x_11c = owner_398->scale_x_11c;
                    scale_y_120 = owner_398->scale_y_120;
                    if (scale_x_11c <= 1.0f) {
                        color_a_113 = 0;
                        SCALE(0.0f);
                    } else if (scale_x_11c >= 3.0f) {
                        color_b_110 = color_g_111 = color_a_113 = 255;
                    } else {
                        color_a_113 = static_cast<unsigned char>((scale_x_11c - 1.0) * -0.5 * 255.0);
                        color_g_111 = color_a_113;
                        color_b_110 = color_a_113;
                    }
                    if (scale_x_11c > related_39c->scale_x_11c) {
                        scale_x_11c = related_39c->scale_x_11c;
                        scale_y_120 = related_39c->scale_y_120;
                    }
                } else {
                    word_36c = 1;
                }
            } else {
                FADE(15);
                color_g_111 -= 15;
                color_b_110 -= 15;
            }
            break;
        }
        FRAME_EXIT();

    case 857:
        switch (sequence_index_13e) {
        case 0:
            SCALE(field_378 + scale_x_11c);
            field_378 *= D(0.8f);
            break;
        case 1:
            if (time_counter_144 >= 10) {
                next_sequence_block();
                return;
            }
            break;
        case 3:
            field_378 += 20.0;
            scale_x_11c = static_cast<float>((time_counter_144 % 2) * D(0.1f) + 1.0);
            scale_x_11c *= field_37c;
            field_37c = static_cast<float>(field_37c + D(0.2f));
            if (field_37c >= 1.0f) field_37c = 1.0f;
            advance_six(0);
            advance_phase(3);
            if (related_39c == 0) RETIRE();
            if (related_39c->sequence_index_13e > 1) {
                SCALE(4.0f);
                field_378 = RND(256);
                next_sequence_block();
                return;
            }
            break;
        case 4:
            field_378 += 15.0;
            advance_six(0);
            advance_phase(3);
            scale_x_11c *= D(0.9f);
            scale_y_120 += D(0.1f);
            if (time_counter_144 >= 5)
                byte_194 = 0;
            else
                scale_x_11c -= D(0.005f);
            if (time_counter_144 >= 15) {
                FADE(20);
                color_b_110 -= 20;
                color_g_111 -= 20;
            }
            break;
        case 5:
            if (related_39c == 0) RETIRE();
            if (related_39c->sequence_index_13e == 4 && related_39c->time_counter_144 >= 10) {
                SCALE(scale_x_11c * D(0.95f));
                FADE(10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            }
            break;
        case 6:
            SCALE(scale_x_11c + D(0.4f));
            FADE(15);
            color_b_110 -= 15;
            color_g_111 -= 15;
            break;
        case 7:
            rotation_12c = rotation_12c + field_378;
            field_378 *= D(0.95f);
            SCALE(scale_x_11c + D(0.01f));
            MOVE();
            params_35c[1] *= D(0.95f);
            field_37c = static_cast<float>(field_37c + D(0.1f));
            velocity_y_f8 += field_37c;
            FADE(5);
            color_b_110 -= 5;
            color_g_111 -= 5;
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8 * 0.25;
            break;
        case 8:
            if (time_counter_144 % 10 == 0) {
                owner_398->dispatch_character_wave_handle(109);
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 0;
                spawn_unparented(857, x_ec, stage_surface_height(), facing_104, 1, pkt, 3);
            }
            x_ec = static_cast<float>(facing_104 * 17.5 + x_ec);
            if (time_counter_144 >= 180 || x_ec > 1380.0f || x_ec < -100.0) RETIRE();
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (sequence_index_13e == 3 || sequence_index_13e == 4) set_sprite_uv_size(field_378, 0.0f);
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) {
            float pkt[3];
            pkt[0] = 0;
            pkt[1] = 0;
            pkt[2] = 3.0f;
            spawn_parented(857, x_ec, y_f0, facing_104, 1, pkt, 3);
            pkt[1] = 6.0f;
            SPAWN(857, 1, pkt, 3);
            owner_398->publish_layout_scalar(5.0f);
            for (float n = 0; n < 8.0f; n += 1.0) {
                pkt[0] = RND(25) + n * 45.0;
                pkt[1] = 25.5f;
                pkt[2] = 7.0f;
                if (lookup_orientation_sine_quantized_abs(-pkt[0]) >= 0.0f)
                    SPAWN(857, -1, pkt, 3);
                else
                    SPAWN(857, 1, pkt, 3);
            }
        }
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3)
            --lifetime_34c;
        return;

    case 858:
        if (field_190 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0;
            if (owner_398->action_id_13c != 608) RETIRE();
            if (owner_398->sequence_index_13e >= 2) RETIRE();
            break;
        case 1:
            SCALE(scale_x_11c + D(0.3f));
            FADE(10);
            color_g_111 -= 10;
            color_r_112 -= 10;
            break;
        case 2:
            scale_x_11c += D(0.1f);
            scale_y_120 *= D(0.98f);
            if (time_counter_144 >= 15) {
                FADE(15);
                color_g_111 -= 15;
                color_r_112 -= 15;
            }
            MOVE();
            params_35c[1] *= D(0.98f);
            STEP();
            break;
        case 3:
            if (word_36c == 0) {
                x_ec = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec;
                y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c;
                scale_x_11c = static_cast<float>(scale_x_11c + D(0.2f));
                if (scale_x_11c > 1.0f) {
                    scale_x_11c = 1.0f;
                    word_36c = 1;
                    byte_194 = 5;
                }
                scale_y_120 = scale_x_11c;
            }
            if (word_36c == 1) {
                if (time_counter_144 % 2 == 0) {
                    float pkt[3];
                    pkt[0] = RND(240) - 120.0;
                    pkt[1] = RND(10) + 15.0;
                    pkt[2] = 2.0f;
                    SPAWN(858, 1, pkt, 3);
                }
                if (time_counter_144 % 10 == 0) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 1.0f;
                    SPAWN(858, 1, pkt, 3);
                }
                SCALE(RND(20) * D(0.01f) + D(0.9f));
                x_ec = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec;
                y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c;
                advance_six(0);
                if (field_190 == 4 || field_190 == 8) {
                    field_190 = 0;
                    byte_194 += 1;
                }
                if (field_190 != 0 && ++word_36e > 6) {
                    word_36e = 0;
                    field_190 = 0;
                }
                if (++word_370 >= 40) word_36c = 2;
            }
            if (word_36c == 2) {
                byte_194 = 0;
                scale_x_11c += D(0.005f);
                scale_y_120 *= D(0.95f);
                FADE(10);
                color_g_111 -= 10;
                color_r_112 -= 10;
            }
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2)
            --lifetime_34c;
        return;

    case 859:
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
            if (owner_398->action_id_13c != 609 && owner_398->action_id_13c != 659) RETIRE();
            if (owner_398->sequence_index_13e != 2 && owner_398->sequence_index_13e != 3) RETIRE();
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0;
            break;
        case 3:
            SCALE(scale_x_11c + D(0.02f));
            FADE(6);
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.98f));
            MOVE();
            velocity_y_f8 *= D(0.15f);
            break;
        }
        STEP();
        if (owner_398->hit_stop_196 == 0 && advance_frame()) --lifetime_34c;
        return;

    case 860:
        switch (sequence_index_13e) {
        case 0: {
            if (field_190 == 5) RETIRE();
            if (owner_398->action_id_13c != 610 && owner_398->action_id_13c != 660) RETIRE();
            if (owner_398->sequence_index_13e != 1) RETIRE();
            float x = facing_104 * 45 + owner_398->x_ec;
            float y = static_cast<float>(owner_398->y_f0 + 115.0);
            facing_104 = owner_398->facing_104;
            float spin;
            if (owner_398->hit_stop_196 == 0) {
                spin = (time_counter_144 * 22.5) + params_35c[0];
                field_378 = static_cast<float>(field_378 + D(0.15f));
                if (field_378 > 2.0f) field_378 = 2.0f;
            }
            float const phase = -spin;
            y = static_cast<float>(lookup_orientation_sine_quantized_abs(phase) * 75.0 + y);
            x = static_cast<float>(lookup_orientation_cosine_quantized_abs(phase) * 10.0 * facing_104 + x);
            if (lookup_orientation_cosine_quantized_abs(phase) > 0.0f)
                byte_358 = -1;
            else
                byte_358 = 1;
            rotation_12c = lookup_orientation_sine_quantized_abs(phase) * 30.0;
            SCALE(1.0f - lookup_orientation_cosine_quantized_abs(phase) * D(0.15f));
            scale_x_11c = scale_x_11c * field_378;
            scale_y_120 = field_378 * scale_y_120;
            y_f0 = y;
            x_ec = x;
            break;
        }
        case 1:
            field_378 = lookup_orientation_cosine_quantized_abs(static_cast<float>(time_counter_144 * 4.0)) * 300.0;
            SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 4.0)) * 4.0);
            x_ec = (field_378 - 150.0) * facing_104 + owner_398->x_ec;
            y_f0 = owner_398->y_f0 + 115.0;
            facing_104 = owner_398->facing_104;
            FADE_GLOW(10);
            if (owner_398->action_id_13c != 610 && owner_398->action_id_13c != 660) RETIRE();
            if (owner_398->sequence_index_13e != 1) RETIRE();
            break;
        case 2:
            MOVE();
            params_35c[1] *= D(0.95f);
            SCALE(scale_x_11c * D(0.99f));
            if (time_counter_144 >= 20) FADE_GLOW(10);
            if (x_ec > 1380.0f || x_ec < -100.0) RETIRE();
            STEP();
            break;
        case 3: {
            if (owner_398->action_id_13c != 610 && owner_398->action_id_13c != 660) RETIRE();
            if (owner_398->sequence_index_13e != 1) RETIRE();
            float pkt[3];
            pkt[0] = RND(360);
            pkt[1] = RND(5) + 3.0;
            pkt[2] = 2.0f;
            spawn_unparented(860, static_cast<float>(RND(100) + x_ec - 50.0),
                             static_cast<float>(RND(200) + y_f0 - 100.0), facing_104, 1, pkt, 3);
            if (owner_398->hit_stop_196 == 0 && time_counter_144 % 5 == 0) {
                pkt[2] = 1.0f;
                spawn_unparented(860, static_cast<float>(facing_104 * 165 + x_ec),
                                 static_cast<float>(y_f0 + 115.0), facing_104, 1, pkt, 3);
            }
            rotation_12c = RND(360);
            float const x = facing_104 * 50 + owner_398->x_ec;
            float const y = static_cast<float>(owner_398->y_f0 + 115.0);
            facing_104 = owner_398->facing_104;
            y_f0 = y;
            x_ec = x;
            break;
        }
        case 4: {
            if (owner_398->action_id_13c != 610 && owner_398->action_id_13c != 660) RETIRE();
            if (owner_398->sequence_index_13e != 1) RETIRE();
            rotation_12c = RND(360);
            float const x = facing_104 * 50 + owner_398->x_ec;
            float const y = static_cast<float>(owner_398->y_f0 + 115.0);
            facing_104 = owner_398->facing_104;
            y_f0 = y;
            x_ec = x;
            break;
        }
        case 5: {
            if (owner_398->action_id_13c != 610 && owner_398->action_id_13c != 660) RETIRE();
            if (owner_398->sequence_index_13e != 0) RETIRE();
            rotation_12c = RND(360);
            float const x = owner_398->x_ec;
            float y = static_cast<float>(owner_398->y_f0 + 120.0);
            if (owner_398->action_id_13c == 660) y = static_cast<float>(owner_398->y_f0 + 125.0);
            y_f0 = y;
            x_ec = x;
            SCALE(scale_x_11c + D(0.01f));
            if (owner_398->hit_stop_196 == 0 && advance_frame()) --lifetime_34c; return;
        }
        }
        if (owner_398->hit_stop_196 == 0 && advance_frame()) --lifetime_34c;
        return;

    case 861:
        switch (sequence_index_13e) {
        case 0:
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0 + 150.0;
            ++word_370;
            if (time_counter_144 % 5 == 0) EMIT_SPARK(861);
            if (word_36c == 0) {
                SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 3.0)) * D(0.2f) +
                      1.0);
                if (!OWNER_KEEPS_CORE(owner_398->action_id_13c)) {
                    if (owner_398->action_id_13c >= 300 &&
                        (owner_398->action_id_13c != 611 || owner_398->sequence_index_13e <= 0)) {
                        word_36c = 1;
                        byte_194 = 0;
                    }
                    if (owner_398->health_184 <= 0 || target_170->health_184 <= 0 || byte_194 <= 0 ||
                        word_370 >= 600) {
                        word_36c = 1;
                        byte_194 = 0;
                    }
                } else {
                    next_sequence_block();
                    SCALE(1.0f);
                    field_190 = 0;
                    return;
                }
            } else {
                SCALE(scale_x_11c * D(0.98f));
                FADE_GLOW(5);
            }
            break;
        case 1:
            if (time_counter_144 % 5 == 0) EMIT_SPARK(861);
            if (time_counter_144 % 4 == 0) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = RND(10) + 10.0;
                pkt[2] = 4.0f;
                spawn_parented(861, x_ec, y_f0, facing_104, -1, pkt, 3);
            }
            if (time_counter_144 % 18 == 0) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0.4f;
                pkt[2] = 7.0f;
                SPAWN(861, 1, pkt, 3);
            }
            advance_six(0);
            advance_phase(0);
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0 + 150.0;
            ++word_370;
            if (field_190 != 0 && ++word_36e >= 10) {
                word_36e = 0;
                field_190 = 0;
            }
            if (!OWNER_KEEPS_CORE(owner_398->action_id_13c)) {
                select_sequence(0);
                SCALE(1.0f);
                return;
            }
            if (owner_398->health_184 <= 0 || target_170->health_184 <= 0 || byte_194 <= 0 || word_370 >= 600) {
                word_36c = 1;
                byte_194 = 0;
                select_sequence(0);
                SCALE(1.0f);
                return;
            }
            break;
        case 3:
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0 + 150.0;
            if (scale_x_11c < 2.0f) SCALE(scale_x_11c + D(0.02f));
            rotation_12c -= 10.0;
            rotation_x_124 = static_cast<float>(rotation_x_124 + 1.0) + 1.25;
            if (related_39c == 0) RETIRE();
            if (related_39c->word_36c != 0) FADE_GLOW(10);
            break;
        case 4:
            MOVE();
            params_35c[1] *= D(0.97f);
            if (time_counter_144 >= 15) {
                SCALE(scale_x_11c * D(0.98f));
                FADE_GLOW(10);
            }
            STEP();
            break;
        case 5:
            if (related_39c != 0) {
                field_37c = related_39c->x_ec;
                field_380 = related_39c->y_f0;
            }
            field_378 += 10.0;
            scale_x_11c += D(0.05f);
            x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * field_378 * facing_104 + field_37c;
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * field_378 + field_380;
            FADE_GLOW(10);
            break;
        case 6:
            if (time_counter_144 % 4 == 0) rotation_12c = RND(360);
            if (word_36c == 0) {
                if (related_39c == 0) RETIRE();
                FOLLOW_RELATED();
                if (related_39c->sequence_index_13e == 1) {
                    if (color_a_113 <= 245) {
                        color_a_113 += 10;
                        color_b_110 += 10;
                        color_g_111 += 10;
                    } else {
                        color_g_111 = color_b_110 = color_a_113 = 255;
                    }
                } else if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                } else {
                    color_a_113 = 0;
                    color_b_110 = 0;
                    color_g_111 = 0;
                }
            } else {
                FADE_GLOW(10);
            }
            break;
        case 7:
            SCALE(scale_x_11c + params_35c[1]);
            params_35c[1] *= D(0.95f);
            FADE_GLOW(10);
            break;
        }
        FRAME_EXIT();

    case 862:
        switch (sequence_index_13e) {
        case 0:
            rotation_12c = rotation_12c + field_37c;
            aux_154->field_e8 = x_ec;
            MOVE();
            if (word_36c == 0) {
                params_35c[1] = static_cast<float>(params_35c[1] * D(0.95f));
                if (params_35c[1] <= 1.0f) {
                    params_35c[1] = 0.0f;
                    word_36c = 1;
                    time_counter_144 = 0;
                }
                STEER_OWNER_DRIFT();
            } else if (word_36c == 1) {
                if (time_counter_144 <= 450) {
                    if (time_counter_144 % 60 == 0 && word_36e < 4) {
                        float pkt[3];
                        pkt[1] = 6.0f;
                        pkt[2] = 8.0f;
                        for (float n = 0; n < 30.0; n += 1.0) {
                            pkt[0] = n * 12.0;
                            spawn_unparented(862,
                                             static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) *
                                                                    100.0 * facing_104 + x_ec),
                                             static_cast<float>(
                                                 lookup_orientation_sine_quantized_abs(-pkt[0]) * 100.0 + y_f0),
                                             facing_104, 1, pkt, 3);
                        }
                        word_36e += 1;
                    }
                    STEER_OWNER_DRIFT();
                } else {
                    word_36c = 2;
                    byte_194 = 0;
                }
            } else {
                velocity_x_f4 *= D(0.95f);
                velocity_y_f8 *= D(0.95f);
                field_37c *= D(0.95f);
                byte_194 = 0;
                SCALE(scale_x_11c * D(0.98f));
                FADE(6);
                color_g_111 -= 6;
                color_r_112 -= 6;
            }
            if (word_36c < 2) {
                advance_six(0);
                advance_phase(0);
                if (field_190 != 0 && ++word_36e >= 15) {
                    word_36e = 0;
                    field_190 = 0;
                }
                publish_bounds(static_cast<int>(scale_x_11c * -200.0), static_cast<int>(scale_y_120 * 200.0),
                               static_cast<int>(scale_x_11c * 200.0), static_cast<int>(scale_y_120 * -200.0),
                               0, 0, 0);
                if (time_counter_144 % 2 == 0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(5) * scale_x_11c + 5.0;
                    pkt[2] = 2.0f;
                    spawn_parented(862, x_ec, y_f0, facing_104, 1, pkt, 3);
                }
                if (time_counter_144 % 15 == 0) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = scale_x_11c;
                    pkt[2] = 3.0f;
                    spawn_parented(862, x_ec, y_f0, facing_104, -1, pkt, 3);
                }
            }
            STEP();
            break;
        case 1:
            if (related_39c == 0) RETIRE();
            aux_154->field_e8 = x_ec;
            FOLLOW_RELATED();
            scale_x_11c = related_39c->scale_x_11c;
            scale_y_120 = related_39c->scale_y_120;
            if (related_39c->word_36c == 2) {
                FADE(12);
                color_g_111 -= 12;
                color_r_112 -= 12;
            }
            break;
        case 2:
            if (related_39c == 0) RETIRE();
            aux_154->field_e8 = x_ec;
            x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * field_378 * facing_104 +
                   related_39c->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * field_378 + related_39c->y_f0;
            field_378 += params_35c[1];
            params_35c[1] *= D(0.96f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(10);
            color_g_111 -= 10;
            color_r_112 -= 10;
            break;
        case 3:
            SCALE(scale_x_11c + D(0.2f));
            FADE_GLOW(5);
            break;
        case 4:
            if (owner_398->action_id_13c != 605) RETIRE();
            SCALE(scale_x_11c * D(0.95f));
            rotation_12c = RND(360);
            HOME_ON_EMITTER();
            if (owner_398->sequence_index_13e >= 2) RETIRE();
            STEP();
            break;
        case 5:
            if (word_36c == 0) {
                if (time_counter_144 <= 20) {
                    scale_x_11c += field_378;
                    field_378 = static_cast<float>(field_378 * D(0.9f));
                    if (field_378 <= 0.01f) field_378 = 0.01f;
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 <= 245) {
                        color_a_113 += 10;
                        color_b_110 += 10;
                        color_g_111 += 10;
                    } else {
                        color_g_111 = color_b_110 = color_a_113 = 255;
                    }
                    if (time_counter_144 == 20) {
                        float pkt[3];
                        pkt[0] = -90.0f;
                        pkt[1] = 45.0f;
                        pkt[2] = 0;
                        spawn_unparented(862, x_ec, static_cast<float>(y_f0 - 300.0), facing_104, 1, pkt, 3);
                        pkt[2] = 6.0f;
                        SPAWN(862, -1, pkt, 3);
                        for (float n = 0; n < 10.0f; n += 1.0) {
                            pkt[0] = n * 36.0;
                            pkt[1] = 25.0f;
                            pkt[2] = 7.0f;
                            SPAWN(862, 1 - 2 * (lookup_orientation_sine_quantized_abs(pkt[0]) > 0.0f), pkt, 3);
                        }
                    }
                }
                if (time_counter_144 >= 20 && time_counter_144 <= 60) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = 25.0f;
                    pkt[2] = 7.0f;
                    SPAWN(862, 1 - 2 * (lookup_orientation_sine_quantized_abs(pkt[0]) > 0.0f), pkt, 3);
                }
                if (time_counter_144 >= 80) {
                    SCALE(scale_x_11c * D(1.01f));
                    FADE(5);
                    color_g_111 -= 5;
                    color_b_110 -= 5;
                }
            } else {
                FADE(15);
                color_g_111 -= 15;
                color_b_110 -= 15;
            }
            break;
        case 6:
            scale_x_11c += field_378;
            field_378 = static_cast<float>(field_378 * D(0.98f));
            if (field_378 < 0.01f) field_378 = 0.01f;
            scale_y_120 = scale_x_11c;
            FADE_GLOW(4);
            break;
        case 7:
            rotation_12c += field_378;
            field_378 *= D(0.98f);
            SCALE(scale_x_11c + D(0.01f));
            FADE_GLOW(6);
            MOVE();
            params_35c[1] *= D(0.98f);
            field_37c = static_cast<float>(field_37c + 0.5);
            velocity_y_f8 += field_37c;
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8 * D(0.2f);
            break;
        case 8:
            SCALE(lookup_orientation_sine(time_counter_144 * 6) * D(0.3f) + 1.0);
            params_35c[1] = static_cast<float>(params_35c[1] * D(1.02f));
            MOVE();
                        if (time_counter_144 <= 180 && field_190 == 0 && !(y_f0 < stage_surface_height())) {
                if (x_ec > 1380.0f || x_ec < -100.0) RETIRE();
                STEP();
            } else {
                next_sequence_block();
                rotation_12c = RND(360);
                velocity_y_f8 = velocity_x_f4 = 0;
                SCALE(1.0f);
                return;
            }
            break;
        case 9:
            SCALE(scale_x_11c * D(0.98f));
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 10)
            --lifetime_34c;
        return;

    case 863:
        switch (sequence_index_13e) {
        case 0:
        case 1:
            if (word_36c <= 1) {
                if (owner_398->action_id_13c >= 600 && owner_398->action_id_13c <= 689 &&
                    (owner_398->action_id_13c != 613 || owner_398->sequence_index_13e == 0)) {
                    word_36c = 2;
                    return;
                }
                if (time_counter_144 % 60 == 0) owner_398->dispatch_character_wave_handle(115);
                facing_104 = owner_398->facing_104;
                x_ec = facing_104 * field_378 + owner_398->x_ec;
                y_f0 = owner_398->y_f0 + 135.0;
                field_378 += params_35c[1];
                params_35c[1] = static_cast<float>(params_35c[1] - 0.5);
                if (params_35c[1] < 0.0f) params_35c[1] = 0.0f;
                if (time_counter_144 % 20 == 0) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0.2f;
                    pkt[2] = 3.0f;
                    SPAWN(863, 1, pkt, 3);
                }
                advance_six(0);
                if (field_190 != 0 && ++word_36e >= 7) {
                    word_36e = 0;
                    field_190 = 0;
                }
                if (byte_194 <= 0 || time_counter_144 >= 180) {
                    word_36c = 2;
                    return;
                }
            } else {
                velocity_x_f4 *= D(0.95f);
                velocity_y_f8 *= D(0.95f);
                field_37c *= D(0.95f);
                byte_194 = 0;
                SCALE(scale_x_11c * D(0.98f));
                FADE(6);
                color_g_111 -= 6;
                color_r_112 -= 6;
            }
            break;
        case 2:
            SCALE(scale_x_11c + params_35c[1]);
            params_35c[1] *= D(0.95f);
            FADE(6);
            color_g_111 -= 6;
            color_r_112 -= 6;
            break;
        case 3:
            SCALE(scale_x_11c + params_35c[1]);
            params_35c[1] *= D(0.9f);
            FADE(15);
            color_g_111 -= 15;
            color_r_112 -= 15;
            break;
        }
        FRAME_EXIT();

    case 864:
        switch (sequence_index_13e) {
        case 0:
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0 + 115.0;
            SCALE((RND(10) * D(0.01f) + D(0.95f)) * field_37c);
            if (word_36c == 0) {
                field_37c = static_cast<float>(field_37c + D(0.075f));
                if (field_37c >= 1.0f) {
                    field_37c = 1.0f;
                    word_36c = 1;
                    byte_194 = 99;
                }
            } else if (word_36c == 1) {
                field_37c += D(0.02f);
                PUBLISH_CORE_BOUNDS();
                if (owner_398->action_id_13c != 614) {
                    word_36c = 2;
                    byte_194 = 0;
                } else if (owner_398->sequence_index_13e >= 5) {
                    word_36c = 2;
                    byte_194 = 0;
                }
            } else {
                field_37c *= D(0.99f);
                byte_194 = 0;
                FADE(6);
                color_g_111 -= 6;
                color_r_112 -= 6;
            }
            if (word_36c < 2) {
                advance_six(0);
                advance_phase(0);
                if (field_190 != 0 && ++word_36e >= 5) {
                    word_36e = 0;
                    field_190 = 0;
                }
                if (time_counter_144 % 2 == 0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(5) * scale_x_11c + 5.0;
                    pkt[2] = 2.0f;
                    spawn_parented(864, x_ec, y_f0, facing_104, 1, pkt, 3);
                }
            }
            STEP();
            break;
        case 1:
            if (related_39c == 0) RETIRE();
            if (related_39c->word_36c == 2) {
                FADE(12);
                color_g_111 -= 12;
                color_r_112 -= 12;
            }
            break;
        case 2:
            if (related_39c == 0) RETIRE();
            x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] * facing_104 +
                   related_39c->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * params_35c[1] + related_39c->y_f0;
            params_35c[1] *= D(0.96f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(10);
            color_g_111 -= 10;
            color_r_112 -= 10;
            break;
        case 3:
            if (time_counter_144 % 8 == 0) rotation_12c = RND(360);
            if (owner_398->action_id_13c == 614 && owner_398->sequence_index_13e == 4) word_36c = 1;
            if (owner_398->action_id_13c != 614) word_36c = 1;
            if (word_36c == 0) {
                SCALE(scale_x_11c + D(0.05f));
            } else {
                SCALE(scale_x_11c + D(0.1f));
                FADE(20);
                color_g_111 -= 20;
                color_r_112 -= 20;
            }
            break;
        case 4:
            if (owner_398->health_184 > 0 && target_170->health_184 > 0) {
                if (owner_398->action_id_13c == 614 && owner_398->sequence_index_13e >= 2) RETIRE();
                if (time_counter_144 % 6 == 0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = (RND(75) + 50.0) * scale_x_11c;
                    pkt[2] = 2.0f;
                    spawn_parented(864, x_ec, y_f0, facing_104, 1, pkt, 3);
                }
                if (word_36e == 0) {
                    x_ec = owner_398->x_ec;
                    y_f0 = owner_398->y_f0 + 100.0;
                    if (owner_398->action_id_13c < 50 || owner_398->action_id_13c > 199) {
                        word_36c += 1;
                        if (word_36c % 2 == 0) owner_398->field_8a4 += 1;
                        if (owner_398->field_8a4 >= 255) owner_398->field_8a4 = 255;
                        if ((owner_398->action_id_13c <= 10 ||
                             (owner_398->action_id_13c >= 200 && owner_398->action_id_13c <= 599 &&
                              owner_398->action_id_13c != 510 && owner_398->action_id_13c != 511)) &&
                            word_36c >= 600 && owner_398->byte_571 == 1) {
                            owner_398->set_action(614, 1);
                            owner_398->rotation_12c = 0;
                            word_36e = 1;
                            word_360 = 1;
                            return;
                        }
                    }
                }
                if (time_counter_144 % 8 == 0) rotation_12c = RND(360);
                SCALE(word_36c * D(0.01f) + 1.0);
                break;
            }
            owner_398->field_8a4 = 0;
            RETIRE();
        case 5:
            if (word_36c == 0) {
                if (color_a_113 <= 245) {
                    color_a_113 += 10;
                    color_b_110 += 10;
                    color_g_111 += 10;
                } else {
                    color_g_111 = color_b_110 = color_a_113 = 255;
                }
                if (related_39c != 0) {
                    x_ec = related_39c->x_ec;
                    y_f0 = stage_surface_height();
                    if (related_39c->word_36c == 2) word_36c = 1;
                } else {
                    word_36c = 1;
                }
            } else {
                if (color_a_113 < 15) RETIRE();
                SCALE(scale_x_11c * D(0.98f));
                color_a_113 -= 15;
                color_g_111 -= 15;
                color_b_110 -= 15;
            }
            break;
        case 6:
            scale_x_11c += field_378;
            field_378 = static_cast<float>(field_378 * D(0.98f));
            if (field_378 < 0.01f) field_378 = 0.01f;
            scale_y_120 = scale_x_11c;
            FADE_GLOW(4);
            break;
        case 7:
            rotation_12c += field_378;
            field_378 *= D(0.98f);
            SCALE(scale_x_11c + D(0.01f));
            FADE_GLOW(6);
            MOVE();
            params_35c[1] *= D(0.98f);
            field_37c = static_cast<float>(field_37c + 0.5);
            velocity_y_f8 += field_37c;
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8 * D(0.2f);
            break;
        case 8:
            SCALE(lookup_orientation_sine(time_counter_144 * 6) * D(0.3f) + 1.0);
            params_35c[1] = static_cast<float>(params_35c[1] * D(1.02f));
            MOVE();
                        if (time_counter_144 <= 180 && field_190 == 0 && !(y_f0 < stage_surface_height())) {
                if (x_ec > 1380.0f || x_ec < -100.0) RETIRE();
                STEP();
            } else {
                next_sequence_block();
                rotation_12c = RND(360);
                velocity_y_f8 = velocity_x_f4 = 0;
                SCALE(1.0f);
                return;
            }
            break;
        case 9:
            SCALE(scale_x_11c * D(0.98f));
            break;
        case 10:
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0 + 115.0;
            SCALE((RND(10) * D(0.01f) + D(0.95f)) * field_37c);
            if (word_36c == 0) {
                field_37c = static_cast<float>(field_37c + D(0.075f));
                if (field_37c >= 1.0f) {
                    field_37c = 1.0f;
                    word_36c = 1;
                }
            } else if (word_36c == 1) {
                field_37c += D(0.02f);
                if (owner_398->action_id_13c != 614 || owner_398->sequence_index_13e >= 5) {
                    word_36c = 2;
                    byte_194 = 0;
                }
            } else {
                field_37c *= D(0.99f);
                byte_194 = 0;
                FADE(6);
                color_g_111 -= 6;
                color_r_112 -= 6;
            }
            STEP();
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 10)
            --lifetime_34c;
        return;

    case 866:
        switch (sequence_index_13e) {
        case 0:
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0 + 125.0;
            ++word_370;
            if (time_counter_144 % 5 == 0) EMIT_SPARK(866);
            if (word_36c == 0) {
                SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 3.0)) * D(0.2f) +
                      1.0);
                if (owner_398->action_id_13c <= 49 || owner_398->action_id_13c >= 200) word_374 += 1;
                if (word_374 >= 45) {
                    next_sequence_block();
                    SCALE(1.0f);
                    word_374 = 0;
                    return;
                }
                if (owner_398->field_8a0 <= 0) {
                    word_36c = 1;
                    SCALE(1.0f);
                    return;
                }
            } else {
                SCALE(scale_x_11c * D(0.98f));
                FADE_GLOW(5);
            }
            break;
        case 1:
            if (time_counter_144 % 5 == 0) EMIT_SPARK(866);
            if (time_counter_144 % 6 == 0) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = RND(5) + 5.0;
                pkt[2] = 10.0f;
                spawn_parented(866, x_ec, y_f0, facing_104, -1, pkt, 3);
            }
            if (time_counter_144 % 4 == 0) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = RND(10) + 10.0;
                pkt[2] = 4.0f;
                spawn_parented(866, x_ec, y_f0, facing_104, -1, pkt, 3);
            }
            if (owner_398->action_id_13c >= 50 && owner_398->action_id_13c <= 199) {
                word_374 = 0;
                select_sequence(0);
                SCALE(1.0f);
                return;
            }
            advance_six(0);
            advance_phase(0);
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0 + 125.0;
            word_374 += 1;
            if (word_374 == 15) {
                float pkt[4];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 9.0f;
                SPAWN(866, 1, pkt, 3);
                float const base = RND(360);
                pkt[2] = 8.0f;
                pkt[3] = RND(360);
                for (float n = 0; n < 14.0; n += 1.0) {
                    pkt[0] = n * 20.0 + base;
                    pkt[1] = n + n + 10.0;
                    SPAWN(866, 1 + 2 * (lookup_orientation_sine_quantized_abs(pkt[0]) >= 0.0f), pkt, 4);
                }
            }
            if (word_374 == 60) word_374 = 0;
            if (owner_398->field_8a0 <= 0) {
                word_36c = 1;
                byte_194 = 0;
                select_sequence(0);
                SCALE(1.0f);
                return;
            }
            break;
        case 3:
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0 + 125.0;
            if (scale_x_11c < 2.0f) SCALE(scale_x_11c + D(0.02f));
            rotation_12c -= 20.0;
            rotation_x_124 = static_cast<float>(rotation_x_124 + 2.0) + 2.5;
            if (related_39c == 0) RETIRE();
            if (related_39c->word_36c != 0) FADE_GLOW(10);
            break;
        case 4:
            MOVE();
            params_35c[1] *= D(0.97f);
            if (time_counter_144 >= 15) {
                SCALE(scale_x_11c * D(0.98f));
                FADE_GLOW(10);
            }
            STEP();
            break;
        case 5:
            if (related_39c != 0) {
                field_37c = related_39c->x_ec;
                field_380 = related_39c->y_f0;
            }
            field_378 += 10.0;
            scale_x_11c += D(0.05f);
            x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * field_378 * facing_104 + field_37c;
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * field_378 + field_380;
            FADE_GLOW(10);
            break;
        case 6:
            if (time_counter_144 % 4 == 0) rotation_12c = RND(360);
            if (word_36c == 0) {
                if (related_39c == 0) RETIRE();
                FOLLOW_RELATED();
                if (related_39c->sequence_index_13e == 1) {
                    if (color_a_113 <= 245) {
                        color_a_113 += 10;
                        color_b_110 += 10;
                        color_g_111 += 10;
                    } else {
                        color_g_111 = color_b_110 = color_a_113 = 255;
                    }
                } else if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                } else {
                    color_a_113 = 0;
                    color_b_110 = 0;
                    color_g_111 = 0;
                }
            } else {
                FADE_GLOW(10);
            }
            break;
        case 7:
            SCALE(scale_x_11c + params_35c[1]);
            params_35c[1] *= D(0.95f);
            FADE_GLOW(10);
            break;
        case 8:
            MOVE();
            params_35c[1] *= D(0.99f);
            SCALE(scale_x_11c + D(0.05f));
            STEP();
            break;
        case 9:
            SCALE(scale_x_11c + field_378);
            field_378 *= D(0.95f);
            if (time_counter_144 >= 6) {
                FADE(10);
                color_g_111 -= 10;
                color_b_110 -= 10;
            }
            break;
        case 10:
            rotation_12c += field_378;
            field_378 *= D(0.98f);
            MOVE();
            params_35c[1] *= D(0.95f);
            field_37c = static_cast<float>(field_37c + D(0.2f));
            velocity_y_f8 += field_37c;
            SCALE(scale_x_11c + D(0.01f));
            FADE(6);
            color_g_111 -= 6;
            color_b_110 -= 6;
            STEP();
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 9)
            --lifetime_34c;
        return;

    case 900:
        if (field_190 == 5) RETIRE();
        RETIRE_OUT_OF_ARENA();
        switch (sequence_index_13e) {
        case 0:
            if (word_36c == 0) {
                advance_six(0);
                CURVE_FLIGHT();
            } else {
                FIZZLE();
            }
            break;
        case 1:
            SCALE(scale_x_11c * D(0.98f));
            if (time_counter_144 >= 4) FADE(12);
            break;
        case 2:
            if (word_36c == 0) {
                if (owner_398->action_id_13c == 710) {
                    if (owner_398->sequence_index_13e != 0 && owner_398->sequence_index_13e != 1) {
                        if (owner_398->sequence_index_13e >= 2) {
                            FOLLOW_EMITTER();
                            word_36c = 1;
                        } else {
                            word_36c = 2;
                        }
                    } else {
                        FOLLOW_EMITTER();
                    }
                } else {
                    word_36c = 2;
                }
            }
            if (word_36c == 1) {
                scale_x_11c = static_cast<float>(scale_x_11c + D(0.1f));
                if (scale_x_11c > 1.0f) scale_x_11c = 1.0f;
                scale_y_120 = scale_x_11c;
                if (owner_398->action_id_13c == 710 &&
                    (owner_398->sequence_index_13e == 3 || owner_398->sequence_index_13e == 2)) {
                    FOLLOW_EMITTER();
                } else {
                    word_36c = 2;
                }
            }
            if (word_36c == 2) {
                SCALE(scale_x_11c * D(0.95f));
                FADE(20);
            }
            break;
        case 3:
            if (word_36c == 0) {
                SCALE(scale_x_11c + params_35c[1]);
                params_35c[1] *= D(0.9f);
                if (owner_398->action_id_13c != 710 ||
                    (owner_398->sequence_index_13e != 3 && owner_398->sequence_index_13e != 2)) {
                    word_36c = 1;
                } else {
                    FOLLOW_EMITTER();
                }
                STEP();
            } else {
                SCALE(scale_x_11c + D(0.05f));
                FADE(20);
            }
            break;
        case 4:
            if (owner_398->is_in_hitstun()) RETIRE();
            SCALE(lookup_orientation_sine(time_counter_144 * 6) * D(0.3f) + 1.0);
            MOVE();
            params_35c[1] *= D(1.03f);
            if (time_counter_144 > 180 || field_190 != 0) {
                owner_398->dispatch_character_wave_handle(1);
                select_sequence(1);
                velocity_y_f8 = velocity_x_f4 = 0;
                SCALE(1.0f);
                return;
            }
            break;
        case 5:
            if (word_36c == 0) {
                CURVE_FLIGHT();
            } else {
                FIZZLE();
            }
            break;
        case 6:
            if (word_36c == 0) {
                facing_104 = owner_398->facing_104;
                velocity_x_f4 = (facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec - x_ec) *
                                facing_104 * 0.75;
                velocity_y_f8 = (owner_398->y_f0 - owner_398->frame_158->offset_y_9c - y_f0) * 0.75;
                if (owner_398->action_id_13c != 400 && owner_398->action_id_13c != 402 &&
                    owner_398->action_id_13c != 404 && owner_398->action_id_13c != 406) {
                    word_36c = 1;
                    release_secondary();
                    return;
                }
                if (word_36e == 0) {
                    if (time_counter_144 % 2 == 0 && field_378 <= 4.0f) ROD_SHOT(20.0);
                    if (field_378 >= 5.0f) word_36c = 1;
                } else {
                    if (time_counter_144 % 2 == 0 && field_378 <= 8.0f) ROD_SHOT(40.0);
                    if (field_378 >= 9.0f) word_36c = 1;
                }
            } else {
                FIZZLE();
            }
            break;
        case 7:
            params_35c[1] *= D(0.92f);
            SCALE(scale_x_11c * D(0.92f));
            if (params_35c[1] <= 0.5f) params_35c[1] = 0.5f;
            MOVE();
            FADE(10);
            break;
        }
        STEP();
        FRAME_EXIT();

    case 910:
        switch (sequence_index_13e) {
        case 0: {
            if (field_190 == 5) RETIRE();
            if (owner_398->action_id_13c != 720) RETIRE();
            if (owner_398->sequence_index_13e != 3) RETIRE();
            advance_six(0);
            advance_phase(0);
            if (field_190 != 0 && ++word_36c >= 10) {
                word_36c = 0;
                field_190 = 0;
                byte_194 = 1;
            }
            float x = facing_104 * 45 + owner_398->x_ec;
            float y = static_cast<float>(owner_398->y_f0 + 115.0);
            facing_104 = owner_398->facing_104;
            float spin;
            if (owner_398->hit_stop_196 == 0) {
                spin = (time_counter_144 * 22.5) + params_35c[0];
                field_378 = static_cast<float>(field_378 + D(0.15f));
                if (field_378 > 2.0f) field_378 = 2.0f;
            }
            float const phase = -spin;
            y = static_cast<float>(lookup_orientation_sine_quantized_abs(phase) * 75.0 + y);
            x = static_cast<float>(lookup_orientation_cosine_quantized_abs(phase) * 10.0 * facing_104 + x);
            if (lookup_orientation_cosine_quantized_abs(phase) > 0.0f)
                byte_358 = -1;
            else
                byte_358 = 1;
            rotation_12c = lookup_orientation_sine_quantized_abs(phase) * 30.0;
            SCALE(1.0f - lookup_orientation_cosine_quantized_abs(phase) * D(0.15f));
            scale_x_11c = scale_x_11c * field_378;
            scale_y_120 = field_378 * scale_y_120;
            y_f0 = y;
            x_ec = x;
            break;
        }
        case 1:
            field_378 = lookup_orientation_cosine_quantized_abs(static_cast<float>(time_counter_144 * 4.0)) * 300.0;
            SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 4.0)) * 4.0);
            x_ec = (field_378 - 150.0) * facing_104 + owner_398->x_ec;
            y_f0 = owner_398->y_f0 + 115.0;
            facing_104 = owner_398->facing_104;
            FADE_GLOW(10);
            if (owner_398->action_id_13c != 720) RETIRE();
            if (owner_398->sequence_index_13e != 3) RETIRE();
            break;
        case 2:
            MOVE();
            params_35c[1] *= D(0.95f);
            SCALE(scale_x_11c * D(0.99f));
            if (time_counter_144 >= 20) FADE_GLOW(10);
            if (x_ec > 1380.0f || x_ec < -100.0) RETIRE();
            STEP();
            break;
        case 3: {
            if (owner_398->action_id_13c != 720) RETIRE();
            if (owner_398->sequence_index_13e != 3) RETIRE();
            float pkt[3];
            pkt[0] = RND(360);
            pkt[1] = RND(5) + 3.0;
            pkt[2] = 2.0f;
            spawn_unparented(910, static_cast<float>(RND(100) + x_ec - 50.0),
                             static_cast<float>(RND(200) + y_f0 - 100.0), facing_104, 1, pkt, 3);
            if (owner_398->hit_stop_196 == 0 && time_counter_144 % 5 == 0) {
                pkt[2] = 1.0f;
                spawn_unparented(910, static_cast<float>(facing_104 * 165 + x_ec),
                                 static_cast<float>(y_f0 + 115.0), facing_104, 1, pkt, 3);
            }
            rotation_12c = RND(360);
            float const x = facing_104 * 50 + owner_398->x_ec;
            float const y = static_cast<float>(owner_398->y_f0 + 115.0);
            facing_104 = owner_398->facing_104;
            y_f0 = y;
            x_ec = x;
            break;
        }
        case 4: {
            if (owner_398->action_id_13c != 720) RETIRE();
            if (owner_398->sequence_index_13e != 3) RETIRE();
            rotation_12c = RND(360);
            float const x = facing_104 * 50 + owner_398->x_ec;
            float const y = static_cast<float>(owner_398->y_f0 + 115.0);
            facing_104 = owner_398->facing_104;
            y_f0 = y;
            x_ec = x;
            break;
        }
        case 5: {
            if (owner_398->action_id_13c != 720) RETIRE();
            if (owner_398->sequence_index_13e >= 3) RETIRE();
            rotation_12c = RND(360);
            float const x = owner_398->x_ec;
            y_f0 = static_cast<float>(owner_398->y_f0 + 120.0);
            x_ec = x;
            SCALE(scale_x_11c + D(0.01f));
            break;
        }
        case 6:
        case 7:
            x_ec = 0;
            field_378 += params_35c[1];
            if (sequence_index_13e == 6 && time_counter_144 % 60 == 0)
                owner_398->dispatch_character_wave_handle(13);
            if (time_counter_144 >= params_35c[3]) {
                FADE(15);
            } else if (color_a_113 <= 230) {
                color_a_113 += 25;
            } else {
                color_a_113 = 255;
            }
            break;
        }
        if (owner_398->hit_stop_196 == 0 && advance_frame()) --lifetime_34c;
        if (sequence_index_13e == 6 || sequence_index_13e == 7)
            setup_hitbox_bounds(field_378, 0.0f, 1280.0f, 64.0f);
        return;

    case 911:
        if (field_190 == 5) RETIRE();
        RETIRE_OUT_OF_ARENA();
        switch (sequence_index_13e) {
        case 0:
            if (owner_398->is_in_hitstun()) RETIRE();
            SCALE(lookup_orientation_sine(time_counter_144 * 6) * D(0.3f) + 1.0);
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.98f));
            MOVE();
            if (time_counter_144 > static_cast<int>(params_35c[3]) || field_190 != 0) {
                next_sequence_block();
                velocity_y_f8 = velocity_x_f4 = 0;
                SCALE(1.0f);
                return;
            }
            break;
        case 1:
            SCALE(scale_x_11c * D(0.98f));
            if (time_counter_144 >= 4) FADE(12);
            break;
        case 2:
            if (related_39c == 0) RETIRE();
            rotation_x_124 += 3.0;
            rotation_y_128 -= 7.0;
            FOLLOW_RELATED();
            SCALE(scale_x_11c + field_378);
            field_378 *= D(0.94f);
            FLICKER_FADE();
            if (related_39c->sequence_index_13e == 1) RETIRE();
            break;
        case 3:
            if (related_39c == 0) RETIRE();
            rotation_x_124 -= 3.0;
            rotation_y_128 += 7.0;
            FOLLOW_RELATED();
            SCALE(scale_x_11c + field_378);
            field_378 *= D(0.96f);
            FLICKER_FADE();
            if (related_39c->sequence_index_13e == 1) RETIRE();
            break;
        }
        STEP();
        FRAME_EXIT();

    case 920:
        switch (sequence_index_13e) {
        case 0:
            if (owner_398->is_in_hitstun()) word_36c = 2;
            if (word_36c == 0) {
                GROW_ORBIT(2.0);
                SCALE(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 0.25 + 1.0);
                if (owner_398->sequence_index_13e == 3) word_36c = 1;
            }
            if (word_36c == 1) {
                params_35c[1] += field_384;
                field_37c -= 1.0;
                params_35c[0] = static_cast<float>(params_35c[0] + 0.5);
                if (lookup_orientation_sine_quantized_abs(params_35c[0]) > 0.0f)
                    byte_358 = -1;
                else
                    byte_358 = 1;
                if (field_37c <= 0.0f) {
                    ORB_BURST(params_35c[0]);
                    owner_398->dispatch_character_wave_handle(116);
                    RETIRE();
                }
                advance_six(0);
                advance_phase(0);
                ARM_ON_CROSSING(D(0.2f));
            }
            if (word_36c == 2) ORB_FADE();
            break;
        case 1:
        case 2:
        case 3:
            advance_six(0);
            advance_phase(0);
            if (sequence_index_13e == 2 && time_counter_144 >= static_cast<int>(params_35c[0])) {
                next_sequence_block();
                return;
            }
            break;
        case 4:
        case 7:
            SCALE(scale_x_11c + params_35c[1]);
            params_35c[1] = static_cast<float>(params_35c[1] - D(0.05f));
            if (params_35c[1] <= D(0.025f)) params_35c[1] = 0.025f;
            FADE(15);
            color_g_111 -= 15;
            color_b_110 -= 15;
            break;
        case 5:
            rotation_12c += field_378;
            field_378 *= D(0.95f);
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.9f));
            if (params_35c[1] <= 0.5f) params_35c[1] = 0.5f;
            MOVE();
            velocity_y_f8 *= D(0.15f);
            SCALE(scale_x_11c + D(0.01f));
            FADE(6);
            color_g_111 -= 6;
            color_b_110 -= 6;
            field_378 = static_cast<float>(field_378 + 0.25);
            velocity_y_f8 += field_378;
            break;
        case 6:
            if (owner_398->is_in_hitstun()) word_36c = 2;
            if (word_36c == 0) {
                GROW_ORBIT(0.5);
                SCALE(lookup_orientation_sine_quantized_abs(params_35c[0]) * 0.25 + 1.0);
                if (owner_398->sequence_index_13e == 3) {
                    word_36c = 1;
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0.5f;
                    pkt[2] = 7.0f;
                    SPAWN(920, 1, pkt, 3);
                    select_sequence(0);
                    return;
                }
            }
            if (word_36c == 1) {
                params_35c[1] += 0.5;
                field_37c -= 1.0f;
                params_35c[0] += 1.0f;
                field_378 = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec;
                field_37c = owner_398->y_f0 - owner_398->frame_158->offset_y_9c;
                if (lookup_orientation_sine_quantized_abs(params_35c[0]) > 0.0f)
                    byte_358 = -1;
                else
                    byte_358 = 1;
                if (field_37c <= 0.0f) {
                    ORB_BURST(-params_35c[0]);
                    RETIRE();
                }
                ARM_ON_CROSSING(D(0.1f));
            }
            if (word_36c == 2) ORB_FADE();
            break;
        case 8:
            if (owner_398->is_in_hitstun()) word_36c = 2;
            if (word_36c == 0) {
                MOVE();
                advance_six(0);
                advance_phase(0);
                if (field_190 != 0 && ++word_36e >= 20) {
                    word_36e = 0;
                    field_190 = 0;
                    byte_194 = 1;
                }
            }
            if (word_36c == 2) ORB_FADE();
            if (x_ec > 1580.0f || x_ec < -300.0f || y_f0 < -600.0f || y_f0 > 1280.0f) RETIRE();
            break;
        }
        STEP();
        if (advance_frame()) --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 4)
            --lifetime_34c;
        return;

    case 930:
        switch (sequence_index_13e) {
        case 0:
            if (owner_398->is_in_hitstun()) word_36c = 2;
            if (word_36c == 0) {
                params_35c[1] += 10.0;
                RIDE_ORBIT();
                scale_x_11c = static_cast<float>(scale_x_11c + D(0.05f));
                if (scale_x_11c > 1.0f) {
                    SCALE(1.0f);
                    byte_194 = 1;
                    next_sequence_block();
                    return;
                }
                scale_y_120 = scale_x_11c;
            }
            if (word_36c == 2) FIZZLE_GLOW();
            break;
        case 1:
            if (owner_398->is_in_hitstun()) word_36c = 2;
            if (word_36c == 0) {
                params_35c[1] += 1.0;
                RIDE_ORBIT();
                advance_six(5);
                if (health_184 < 0 || params_35c[1] >= 960.0 || byte_194 <= 0) {
                    word_36c = 2;
                    return;
                }
            }
            if (word_36c == 2) {
                if (word_36e == 0) SPARK_BURST();
                FIZZLE_GLOW();
            }
            break;
        case 2:
            if (owner_398->is_in_hitstun() || related_39c == 0) word_36c = 2;
            if (related_39c != 0 && related_39c->word_36c == 2) word_36c = 2;
            if (word_36c == 0) {
                params_35c[1] += 10.0;
                RIDE_ORBIT();
                scale_x_11c = static_cast<float>(scale_x_11c + D(0.05f));
                if (scale_x_11c > 1.0f) {
                    scale_x_11c = 1.0f;
                    word_36c = 1;
                    byte_194 = 1;
                }
                scale_y_120 = scale_x_11c;
            }
            if (word_36c == 1) {
                advance_six(10);
                if (byte_194 <= 0) word_36c = 2;
                params_35c[1] += 1.0;
                RIDE_ORBIT();
                if (selector_random_roll(10) == 0) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 6.0f;
                    spawn_unparented(930, static_cast<float>(x_ec + 100.0 - RND(200)),
                                     static_cast<float>(y_f0 + 100.0 - RND(200)), facing_104, 1, pkt, 3);
                }
            }
            if (word_36c == 2) {
                if (word_36e == 0) SPARK_BURST();
                FIZZLE_GLOW();
            }
            break;
        case 3:
            SCALE(scale_x_11c + params_35c[1]);
            params_35c[1] = static_cast<float>(params_35c[1] - D(0.05f));
            if (params_35c[1] <= D(0.025f)) params_35c[1] = 0.025f;
            FADE(15);
            color_g_111 -= 15;
            color_b_110 -= 15;
            break;
        case 4:
            rotation_12c += field_378;
            field_378 *= D(0.95f);
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.9f));
            if (params_35c[1] <= 0.5f) params_35c[1] = 0.5f;
            MOVE();
            SCALE(scale_x_11c * D(0.98f));
            FADE(6);
            color_g_111 -= 6;
            color_b_110 -= 6;
            field_378 = static_cast<float>(field_378 + 0.25);
            velocity_y_f8 += field_378;
            break;
        case 5:
            rotation_12c += 2.0;
            if (related_39c == 0) RETIRE();
            FOLLOW_RELATED();
            if (related_39c->word_36c == 2) RETIRE();
            break;
        case 6:
            SCALE(scale_x_11c * D(0.95f));
            FADE(15);
            color_g_111 -= 15;
            color_b_110 -= 15;
            break;
        case 7:
            if (scale_x_11c < 1.0f) scale_x_11c += D(0.1f);
            scale_x_11c = static_cast<float>(scale_x_11c + D(0.025f));
            if (scale_x_11c >= 2.0f) scale_x_11c = 2.0f;
            scale_y_120 = scale_x_11c;
            publish_bounds(static_cast<int>(scale_x_11c * -60.0), static_cast<int>(scale_y_120 * 10.0), 0,
                           static_cast<int>(scale_y_120 * -10.0), static_cast<short>(params_35c[0]), 0, 0);
            if (byte_194 != 0 && !owner_398->is_in_hitstun()) {
                if (static_cast<unsigned>(selector_random_roll(100)) <= 25) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(7) + 3.0;
                    pkt[2] = 7.0f;
                    SPAWN(800, 1, pkt, 3);
                }
            } else {
                if (word_36c == 0) {
                    owner_398->dispatch_character_wave_handle(1);
                    word_36c = 1;
                }
                scale_x_11c *= D(0.9f);
                scale_y_120 *= D(0.9f);
                params_35c[1] = static_cast<float>(params_35c[1] * D(0.98f));
                MOVE();
                FADE(10);
            }
            if (x_ec > 1480.0f || x_ec < -200.0 || y_f0 > 1280.0f || y_f0 < -300.0f) RETIRE();
            break;
        }
        STEP();
        if (advance_frame()) --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 4)
            --lifetime_34c;
        return;


    case 970:
        switch (sequence_index_13e) {
        case 0:
        case 1:
            params_35c[1] *= D(0.95f);
            SCALE(scale_x_11c * D(0.98f));
            rotation_12c += field_378;
            if (owner_398->is_in_hitstun()) word_36c = 2;
            if (word_36c == 0) {
                if (color_a_113 <= 240) {
                    color_a_113 += 15;
                } else {
                    color_a_113 = 255;
                    word_36c = 1;
                }
                POLAR_POSITION();
            }
            if (word_36c == 1) {
                word_36e += 1;
                POLAR_POSITION();
                word_36c = 2;
            }
            if (word_36c == 2) {
                POLAR_POSITION();
                if (color_a_113 > 5)
                    color_a_113 -= 5;
                else
                    RETIRE();
            }
            break;
        case 2:
        case 3:
            x_ec = 0.0f;
            field_378 += params_35c[1];
            field_37c = static_cast<float>(field_37c + 6.0);
            color_a_113 = static_cast<unsigned char>(128.0 - lookup_orientation_cosine_quantized_abs(field_37c) * 127.0);
            if (time_counter_144 >= params_35c[3] && color_a_113 <= 5) RETIRE();
            break;
        case 4:
        case 5:
            x_ec += params_35c[1];
            y_f0 = params_35c[0];
            if (time_counter_144 >= params_35c[3]) {
                FADE(15);
            } else if (color_a_113 <= 230) {
                color_a_113 += 25;
            } else {
                color_a_113 = 255;
            }
            break;
        case 6:
            if (time_counter_144 % 60 == 0) owner_398->dispatch_character_wave_handle(13);
            if (time_counter_144 >= params_35c[3]) RETIRE();
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (sequence_index_13e == 2 || sequence_index_13e == 3)
            setup_hitbox_bounds(field_378, 0.0f, 1024.0f, 64.0f);
        return;

    case 980:
        update_ping_pong_motion();
        FRAME_EXIT();

    case 989:
        if (owner_398->action_id_13c < 300) RETIRE();
        if (owner_398->hit_stop_196 > 0) return;
        if (sequence_index_13e == 0) {
            x_ec = facing_104 * params_35c[0] + owner_398->x_ec;
            y_f0 = owner_398->y_f0 + params_35c[1];
            scale_x_11c += D(0.001f);
            scale_y_120 += D(0.001f);
            if (color_b_110 < 250) {
                color_b_110 += 5;
            } else {
                color_b_110 = 255;
                color_g_111 += 4;
            }
            if (time_counter_144 >= 120) {
                select_sequence(2);
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 3.0f;
                spawn_parented(989, x_ec, y_f0, facing_104, 1, pkt, 3);
                color_b_110 = 255;
                color_g_111 = 255;
                color_r_112 = 255;
                return;
            }
        }
        if (sequence_index_13e == 1) {
            if (color_a_113 < 250)
                color_a_113 += 5;
            else
                color_a_113 = 255;
            scale_x_11c -= D(0.002f);
            scale_y_120 -= D(0.002f);
            if (related_39c != 0) {
                FOLLOW_RELATED();
                if (related_39c->sequence_index_13e == 2) RETIRE();
            }
        }
        if (sequence_index_13e == 2) {
            if (color_a_113 < 10) RETIRE();
            SCALE(scale_x_11c * D(0.9f));
            color_a_113 -= 10;
            color_g_111 -= 10;
            color_r_112 -= 10;
        }
        if (sequence_index_13e == 3) {
            if (color_a_113 < 5) RETIRE();
            scale_x_11c += D(0.1f);
            scale_y_120 += D(0.1f);
            color_a_113 -= 5;
            color_g_111 -= 5;
            color_r_112 -= 5;
        }
        FRAME_EXIT();

    case 990:
        switch (sequence_index_13e) {
        case 1:
            if (related_39c != 0) {
                field_378 = lookup_orientation_cosine_quantized_abs(static_cast<float>(time_counter_144)) * 80.0;
                field_37c = static_cast<float>(field_37c + 0.5);
                set_orbit_position(static_cast<float>(100.0 - field_378), static_cast<float>(time_counter_144 * 8.0),
                                   field_37c, related_39c->x_ec, related_39c->y_f0, 1.0f, 0.5f);
                if (y_f0 > related_39c->y_f0)
                    byte_358 = -1;
                else
                    byte_358 = 1;
            }
            if (word_36c == 0) {
                time_counter_144 = 0;
                if (owner_398->frame_158->state_a0 == 0) {
                    word_36c = 1;
                    replace_secondary(992, 4.0f, 7, 1, 2);
                    color_a_113 = 255;
                }
            }
            if (word_36c == 1 && owner_398->frame_158->state_a0 == 1) {
                word_36c = 0;
                color_a_113 = 0;
                release_secondary();
            }
            break;
        case 0:
            velocity_x_f4 = (owner_398->frame_158->offset_x_88 * owner_398->facing_104 + owner_398->x_ec - x_ec) *
                            facing_104 * D(0.1f);
            velocity_y_f8 = (owner_398->y_f0 - owner_398->frame_158->offset_y_8c - y_f0) * D(0.1f);
            STEP();
            break;
        }
        FRAME_EXIT();

    case 998:
        if (word_36c == 0) {
            if (owner_398->action_id_13c > 153 && owner_398->action_id_13c < 158) {
                x_ec = facing_104 * 57 + owner_398->x_ec;
                y_f0 = static_cast<float>(owner_398->y_f0 + 60.0);
            }
            if (owner_398->action_id_13c > 149 && owner_398->action_id_13c < 154) {
                x_ec = facing_104 * 57 + owner_398->x_ec;
                y_f0 = static_cast<float>(owner_398->y_f0 + 132.0);
            }
            if (owner_398->action_id_13c == 158) {
                x_ec = facing_104 * 57 + owner_398->x_ec;
                y_f0 = static_cast<float>(owner_398->y_f0 + 132.0);
            }
            if (owner_398->action_id_13c < 150 || owner_398->action_id_13c > 158) {
                word_36c = 1;
                owner_398->byte_7f5 = 0;
            }
        } else {
            FADE(20);
        }
        FRAME_EXIT();

    case 999:
        switch (sequence_index_13e) {
        case 0:
        case 1:
            owner_398->x_ec = x_ec;
            if (x_ec > 1480.0f || x_ec < -200.0) RETIRE();
            if (sequence_index_13e >= 1) velocity_y_f8 -= gravity_100;
            break;
        }
        STEP();
        if (advance_frame()) --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) {
            velocity_y_f8 = velocity_x_f4 = 15.0f;
            gravity_100 = 0.2f;
        }
        return;

    default:
        update_default_action();
        return;
    }
}

} // namespace th123
