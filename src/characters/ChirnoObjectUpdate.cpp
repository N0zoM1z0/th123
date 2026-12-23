#include "characters/ChirnoObjectUpdate.hpp"

#define D(x) static_cast<double>(x)
#define RND(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))
#define MOVE() motion_004.set_components(params_35c[0], params_35c[1])
#define STEP() { x_ec += facing_104 * velocity_x_f4; y_f0 += velocity_y_f8; }
#define RETIRE() { --lifetime_34c; return; }
#define FRAME_EXIT() { if (advance_frame()) --lifetime_34c; return; }
#define FADE(s) { if (color_a_113 >= (s)) color_a_113 -= (s); else RETIRE(); }
#define SCALE(expr) { scale_y_120 = scale_x_11c = static_cast<float>(expr); }
#define SPAWN(a, l, p, n) spawn_unparented((a), x_ec, y_f0, facing_104, (l), (p), (n))
// Bursts an ice bullet into two, three and three shards.
#define SHATTER(action) \
    { \
        owner_398->dispatch_character_wave_handle(1); \
        --lifetime_34c; \
        float pkt[3]; \
        pkt[0] = 0; \
        pkt[1] = 0; \
        pkt[2] = 4; \
        for (int n = 0; n < 2; ++n) { \
            pkt[0] = RND(360); \
            pkt[1] = RND(10); \
            SPAWN((action), 1, pkt, 3); \
        } \
        pkt[2] = 5; \
        for (int n = 0; n < 3; ++n) { \
            pkt[0] = RND(360); \
            pkt[1] = RND(10); \
            SPAWN((action), 1, pkt, 3); \
        } \
        pkt[2] = 6; \
        for (int n = 0; n < 3; ++n) { \
            pkt[0] = RND(360); \
            pkt[1] = RND(10); \
            SPAWN((action), 1, pkt, 3); \
        } \
        return; \
    }
// Shard flight: spin, resize, slow down and fall.
#define SHARD_TUMBLE(grow, fall, fade) \
    { \
        rotation_12c += field_378; \
        field_378 *= D(0.95f); \
        SCALE(scale_x_11c * D(grow)); \
        MOVE(); \
        params_35c[1] *= D(0.95f); \
        velocity_y_f8 += field_37c; \
        field_37c = static_cast<float>(field_37c - D(fall)); \
        if (field_37c <= -5.0f) field_37c = -5.0f; \
        FADE(fade); \
    }
#define SHARD_SHRINK() \
    { \
        rotation_12c += field_378; \
        field_378 *= D(0.95f); \
        SCALE(scale_x_11c * D(0.98f)); \
        MOVE(); \
        params_35c[1] *= D(0.95f); \
        field_37c -= D(0.1f); \
        FADE(10); \
    }
// Shard falling under gravity and bouncing off the ground.
#define SHARD_BOUNCE(gravity, delay, fade) \
    { \
        rotation_12c += field_378; \
        velocity_y_f8 = static_cast<float>(velocity_y_f8 - (gravity)); \
        if (velocity_y_f8 < 0.0f && y_f0 <= stage_surface_height()) { \
            velocity_y_f8 *= -0.75; \
            velocity_x_f4 *= 0.5; \
        } \
        if (time_counter_144 >= (delay)) FADE(fade); \
    }
#define SHARD_SETTLE() \
    { \
        rotation_12c += field_378; \
        field_378 *= D(0.95f); \
        SCALE(scale_x_11c * D(0.98f)); \
        MOVE(); \
        params_35c[1] *= D(0.9f); \
        FADE(10); \
    }
// Drifting cold mist left behind the larger shots.
#define MIST_PUFF(action) \
    { \
        float pkt[3]; \
        pkt[0] = 0; \
        pkt[1] = 0; \
        pkt[2] = 1; \
        if (static_cast<unsigned>(selector_random_roll(100)) <= 50) pkt[1] = 2.0f; \
        spawn_unparented((action), static_cast<float>(RND(60) + x_ec - 30.0), \
                         static_cast<float>(RND(60) + y_f0 - 30.0), facing_104, 1, pkt, 3); \
    }

// Swells the owner's charging crystal and keeps it on the emitter point.
#define FOLLOW_EMITTER() \
    { \
        scale_x_11c = static_cast<float>(scale_x_11c + D(0.05f)); \
        scale_y_120 = static_cast<float>(scale_y_120 + D(0.05f)); \
        x_ec = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec; \
        y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c; \
    }
// Frost trail left by a thrown crystal.
#define CRYSTAL_TRAIL(action) \
    { \
        if (time_counter_144 % 4 == 0) { \
            float pkt[3]; \
            pkt[0] = RND(360); \
            pkt[1] = RND(10) * D(0.1f) + 2.0; \
            pkt[2] = 4; \
            SPAWN((action), 1, pkt, 3); \
        } \
        if (time_counter_144 % 5 == 0) { \
            float pkt[3]; \
            pkt[0] = RND(360); \
            pkt[1] = RND(100) * D(0.1f) + 10.0; \
            pkt[2] = 3; \
            SPAWN((action), 1, pkt, 3); \
        } \
    }
#define CRYSTAL_DEBRIS_X() \
    static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) * (pkt[1] * 3.0) * facing_104 + x_ec)
#define CRYSTAL_DEBRIS(action, y) \
    { \
        owner_398->dispatch_character_wave_handle(4); \
        for (int n = 0; n < 4; ++n) { \
            float pkt[3]; \
            pkt[0] = -RND(180); \
            pkt[1] = RND(6) + 8.0; \
            pkt[2] = 6; \
            spawn_unparented((action), CRYSTAL_DEBRIS_X(), static_cast<float>(y), facing_104, 1, pkt, 3); \
            pkt[0] = -RND(180); \
            pkt[1] = RND(6) + 8.0; \
            pkt[2] = 7; \
            spawn_unparented((action), CRYSTAL_DEBRIS_X(), static_cast<float>(y), facing_104, 1, pkt, 3); \
            owner_398->publish_layout_scalar(3.0f); \
        } \
        RETIRE(); \
    }
#define DEBRIS_Y() (lookup_orientation_cosine_quantized_abs(-pkt[0]) * (pkt[1] * 3.0) + y_f0)
// Fade that retires the object instead of reaching zero.
#define FADE_OUT(s) { if (color_a_113 > (s)) color_a_113 -= (s); else RETIRE(); }
// Heavy chunk that drops, fading, and bounces once it lands.
#define SHARD_FALL() \
    { \
        velocity_y_f8 -= D(0.2f); \
        rotation_12c += field_378; \
        FADE_OUT(10); \
        if (velocity_y_f8 < 0.0f && y_f0 <= stage_surface_height()) { \
            velocity_y_f8 *= -0.75; \
            velocity_x_f4 *= 0.5; \
        } \
    }
// Pulsing snowball that grows above the caster.
#define CHARGE_BALL(height) \
    { \
        x_ec = owner_398->x_ec; \
        y_f0 = static_cast<float>(owner_398->y_f0 + (height)); \
        SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 2.0)) * 0.25 + field_378); \
        field_378 += D(0.01f); \
    }
// One flake of the freezing ring around the captured target.
#define RING_FLAKE(layer) \
    spawn_unparented(811, \
                     static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) * 150.0 * facing_104 + x_ec), \
                     static_cast<float>(lookup_orientation_sine_quantized_abs(-pkt[0]) * 25.0 + y_f0), facing_104, \
                     (layer), pkt, 3)
// Cold air shed by a rolling snowball.
#define FROST_SPARK_INTO(action) \
    { \
        pkt[0] = -RND(360); \
        pkt[1] = RND(5) + 5.0; \
        pkt[2] = 2; \
        spawn_unparented((action), \
                         static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) * 50.0 * facing_104 + x_ec), \
                         static_cast<float>(lookup_orientation_sine_quantized_abs(-pkt[0]) * 50.0 + y_f0), facing_104, \
                         1, pkt, 3); \
    }
#define FROST_SPARK(action) \
    { \
        float pkt[3]; \
        FROST_SPARK_INTO(action); \
    }
// Breaks a snowball into flying lumps and a fan of flakes.
#define SNOWBALL_BURST_INTO(action, lumps, flakes, lump_speed, flake_speed, lift) \
    { \
        for (int n = 0; n < (lumps); ++n) { \
            pkt[0] = -RND(360); \
            pkt[1] = RND(7) + (lump_speed); \
            pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(10)) > 5) + 8.0); \
            spawn_unparented((action), \
                             static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) * \
                                                    (pkt[1] * 5.0 * scale_x_11c) * facing_104 + x_ec), \
                             static_cast<float>(lookup_orientation_sine_quantized_abs(-pkt[0]) * \
                                                    (pkt[1] * 5.0 * scale_y_120) + y_f0 lift), \
                             facing_104, 1, pkt, 3); \
        } \
        for (float n = 0; n < (flakes); n += 1.0) { \
            pkt[0] = static_cast<float>(n * 45.0 - RND(30)); \
            pkt[1] = RND(2) + (flake_speed); \
            pkt[2] = 2; \
            spawn_unparented((action), \
                             static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) * 50.0 * facing_104 + \
                                                x_ec), \
                             static_cast<float>(lookup_orientation_sine_quantized_abs(-pkt[0]) * 50.0 + y_f0 lift), \
                             facing_104, 1, pkt, 3); \
        } \
    }
#define SNOWBALL_BURST(action, lumps, flakes, lump_speed, flake_speed, lift) \
    { \
        float pkt[3]; \
        SNOWBALL_BURST_INTO(action, lumps, flakes, lump_speed, flake_speed, lift); \
    }
// Copies the placement of the object this one decorates.
#define FOLLOW_RELATED() \
    { \
        if (related_39c == 0) RETIRE(); \
        x_ec = related_39c->x_ec; \
        y_f0 = related_39c->y_f0; \
        SCALE(related_39c->scale_x_11c); \
    }
// Pair of puffs thrown off by the ice block while it carries the target.
#define BLOCK_PUFFS() \
    { \
        float pkt[3]; \
        { \
            pkt[0] = RND(360); \
            pkt[1] = RND(3); \
            pkt[2] = 2; \
            SPAWN(822, 1, pkt, 3); \
        } \
        { \
            pkt[0] = RND(360); \
            pkt[1] = RND(6); \
            pkt[2] = 3; \
            spawn_unparented(822, static_cast<float>(RND(100) + x_ec - 50.0), \
                             static_cast<float>(RND(100) + y_f0 - 50.0), facing_104, 1, pkt, 3); \
        } \
    }
// The frozen target breaks out of the block in two showers of chips.
#define BLOCK_CHIPS() \
    { \
        float pkt[3]; \
        for (int n = 0; n < 12; ++n) { \
            pkt[0] = RND(360); \
            pkt[1] = RND(6) + 5.0; \
            pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(100)) > 50) + 8.0); \
            spawn_unparented(822, static_cast<float>(x_ec + 50.0 - RND(100)), \
                             static_cast<float>(RND(250) + y_f0), facing_104, 1, pkt, 3); \
        } \
        for (int n = 0; n < 6; ++n) { \
            pkt[0] = RND(360); \
            pkt[1] = RND(4) + 3.0; \
            pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(100)) > 50) + 8.0); \
            spawn_unparented(822, static_cast<float>(x_ec + 30.0 - RND(60)), \
                             static_cast<float>(RND(200) + y_f0), facing_104, 1, pkt, 3); \
        } \
    }
// Keeps the frozen target inside the block while it slides.
#define CARRY_TARGET() \
    { \
        target_170->x_ec = x_ec; \
        target_170->y_f0 = static_cast<float>(y_f0 + 20.0); \
    }
#define FALL_TO_FLOOR() \
    { \
        if (y_f0 > stage_surface_height()) { \
            velocity_y_f8 = static_cast<float>(velocity_y_f8 - 0.5); \
            if (velocity_y_f8 + y_f0 <= stage_surface_height()) { \
                y_f0 = stage_surface_height(); \
                velocity_y_f8 = 0; \
            } \
        } \
    }
// Keeps the object in the caster's hand, matching the caster's facing.
#define FOLLOW_CASTER_HAND() \
    { \
        facing_104 = owner_398->facing_104; \
        x_ec = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec; \
        y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c; \
    }
#define HAND_MIST() \
    { \
        float pkt[3]; \
        pkt[0] = RND(360); \
        pkt[1] = RND(3) + 2.0; \
        pkt[2] = 5.0f; \
        SPAWN(848, 1, pkt, 3); \
    }
#define HAND_SWELL(growth) \
    { \
        scale_x_11c = static_cast<float>(scale_x_11c + D(growth)); \
        if (scale_x_11c > 1.0f) scale_x_11c = 1.0f; \
        scale_y_120 = scale_x_11c; \
    }
#define PILLAR_FLAKE(layer) \
    spawn_unparented(851, \
                     static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) * 150.0 * facing_104 + x_ec), \
                     static_cast<float>(lookup_orientation_sine_quantized_abs(-pkt[0]) * 25.0 + y_f0), facing_104, \
                     (layer), pkt, 3)
#define BURST_SPIKE() \
    spawn_unparented(852, \
                     static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) * 80.0 * facing_104 + x_ec), \
                     static_cast<float>(lookup_orientation_sine_quantized_abs(-pkt[0]) * 20.0 + y_f0), facing_104, \
                     1, pkt, 3)
#define SHORT_SPIKE() \
    spawn_unparented(855, \
                     static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) * 80.0 * facing_104 + x_ec), \
                     static_cast<float>(lookup_orientation_sine_quantized_abs(-pkt[0]) * 20.0 + y_f0), facing_104, \
                     1, pkt, 3)
// Opening burst of a freeze field: a scattered cloud, a ring of eight and a core.
#define FROST_NOVA() \
        if (sequence_index_13e == 0 && frame_timer_142 == 0 && frame_index_140 == 1) { \
            float pkt[3]; \
            for (int n = 0; n < 16; ++n) { \
                pkt[0] = static_cast<float>(-RND(160) - 10.0); \
                pkt[1] = RND(4) + 10.0; \
                pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(100)) > 50) + 1.0); \
                spawn_unparented(858, \
                                 static_cast<float>((lookup_orientation_cosine_quantized_abs(-pkt[0]) * 135.0 + \
                                                     200.0) * facing_104 + x_ec), \
                                 y_f0, facing_104, 1, pkt, 3); \
            } \
            pkt[2] = 4; \
            for (float n = 0; n < 8.0f; n += 1.0) { \
                pkt[0] = static_cast<float>(n * 45.0 + 22.5); \
                pkt[1] = RND(4) + 16.0; \
                spawn_unparented(858, \
                                 static_cast<float>((lookup_orientation_cosine_quantized_abs(-pkt[0]) * 80.0 + \
                                                     200.0) * facing_104 + x_ec), \
                                 static_cast<float>(lookup_orientation_sine_quantized_abs(-pkt[0]) * 15.0 + y_f0), \
                                 facing_104, static_cast<signed char>(1 - (-lookup_orientation_sine_quantized_abs(-pkt[0]) >= 0.0f) * 2), \
                                 pkt, 3); \
            } \
            pkt[2] = 5.0f; \
            spawn_unparented(858, static_cast<float>(facing_104 * 200 + x_ec), y_f0, facing_104, -1, pkt, 3); \
        }
// A mote of the storm core, drawn behind or in front according to its phase.
#define ORBIT_MOTE(phase) \
    spawn_parented(856, x_ec, y_f0, facing_104, \
                   static_cast<signed char>(1 - (lookup_orientation_sine_quantized_abs(phase) >= 0.0f) * 2), pkt, 3)
// Flash-freeze cores circling the point their caster holds them at.
#define SATELLITE_PLACE(height) \
    { \
        x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] * facing_104 + owner_398->x_ec; \
        y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * params_35c[1] + owner_398->y_f0 + (height); \
    }
#define SATELLITE(holding, height) \
    { \
        params_35c[1] *= D(0.95f); \
        SCALE(scale_x_11c * D(0.98f)); \
        rotation_12c += field_378; \
        if (word_36c == 0) { \
            if (color_a_113 <= 240) { \
                color_a_113 += 15; \
            } else { \
                color_a_113 = 255; \
                word_36c = 1; \
            } \
            if (holding) { \
                SATELLITE_PLACE(height); \
                if (word_36e >= 20) word_36c = 2; \
            } else { \
                word_36c = 2; \
            } \
        } \
        if (word_36c == 1) { \
            ++word_36e; \
            if (holding) { \
                SATELLITE_PLACE(height); \
                if (word_36e >= 20) word_36c = 2; \
            } else { \
                word_36c = 2; \
            } \
        } \
        if (word_36c == 2) { \
            if (holding) SATELLITE_PLACE(height); \
            FADE_OUT(5); \
        } \
    }
#define ICE_CHIPS_INTO(action, count, kind) \
    for (int n = 0; n < (count); ++n) { \
        pkt[0] = -RND(180); \
        pkt[1] = RND(5) + 5.0; \
        pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(10)) > 5) + (kind)); \
        SPAWN((action), 1, pkt, 3); \
    }
#define ICE_CHIPS(action, count, kind) \
    { \
        float pkt[3]; \
        ICE_CHIPS_INTO(action, count, kind); \
    }
#define ICE_FLIGHT(fall) \
    velocity_y_f8 = static_cast<float>(velocity_y_f8 - D(fall)); \
    rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
#define ICE_LANDED() (field_190 != 0 || owner_398->is_in_hitstun() || y_f0 <= stage_surface_height())
#define BARRIER_PULSE(growth) \
    x_ec = owner_398->x_ec; \
    y_f0 = static_cast<float>(owner_398->y_f0 + 100.0); \
    SCALE(lookup_orientation_sine_quantized_abs(time_counter_144 * 2.0f) * 0.25 + field_378); \
    field_378 += D(growth);
// Keeps a muzzle effect on the point its caster is firing from.
#define FOLLOW_MUZZLE() \
    { \
        facing_104 = owner_398->facing_104; \
        x_ec = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec; \
        y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c; \
    }
// The muzzle effect dies with its animation.
#define MUZZLE_EXIT() \
    { \
        if (advance_frame()) --lifetime_34c; \
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) \
            --lifetime_34c; \
        return; \
    }

namespace th123 {

void ChirnoObjectUpdateView::update_action_state() {
    ChirnoUpdateOwnerView *owner = owner_398;

    switch (action_id_13c) {
    case 800:
        if (field_190 == 5 || is_out_of_arena()) RETIRE();
        switch (sequence_index_13e) {
        case 0:
        case 7:
            if (emit_repeated(0, 0, 3)) RETIRE();
            MOVE();
            params_35c[1] += 0.25;
            if (frame_timer_142 > 180 || field_190 != 0 || y_f0 <= stage_surface_height()) SHATTER(800);
            break;
        case 1:
            SCALE(scale_x_11c * D(0.85f));
            FADE(25);
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.05f, 5);
            break;
        case 3:
            SHARD_SHRINK();
            break;
        case 4:
        case 5:
            SHARD_BOUNCE(0.5, word_36c, 10);
            break;
        case 6:
            SHARD_SETTLE();
            break;
        }
        STEP();
        FRAME_EXIT();

    case 801:
        if (field_190 == 5 || is_out_of_arena()) RETIRE();
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 2, 2)) RETIRE();
            MOVE();
            params_35c[1] = static_cast<float>(params_35c[1] + 0.75);
            if (params_35c[1] >= 22.5f) params_35c[1] = 22.5f;
            advance_six(0);
            if (field_190 == 4) byte_194 = 0;
            if (field_190 != 0 && field_190 != 4) params_35c[1] = 3.0f;
            if (field_190 != 0 && byte_194 > 0) {
                if (++word_36c >= 2) {
                    word_36c = 0;
                    field_190 = 0;
                }
            }
            if (time_counter_144 % 4 == 0) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = RND(8) + 10.0;
                pkt[2] = 3;
                SPAWN(801, 1, pkt, 3);
            }
            if (time_counter_144 % 5 == 0) {
                float pkt[3];
                pkt[0] = params_35c[0];
                pkt[1] = static_cast<float>(time_counter_144 * 6);
                pkt[2] = 1;
                SPAWN(801, 1, pkt, 3);
            }
            if (time_counter_144 % 3 == 0) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = RND(8);
                pkt[2] = 2;
                SPAWN(801, 1, pkt, 3);
            }
            if (frame_timer_142 > 180 || byte_194 <= 0 || y_f0 <= stage_surface_height()) SHATTER(801);
            break;
        case 1:
            SCALE(scale_x_11c + D(0.1f));
            rotation_12c += 8.0;
            FADE(15);
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.05f, 5);
            break;
        case 3:
            SHARD_SHRINK();
            break;
        case 4:
        case 5:
            SHARD_BOUNCE(0.5, word_36c, 10);
            break;
        case 6:
            SHARD_SETTLE();
            break;
        }
        STEP();
        FRAME_EXIT();

    case 802:
        if (field_190 == 5 || is_out_of_arena()) RETIRE();
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 0, 3)) RETIRE();
            MOVE();
            params_35c[1] += 0.25;
            if (frame_timer_142 > 180 || field_190 != 0) SHATTER(802);
            break;
        case 1:
            SCALE(scale_x_11c * D(0.85f));
            FADE(25);
            break;
        case 2:
            rotation_12c += field_378;
            field_378 *= D(0.95f);
            SCALE(scale_x_11c * D(1.005f));
            MOVE();
            velocity_y_f8 *= 0.25;
            params_35c[1] *= D(0.95f);
            velocity_y_f8 += field_37c;
            field_37c = static_cast<float>(field_37c - D(0.05f));
            if (field_37c <= -5.0f) field_37c = -5.0f;
            FADE(5);
            break;
        case 3:
            SHARD_SHRINK();
            break;
        case 4:
        case 5:
            SHARD_BOUNCE(0.5, word_36c, 10);
            break;
        case 6:
            SHARD_SETTLE();
            break;
        case 7:
            if (emit_repeated(0, 2, 3)) RETIRE();
            if (y_f0 <= stage_surface_height()) {
                owner_398->dispatch_character_wave_handle(1);
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 1;
                SPAWN(802, 1, pkt, 3);
                for (float n = 0; n < 5.0f; n += 1.0) {
                    pkt[0] = RND(8) + (20.0 - params_35c[0] - n * 10.0) - 4.0;
                    pkt[1] = RND(6) + 17.5;
                    pkt[2] = 0;
                    SPAWN(802, 1, pkt, 3);
                }
                for (float n = 0; n < 12.0f; n += 1.0) {
                    pkt[0] = RND(8) + n * 30.0 - 4.0;
                    pkt[1] = 25.0f;
                    pkt[2] = 2;
                    if (lookup_orientation_sine_quantized_abs(-pkt[0]) >= 0.0f)
                        word_36c = -1;
                    else
                        word_36c = 1;
                    SPAWN(802, static_cast<signed char>(word_36c), pkt, 3);
                }
                for (float n = 0; n < 12.0f; n += 1.0) {
                    pkt[0] = -RND(180);
                    pkt[1] = RND(15) + 10.0;
                    pkt[2] = 3;
                    SPAWN(802, 1, pkt, 3);
                }
                RETIRE();
            }
            break;
        }
        STEP();
        FRAME_EXIT();

    case 805:
        switch (sequence_index_13e) {
        case 0:
            if (field_190 == 5) RETIRE();
            if (emit_repeated(0, 1, 4)) RETIRE();
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.92f));
            MOVE();
            if (time_counter_144 % 3 == 0) MIST_PUFF(805);
            if (time_counter_144 % 4 == 0) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = RND(50) * D(0.1f) + 5.0;
                pkt[2] = 4;
                SPAWN(805, 1, pkt, 3);
            }
            if (advance_six(10)) RETIRE();
            if (field_190 != 0) {
                if (field_190 == 4) {
                    byte_194 = 0;
                } else if (++word_36c >= 10) {
                    field_190 = 0;
                    word_36c = 0;
                }
            }
            if (is_out_of_arena()) RETIRE();
            if (time_counter_144 > 45 || byte_194 <= 0 || params_35c[1] <= 3.0f) RETIRE();
            STEP();
            break;
        case 1:
        case 2:
            if (time_counter_144 >= 40) {
                velocity_y_f8 -= D(0.3f);
                rotation_12c += field_378;
                FADE(16);
            } else {
                scale_x_11c = static_cast<float>(scale_x_11c + D(0.2f));
                if (scale_x_11c >= field_37c) scale_x_11c = field_37c;
                scale_y_120 = scale_x_11c;
            }
            STEP();
            break;
        case 3:
            SCALE(scale_x_11c * D(0.65f));
            FADE(40);
            break;
        case 4:
            rotation_12c += field_378;
            field_378 *= D(0.95f);
            SCALE(scale_x_11c * D(1.005f));
            MOVE();
            params_35c[1] *= D(0.95f);
            velocity_y_f8 += field_37c;
            field_37c = static_cast<float>(field_37c - D(0.1f));
            if (field_37c <= -5.0f) field_37c = -5.0f;
            FADE(5);
            STEP();
            break;
        }
        FRAME_EXIT();

    case 806:
        switch (sequence_index_13e) {
        case 0:
            if (field_190 == 5) RETIRE();
            if (emit_repeated(0, 2, 5)) RETIRE();
            aim_towards_target(0.0f, 1.0f, 100.0f);
            MOVE();
            if (time_counter_144 % 3 == 0) MIST_PUFF(806);
            if (time_counter_144 % 3 == 0) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = RND(100) * D(0.1f) + 10.0;
                pkt[2] = 4;
                SPAWN(806, 1, pkt, 3);
            }
            if (time_counter_144 % 2 == 0) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 5;
                SPAWN(806, 1, pkt, 3);
            }
            if (is_out_of_arena()) RETIRE();
            STEP();
            break;
        case 1:
        case 2:
            if (time_counter_144 < 40 && !emit_repeated(0, 0, 0)) {
                scale_x_11c = static_cast<float>(scale_x_11c + D(0.2f));
                if (scale_x_11c >= field_37c) scale_x_11c = field_37c;
                scale_y_120 = scale_x_11c;
            } else {
                owner_398->dispatch_character_wave_handle(1);
                --lifetime_34c;
                float pkt[3];
                for (int n = 0; n < 2; ++n) {
                    pkt[0] = RND(360);
                    pkt[1] = RND(3) + 3.0;
                    pkt[2] = 6;
                    SPAWN(806, 1, pkt, 3);
                }
                for (int n = 0; n < 2; ++n) {
                    pkt[0] = RND(360);
                    pkt[1] = RND(4) + 4.0;
                    pkt[2] = 7;
                    SPAWN(806, 1, pkt, 3);
                }
            }
            STEP();
            break;
        case 3:
            SCALE(scale_x_11c + D(0.1f));
            if (time_counter_144 >= 2) byte_194 = 0;
            FADE(40);
            break;
        case 4:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            STEP();
            break;
        case 5:
            if (emit_repeated(0, 0, 0)) RETIRE();
            if (time_counter_144 >= 40) {
                --lifetime_34c;
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = 0;
                pkt[2] = 3;
                SPAWN(806, 1, pkt, 3);
                for (int n = 0; n < 3; ++n) {
                    pkt[0] = RND(360);
                    pkt[1] = RND(4) + 6.0;
                    pkt[2] = 4;
                    SPAWN(806, 1, pkt, 3);
                }
                return;
            }
            break;
        case 6:
        case 7:
            SHARD_BOUNCE(D(0.2f), 0, 15);
            STEP();
            break;
        }
        FRAME_EXIT();

    case 807:
        switch (sequence_index_13e) {
        case 0:
            if (owner_398->action_id_13c != 412) RETIRE();
            FOLLOW_EMITTER();
            if (owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 4) {
                next_sequence_block();
                owner_398->dispatch_character_wave_handle(3);
                velocity_x_f4 = 5.0f;
                velocity_y_f8 = 17.5f;
                return;
            }
            if (owner_398->sequence_index_13e == 4 && owner_398->frame_index_140 == 2) {
                select_sequence(2);
                owner_398->dispatch_character_wave_handle(3);
                velocity_x_f4 = 2.5f;
                velocity_y_f8 = 35.0f;
                return;
            }
            break;
        case 1:
        case 2: {
            if (field_190 == 5) RETIRE();
            if (emit_repeated(0, 2, 5)) RETIRE();
            rotation_12c -= 12.0;
            advance_six(0);
            int low = static_cast<int>(scale_x_11c * -20.0);
            int high = static_cast<int>(scale_x_11c * 20.0);
            publish_bounds(low, high, high, low, static_cast<short>(params_35c[0]), 0, 0);
                        if (!(y_f0 < stage_surface_height()) && byte_194 > 0 && health_184 > -1000) {
                CRYSTAL_TRAIL(807);
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 < -100.0) RETIRE();
                velocity_y_f8 -= 0.5;
                STEP();
            } else {
                CRYSTAL_DEBRIS(807, DEBRIS_Y());
            }
            break;
        }
        case 3:
            SHARD_TUMBLE(0.95f, 0.05f, 10);
            STEP();
            break;
        case 4:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            STEP();
            break;
        case 6:
        case 7:
            SHARD_BOUNCE(D(0.2f), 0, 15);
            STEP();
            break;
        }
        FRAME_EXIT();

    case 808:
        switch (sequence_index_13e) {
        case 0:
            if (time_counter_144 % 6 == 0) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = 2;
                pkt[2] = 4;
                spawn_unparented(808, x_ec, y_f0 - frame_158->offset_y_9c * scale_y_120, facing_104, 1, pkt, 3);
            }
            if (owner_398->action_id_13c != 416 && owner_398->action_id_13c != 412) RETIRE();
            if (owner_398->sequence_index_13e == 3) RETIRE();
            FOLLOW_EMITTER();
            if (owner_398->sequence_index_13e == 2 && owner_398->frame_index_140 == 1) {
                owner_398->dispatch_character_wave_handle(3);
                next_sequence_block();
                velocity_x_f4 = static_cast<float>(owner_398->velocity_x_f4 + 7.5);
                velocity_y_f8 = static_cast<float>(owner_398->velocity_y_f8 + 10.0);
                return;
            }
            break;
        case 1:
        case 2:
            if (field_190 == 5) RETIRE();
            if (emit_repeated(0, 2, 5)) RETIRE();
            advance_six(0);
            publish_bounds(static_cast<int>(scale_x_11c * -25.0), static_cast<int>(scale_y_120 * -50.0),
                           static_cast<int>(scale_x_11c * 25.0), 0, static_cast<short>(params_35c[0]), 0, 0);
                        if (!(y_f0 < stage_surface_height()) && byte_194 > 0 && health_184 > -1000) {
                CRYSTAL_TRAIL(808);
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 < -100.0) RETIRE();
                velocity_y_f8 -= 0.75;
                STEP();
            } else {
                CRYSTAL_DEBRIS(808, DEBRIS_Y() + scale_y_120 * 24.0);
            }
            break;
        case 3:
            SHARD_TUMBLE(0.95f, 0.05f, 10);
            STEP();
            break;
        case 4:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            STEP();
            break;
        case 6:
        case 7:
            SHARD_BOUNCE(D(0.2f), 0, 15);
            STEP();
            break;
        }
        FRAME_EXIT();

    case 810:
        switch (sequence_index_13e) {
        case 0:
            if (word_36c == 0) {
                if (owner_398->action_id_13c >= 500 && owner_398->action_id_13c <= 503 &&
                    owner_398->sequence_index_13e <= 1) {
                    CHARGE_BALL(220.0);
                    if (time_counter_144 % (17 - owner_398->field_7d0) == 0) {
                        float pkt[3];
                        pkt[0] = 0;
                        pkt[1] = 0;
                        pkt[2] = 1;
                        spawn_unparented(810, static_cast<float>(x_ec + 50.0 - RND(100)),
                                         static_cast<float>(y_f0 + 50.0 - RND(100)), facing_104, 1, pkt, 3);
                    }
                } else {
                    word_36c = 1;
                }
            } else {
                SCALE(scale_x_11c * D(0.9f));
                FADE_OUT(10);
            }
            break;
        case 1:
        case 4:
            SCALE(scale_x_11c * D(0.85f));
            FADE_OUT(15);
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 5:
            if (field_190 == 5) RETIRE();
            if (emit_repeated(0, 0, 4)) RETIRE();
            if (field_190 != 0) {
                owner_398->dispatch_character_wave_handle(1);
                for (int n = 0; n < 4; ++n) {
                    float pkt[3];
                    pkt[0] = -RND(180);
                    pkt[1] = RND(5) + 5.0;
                    pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(10)) > 5) + 8.0);
                    SPAWN(810, 1, pkt, 3);
                }
                RETIRE();
            }
            break;
        case 8:
        case 9:
            SHARD_FALL();
            break;
        case 10:
            rotation_12c += params_35c[0];
            params_35c[0] *= D(0.95f);
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.85f));
            if (params_35c[1] <= D(0.025f)) params_35c[1] = 0.025f;
            SCALE(scale_x_11c + params_35c[1]);
            FADE(10);
            break;
        }
        if (is_out_of_arena()) RETIRE();
        STEP();
        FRAME_EXIT();

    case 811:
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 3, 5)) RETIRE();
            if (word_36c == 0) {
                if (owner_398->action_id_13c < 505 || owner_398->action_id_13c > 508) RETIRE();
                CHARGE_BALL(300.0);
                if (owner_398->sequence_index_13e == 2) word_36c = 1;
            } else {
                MOVE();
                if (y_f0 < stage_surface_height()) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 10.0f;
                    spawn_unparented(811, x_ec, stage_surface_height(), facing_104, 1, pkt, 3);
                    pkt[2] = 4;
                    spawn_unparented(811, x_ec, stage_surface_height(), facing_104, 1, pkt, 3);
                    for (float n = 0; n < 8.0f; n += 1.0) {
                        pkt[0] = RND(30) + n * 45.0;
                        pkt[1] = 15.0f;
                        pkt[2] = 2.0f;
                        spawn_unparented(811, x_ec, stage_surface_height(), facing_104, 1, pkt, 3);
                    }
                    for (int n = 0; n < 15; ++n) {
                        pkt[0] = RND(180);
                        pkt[1] = RND(15) + 5.0;
                        pkt[2] = 3;
                        spawn_unparented(811, x_ec, stage_surface_height(), facing_104, 1, pkt, 3);
                    }
                    RETIRE();
                }
            }
            break;
        case 1:
            SCALE(scale_x_11c * D(0.85f));
            FADE_OUT(15);
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 4:
            SCALE(scale_x_11c + D(0.2f));
            FADE_OUT(20);
            break;
        case 5:
            if (field_190 == 5) RETIRE();
            if (field_378 <= scale_x_11c * 100.0) {
                field_378 += 20.0;
                x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 20.0 * facing_104 + x_ec;
                y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * 20.0 + y_f0;
            } else {
                byte_194 = 0;
            }
            if (time_counter_144 >= params_35c[1]) {
                SCALE(scale_x_11c * D(0.99f));
                FADE(7);
            }
            break;
        case 6:
            if (field_190 == 5) RETIRE();
            if (field_378 <= scale_x_11c * 230.0) {
                field_378 += 50.0;
                x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 50.0 * facing_104 + x_ec;
                y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * 50.0 + y_f0;
            } else {
                byte_194 = 0;
            }
            if (time_counter_144 >= params_35c[1]) {
                SCALE(scale_x_11c * D(0.98f));
                FADE(7);
            }
            break;
        case 7:
            break;
        case 8:
        case 9:
            SHARD_FALL();
            break;
        case 10:
            if (emit_repeated(0, 0, 0)) RETIRE();
            if (target_170->health_184 <= 0) RETIRE();
            if (time_counter_144 >=
                (owner_398->skill_level_6a8 + 4) * 60 + static_cast<int>(params_35c[3]))
                RETIRE();
            if ((owner_398->action_id_13c == 505 || owner_398->action_id_13c == 506) &&
                owner_398->sequence_index_13e == 0)
                RETIRE();
            if (time_counter_144 % 6 == 0) {
                float pkt[3];
                pkt[0] = static_cast<float>(time_counter_144 * 4.0);
                pkt[1] = 3;
                pkt[2] = 2;
                if (lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 4.0)) > 0.0f) {
                    RING_FLAKE(-1);
                    pkt[0] = static_cast<float>(pkt[0] + 180.0);
                    RING_FLAKE(1);
                } else {
                    RING_FLAKE(1);
                    pkt[0] = static_cast<float>(pkt[0] + 180.0);
                    RING_FLAKE(-1);
                }
            }
            {
                ChirnoUpdateOwnerView *foe = target_170;
                if (!target_170->check_469f50() && !target_170->check_469f30() &&
                    absolute_scalar_float(foe->x_ec - x_ec) < 150.0f &&
                    absolute_scalar_float(foe->y_f0 - y_f0) < 100.0) {
                    owner_398->dispatch_character_wave_handle(7);
                    float pkt[3];
                    pkt[1] = 30.0f;
                    pkt[2] = 5.0f;
                    for (float n = 0; n < 6.0f; n += 1.0) {
                        pkt[0] = static_cast<float>(-85.0 - RND(10));
                        float dy = static_cast<float>(RND(40) - 20.0);
                        spawn_unparented(811, static_cast<float>(RND(100) + x_ec - 175.0 + n * 50.0),
                                         static_cast<float>(dy + y_f0 - 120.0), facing_104,
                                         static_cast<signed char>(1 - (dy > 0.0f) * 2), pkt, 3);
                    }
                    pkt[2] = 6.0f;
                    for (float n = 0; n < 3.0f; n += 1.0) {
                        pkt[0] = static_cast<float>(-85.0 - RND(10));
                        float dy = static_cast<float>(RND(20) - 10.0);
                        spawn_unparented(811, static_cast<float>(RND(60) + x_ec - 130.0 + n * 100.0),
                                         static_cast<float>(dy + y_f0 - 240.0), facing_104,
                                         static_cast<signed char>(1 - (dy > 0.0f) * 2), pkt, 3);
                    }
                    pkt[2] = 11.0f;
                    SPAWN(811, 1, pkt, 3);
                    RETIRE();
                }
            }
            break;
        case 11:
            if (time_counter_144 >= 10) RETIRE();
            break;
        }
        STEP();
        FRAME_EXIT();

    case 812:
        switch (sequence_index_13e) {
        case 0:
            if (x_ec > 1600.0 || x_ec < -320.0f || y_f0 < -480.0 || y_f0 > 1280.0f) RETIRE();
            if (word_374 == 0 && !(owner->action_id_13c >= 510 && owner->action_id_13c <= 514 &&
                                   owner->sequence_index_13e < 5)) {
                field_378 = field_37c;
                word_374 = 1;
            }
            field_37c = static_cast<float>(field_37c + 15.0);
            if (field_37c >= field_378) {
                field_37c = field_378;
                MOVE();
            }
            if (word_36c == 0) {
                publish_bounds(0, static_cast<int>(scale_y_120 * 20.0), static_cast<int>(field_37c),
                               static_cast<int>(scale_y_120 * -20.0), static_cast<short>(params_35c[0]), 0, 0);
                advance_six(0);
                if (field_190 != 0 && ++word_36e >= 3) {
                    field_190 = 0;
                    word_36e = 0;
                }
                if (byte_194 <= 0) {
                    word_36c = 1;
                    return;
                }
                if (owner->action_id_13c > 49 && owner->action_id_13c < 150) RETIRE();
            } else {
                byte_194 = 0;
                scale_y_120 = static_cast<float>(scale_y_120 * D(0.85f));
                if (scale_y_120 <= D(0.05f)) RETIRE();
            }
            STEP();
            break;
        case 1:
            rotation_12c = RND(360);
            if (emit_repeated(0, 0, 2)) RETIRE();
            if (related_39c != 0) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
                if (related_39c->word_36c != 0) {
                    SCALE(scale_x_11c * D(0.85f));
                    if (scale_x_11c < D(0.05f)) RETIRE();
                }
            } else {
                SCALE(scale_x_11c * D(0.85f));
                if (scale_x_11c < 0.01f) RETIRE();
            }
            break;
        case 2:
            rotation_12c = RND(360);
            if (emit_repeated(0, 1, 4)) RETIRE();
            if (related_39c == 0) RETIRE();
            {
                float reach = related_39c->field_37c;
                x_ec = lookup_orientation_cosine_quantized_abs(-related_39c->rotation_12c) * reach *
                           related_39c->facing_104 +
                       related_39c->x_ec;
                y_f0 = lookup_orientation_sine_quantized_abs(-related_39c->rotation_12c) * reach +
                       related_39c->y_f0;
            }
            if (related_39c->word_36c != 0) {
                scale_x_11c = scale_y_120 = static_cast<float>(scale_y_120 * D(0.8f));
                if (scale_y_120 <= D(0.05f)) RETIRE();
            }
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (sequence_index_13e == 0) setup_hitbox_bounds(0.0f, 0.0f, field_37c, 256.0f);
        return;

    case 815:
        switch (sequence_index_13e) {
        case 0:
            FOLLOW_RELATED();
            break;
        case 1:
        case 4:
            SCALE(scale_x_11c * D(0.85f));
            FADE_OUT(15);
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            STEP();
            FRAME_EXIT();
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 5:
        case 6:
            if (owner->hit_stop_196 <= 0)
                rotation_12c += owner_398->velocity_x_f4 / (scale_x_11c * 310.0) * 360.0;
            if (field_190 == 5) RETIRE();
            if (owner_398->action_id_13c == 520 || owner_398->action_id_13c == 521) {
                if (owner_398->sequence_index_13e == 1 && word_36c == 0) {
                    word_36c = 1;
                    byte_194 = 99;
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 0;
                    spawn_parented(815, x_ec, y_f0, facing_104, -1, pkt, 3);
                }
                if (owner_398->sequence_index_13e == 3) {
                    byte_194 = 1;
                    field_190 = 0;
                    select_sequence(7);
                    velocity_x_f4 = static_cast<float>(owner_398->velocity_x_f4 + 2.0);
                    return;
                }
                if (owner_398->velocity_x_f4 > 0.0f && owner_398->hit_stop_196 <= 0) scale_x_11c += D(0.02f);
            }
            scale_y_120 = scale_x_11c;
            {
                int low = static_cast<int>(scale_x_11c * -50.0);
                int high = static_cast<int>(scale_x_11c * 50.0);
                publish_bounds(low, high, high, low, static_cast<short>(params_35c[0]), 0, 0);
            }
            x_ec = static_cast<float>((scale_x_11c * 50.0 + 40.0) * facing_104 + owner_398->x_ec);
            y_f0 = static_cast<float>(owner_398->y_f0 + scale_y_120 * 50.0);
            if (time_counter_144 % 2 == 0) FROST_SPARK(815);
            if (field_190 != 0 && byte_194 > 0) {
                if (++word_36e > 15) {
                    word_36e = 0;
                    field_190 = 0;
                }
                owner_398->field_190 = field_190;
            }
            if (health_184 <= 0 || y_f0 - scale_y_120 * 50.0 < stage_surface_height() ||
                ((x_ec > 1280.0f || x_ec < 0.0f) && owner_398->time_counter_144 >= 30 &&
                 owner_398->sequence_index_13e == 1) ||
                (owner_398->action_id_13c != 520 && owner_398->action_id_13c != 521)) {
                SNOWBALL_BURST(815, 12, 8.0f, 3.0, 8.0, );
                if (owner_398->action_id_13c == 520 || owner_398->action_id_13c == 521) owner_398->field_7d0 = 1;
                owner_398->dispatch_character_wave_handle(10);
                RETIRE();
            }
            break;
        case 7:
            rotation_12c += velocity_x_f4 / (scale_x_11c * 310.0) * 360.0;
            if (field_190 == 5) RETIRE();
            {
                int low = static_cast<int>(scale_x_11c * -50.0);
                int high = static_cast<int>(scale_x_11c * 50.0);
                publish_bounds(low, high, high, low, static_cast<short>(params_35c[0]), 0, 0);
            }
            if (time_counter_144 % 2 == 0) FROST_SPARK(815);
            if (y_f0 - scale_y_120 * 50.0 > stage_surface_height()) velocity_y_f8 -= 0.5;
            if (y_f0 - scale_y_120 * 50.0 <= stage_surface_height() &&
                y_f0 - scale_y_120 * 50.0 + 5.0 >= stage_surface_height()) {
                y_f0 = static_cast<float>(stage_surface_height() + scale_y_120 * 50.0);
                velocity_y_f8 = 0;
            }
            advance_six(0);
            if (health_184 <= 0 || y_f0 - scale_y_120 * 50.0 + 5.0 < stage_surface_height() || field_190 != 0) {
                SNOWBALL_BURST(815, 12, 8.0f, 3.0, 8.0, );
                owner_398->dispatch_character_wave_handle(10);
                RETIRE();
            }
            break;
        case 8:
        case 9:
            SHARD_FALL();
            break;
        }
        STEP();
        FRAME_EXIT();

    case 816:
        switch (sequence_index_13e) {
        case 0:
            FOLLOW_RELATED();
            break;
        case 1:
        case 4:
            SCALE(scale_x_11c * D(0.85f));
            FADE_OUT(15);
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 5:
        case 6: {
            float pkt[3];
            if (owner->action_id_13c >= 525 && owner->action_id_13c <= 528) {
                if (owner->sequence_index_13e == 1) {
                    x_ec = owner->x_ec;
                    y_f0 = owner->y_f0;
                    if (time_counter_144 % 2 == 0) FROST_SPARK_INTO(816);
                } else {
                    SNOWBALL_BURST_INTO(816, 12, 8.0f, 8.0, 13.0, + 100.0);
                    RETIRE();
                }
            } else {
                SNOWBALL_BURST_INTO(816, 12, 8.0f, 8.0, 13.0, + 100.0);
                RETIRE();
            }
            break;
        }
        case 8:
        case 9:
            SHARD_FALL();
            break;
        }
        STEP();
        FRAME_EXIT();

    case 817:
        switch (sequence_index_13e) {
        case 0:
            FOLLOW_RELATED();
            break;
        case 1:
        case 4:
            SCALE(scale_x_11c * D(0.85f));
            FADE_OUT(15);
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 5:
        case 6: {
            float pkt[3];
            if (owner->action_id_13c >= 525 && owner->action_id_13c <= 528) {
                if (owner->sequence_index_13e == 1) {
                    x_ec = owner->x_ec;
                    y_f0 = owner->y_f0;
                    if (time_counter_144 % 2 == 0) FROST_SPARK_INTO(817);
                } else {
                    SNOWBALL_BURST_INTO(817, 12, 8.0f, 8.0, 13.0, + 100.0);
                    RETIRE();
                }
            } else {
                SNOWBALL_BURST_INTO(817, 12, 8.0f, 8.0, 13.0, + 100.0);
                RETIRE();
            }
            break;
        }
        case 8:
        case 9:
            SHARD_FALL();
            break;
        }
        STEP();
        FRAME_EXIT();

    case 820: {
        float pkt[3];
        switch (sequence_index_13e) {
        case 0:
            FOLLOW_RELATED();
            break;
        case 1:
        case 4:
            SCALE(scale_x_11c * D(0.85f));
            FADE_OUT(15);
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 5:
            if (word_36c == 0) {
                scale_x_11c = static_cast<float>(scale_x_11c + D(0.08f));
                if (scale_x_11c > 1.0f) scale_x_11c = 1.0f;
                scale_y_120 = scale_x_11c;
                if (owner_398->action_id_13c >= 540 && owner_398->action_id_13c <= 544) {
                    x_ec = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec;
                    y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c;
                    if (owner_398->sequence_index_13e == 2 && owner_398->frame_index_140 == 1) {
                        word_36c = 1;
                        velocity_x_f4 = owner_398->frame_158->field_a2;
                        velocity_y_f8 = owner_398->frame_158->field_a4;
                        byte_194 = 1;
                        return;
                    }
                } else {
                    SNOWBALL_BURST_INTO(820, 12, 8.0f, 8.0, 13.0, + 100.0);
                    RETIRE();
                }
            } else {
                if (field_190 == 5) RETIRE();
                if (emit_repeated(0, 4, 3)) RETIRE();
                advance_six(0);
                advance_phase(2);
                velocity_y_f8 -= 0.5;
                if (y_f0 <= stage_surface_height() || field_190 != 0) {
                                        owner_398->publish_layout_scalar(5.0f);
                    owner_398->dispatch_character_wave_handle(10);
                    if (y_f0 <= stage_surface_height()) {
                        pkt[0] = 0;
                        pkt[1] = 0.35f;
                        pkt[2] = 10.0f;
                        spawn_unparented(820, x_ec, stage_surface_height(), facing_104, -1, pkt, 3);
                    }
                    SNOWBALL_BURST_INTO(820, 8, 6.0f, 8.0, 13.0, + 100.0);
                    RETIRE();
                }
            }
            if (time_counter_144 % 2 == 0) FROST_SPARK_INTO(820);
            STEP();
            break;
        case 6:
            velocity_y_f8 -= D(0.35f);
            if (field_190 != 0 || (y_f0 <= stage_surface_height() && velocity_y_f8 < 0.0f)) {
                owner_398->dispatch_character_wave_handle(4);
                SNOWBALL_BURST_INTO(820, 3, 2.0f, 3.0, 3.0, );
                RETIRE();
            }
            STEP();
            break;
        case 8:
        case 9:
            SHARD_FALL();
            break;
        case 10:
            if (time_counter_144 % 5 == 0) {
                int flurries = -1;
                if (owner_398->skill_level_6a6 >= 1) flurries = 1;
                if (owner_398->skill_level_6a6 >= 3) flurries = 2;
                if (owner_398->skill_level_6a6 >= 4) flurries = 3;
                if (word_36c <= flurries) {
                    ++word_36c;
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 25.0f;
                    pkt[2] = 11.0f;
                    spawn_unparented(820,
                                     static_cast<float>((RND(10) + 25.0 + word_36c * 70.0) * facing_104 + x_ec),
                                     static_cast<float>(y_f0 - 150.0), facing_104, 1, pkt, 3);
                    spawn_unparented(820,
                                     static_cast<float>(x_ec - (RND(10) + 25.0 + word_36c * 70.0) * facing_104),
                                     static_cast<float>(y_f0 - 150.0), facing_104, 1, pkt, 3);
                }
            }
            scale_x_11c += params_35c[1];
            params_35c[1] *= D(0.9f);
            scale_y_120 = scale_x_11c;
            if (time_counter_144 >= 20) FADE(15);
            break;
        case 11:
            y_f0 += params_35c[1];
            params_35c[1] *= D(0.9f);
            if (y_f0 >= stage_surface_height()) y_f0 = stage_surface_height();
            if (time_counter_144 >= 15 || field_190 == 8 || field_190 == 4 || field_190 == 6) {
                byte_194 = 0;
                scale_x_11c -= D(0.001f);
                scale_y_120 -= D(0.005f);
                FADE(10);
            }
            break;
        }
        STEP();
        FRAME_EXIT();
    }
    case 821:
        switch (sequence_index_13e) {
        case 0: {
            float pkt[3];
            rotation_12c = RND(360);
            if (emit_repeated(0, 3, 2)) RETIRE();
            if (time_counter_144 % 10 == 0) {
                pkt[0] = -RND(360);
                pkt[1] = 0;
                pkt[2] = 6;
                spawn_unparented(821,
                                 static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) * 50.0 *
                                                        facing_104 + x_ec),
                                 static_cast<float>(lookup_orientation_sine_quantized_abs(-pkt[0]) * 50.0 + y_f0),
                                 facing_104, 1, pkt, 3);
            }
            if (time_counter_144 % 2 == 0) {
                pkt[0] = RND(360);
                pkt[1] = RND(50) * D(0.01f) + 0.75;
                pkt[2] = 2;
                spawn_parented(821, x_ec, y_f0, facing_104, 1, pkt, 3);
            }
            if (time_counter_144 % 15 == 0) {
                pkt[0] = RND(360);
                pkt[1] = 0;
                pkt[2] = 1;
                spawn_parented(821, x_ec, y_f0, facing_104, 1, pkt, 3);
            }
            if ((x_ec - target_170->x_ec) * (x_ec - target_170->x_ec) +
                        (y_f0 - target_170->y_f0 - 100.0) * (y_f0 - target_170->y_f0 - 100.0) < 32400.0 &&
                time_counter_144 >= 20) {
                owner_398->dispatch_character_wave_handle(15);
                int shards = 12;
                if (owner_398->skill_level_6aa >= 2) shards = 14;
                if (owner_398->skill_level_6aa >= 3) shards = 15;
                if (owner_398->skill_level_6aa >= 4) shards = 16;
                float n = 0;
                if (n < shards) do {
                    pkt[0] = n * (360 / shards) + (180 / shards);
                    pkt[1] = 25.0f;
                    pkt[2] = 3;
                    SPAWN(821, 1, pkt, 3);
                    n += 1.0;
                } while (n < shards);
                RETIRE();
            }
            if (time_counter_144 >= (owner_398->skill_level_6aa + 7) * 15) RETIRE();
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.98f));
            if (params_35c[1] <= 1.0f) params_35c[1] = 1.0f;
            MOVE();
            break;
        }
        case 1:
            if (related_39c != 0) {
                x_ec = related_39c->velocity_x_f4 * facing_104 + related_39c->x_ec;
                y_f0 = related_39c->velocity_y_f8 + related_39c->y_f0;
            }
            SCALE(scale_x_11c + D(0.15f));
            FADE(13);
            break;
        case 2:
            if (related_39c == 0) RETIRE();
            x_ec = related_39c->velocity_x_f4 * facing_104 + related_39c->x_ec;
            y_f0 = related_39c->velocity_y_f8 + related_39c->y_f0;
            if (word_36c == 0) {
                scale_x_11c = static_cast<float>(scale_x_11c + D(0.1f));
                if (scale_x_11c > params_35c[1]) {
                    scale_x_11c = params_35c[1];
                    word_36c = 1;
                }
                scale_y_120 = scale_x_11c;
            } else {
                scale_x_11c += D(0.005f);
                scale_y_120 = static_cast<float>(scale_y_120 * D(0.99f));
                FADE(13);
            }
            break;
        case 3:
            if (field_190 == 5) RETIRE();
            if (emit_repeated(0, 0, 2)) RETIRE();
            if (field_190 != 0 || time_counter_144 >= owner_398->skill_level_6aa * 2 + 10) {
                for (int n = 0; n < 4; ++n) {
                    float pkt[3];
                    pkt[0] = -RND(180);
                    pkt[1] = RND(5) + 5.0;
                    pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(10)) > 5) + 4.0);
                    SPAWN(821, 1, pkt, 3);
                }
                RETIRE();
            }
            break;
        case 4:
        case 5:
            velocity_y_f8 -= 0.5;
            rotation_12c += field_378;
            FADE_OUT(10);
            if (velocity_y_f8 < 0.0f && y_f0 <= stage_surface_height()) {
                velocity_y_f8 *= -0.75;
                velocity_x_f4 *= 0.5;
            }
            break;
        case 6:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        }
        STEP();
        FRAME_EXIT();

    case 822:
        switch (sequence_index_13e) {
        case 0: {
            if (owner_398->action_id_13c != 550 && owner_398->action_id_13c != 551) RETIRE();
            advance_six(0);
            if (field_190 == 1 && owner_398->sequence_index_13e == 0) owner_398->field_7d0 = 1;
            BLOCK_PUFFS();
            int duration = 10;
            if (owner_398->skill_level_6ae >= 2) duration = 11;
            if (owner_398->skill_level_6ae >= 3) duration = 13;
            if (time_counter_144 >= duration) RETIRE();
            break;
        }
        case 1:
            SCALE(scale_x_11c * D(0.85f));
            FADE_OUT(15);
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 5:
            scale_x_11c = static_cast<float>(scale_x_11c + D(0.1f));
            if (scale_x_11c > 1.5f) scale_x_11c = 1.5f;
            scale_y_120 = scale_x_11c;
            if (word_36c == 0) {
                CARRY_TARGET();
                FALL_TO_FLOOR();
                if (owner_398->sequence_index_13e == 2 && owner_398->frame_index_140 == 6) {
                    owner_398->emit_fighter_effect(
                        4,
                        static_cast<float>(owner_398->facing_104 * owner_398->frame_158->offset_x_98 +
                                           owner_398->x_ec),
                        static_cast<float>(owner_398->y_f0 - owner_398->frame_158->offset_y_9c), facing_104, 1);
                    owner_398->dispatch_indexed_event_member(3);
                    word_36c = 2;
                }
                if (owner_398->action_id_13c != 550 && owner_398->action_id_13c != 551) {
                    BLOCK_CHIPS();
                    target_170->field_1a4 = 5.0f;
                    target_170->field_1a8 = 12.5f;
                    owner_398->dispatch_character_wave_handle(10);
                    target_170->slot_08(71);
                    target_170->field_4ba = 6000;
                    RETIRE();
                }
            } else {
                if (time_counter_144 % 2 == 0) BLOCK_PUFFS();
                CARRY_TARGET();
                velocity_x_f4 = -25.0f;
                FALL_TO_FLOOR();
                if (classify_fighter_x_boundary() || y_f0 < stage_surface_height()) {
                    BLOCK_CHIPS();
                    target_170->field_1a4 = -3.0f;
                    target_170->field_1a8 = 17.5f;
                    target_170->field_4be = 100;
                    target_170->slot_08(77);
                    owner_398->publish_layout_scalar(8.0f);
                    owner_398->dispatch_character_wave_handle(10);
                    owner_398->emit_fighter_effect(4, x_ec, static_cast<float>(y_f0 + 125.0), facing_104, 1);
                    float damage = 1000.0f;
                    if (owner->field_52c == 4) damage = 1250.0f;
                    forward_hit_quantity(static_cast<int>(static_cast<float>((owner_398->skill_level_6ae * D(0.1f) + 1.0) * damage)),
                                         750, 1, 1);
                    RETIRE();
                }
            }
            break;
        case 6:
            velocity_y_f8 -= D(0.35f);
            if (field_190 != 0 || (y_f0 <= stage_surface_height() && velocity_y_f8 < 0.0f)) {
                SNOWBALL_BURST(820, 3, 2.0f, 3.0, 3.0, );
                RETIRE();
            }
            STEP();
            break;
        case 8:
        case 9:
            SHARD_FALL();
            break;
        }
        STEP();
        FRAME_EXIT();

    case 825:
        switch (sequence_index_13e) {
        case 0:
            if (field_190 == 5) RETIRE();
            if (emit_repeated(0, 0, 5)) RETIRE();
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.9f));
            if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
            MOVE();
            if (time_counter_144 % 3 == 0) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 1;
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50) pkt[1] = 2.0f;
                spawn_unparented(825, static_cast<float>(RND(100) + x_ec - 50.0),
                                 static_cast<float>(RND(100) + y_f0 - 50.0), facing_104, 1, pkt, 3);
            }
            if (time_counter_144 % 2 == 0) {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = RND(50) * D(0.1f) + 5.0;
                pkt[2] = 4;
                SPAWN(825, 1, pkt, 3);
            }
            advance_six(0);
            if (is_out_of_arena()) RETIRE();
            if (time_counter_144 > 13) RETIRE();
            STEP();
            break;
        case 1:
        case 2:
            if (time_counter_144 >= 40) {
                velocity_y_f8 -= D(0.3f);
                rotation_12c += field_378;
                FADE(16);
            } else {
                scale_x_11c = static_cast<float>(scale_x_11c + D(0.2f));
                if (scale_x_11c >= field_37c) scale_x_11c = field_37c;
                scale_y_120 = scale_x_11c;
            }
            STEP();
            break;
        case 3:
            SCALE(scale_x_11c * D(0.85f));
            FADE(40);
            break;
        case 4:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            STEP();
            break;
        }
        FRAME_EXIT();

    case 826:
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 3, 5)) RETIRE();
            if (word_36c == 0) {
                if (owner_398->action_id_13c < 505 || owner_398->action_id_13c > 508) RETIRE();
                CHARGE_BALL(300.0);
                if (owner_398->sequence_index_13e == 2) word_36c = 1;
            } else {
                MOVE();
                if (y_f0 < stage_surface_height()) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 10.0f;
                    spawn_unparented(811, x_ec, stage_surface_height(), facing_104, 1, pkt, 3);
                    pkt[2] = 4;
                    spawn_unparented(811, x_ec, stage_surface_height(), facing_104, 1, pkt, 3);
                    for (float n = 0; n < 8.0f; n += 1.0) {
                        pkt[0] = RND(30) + n * 45.0;
                        pkt[1] = 15.0f;
                        pkt[2] = 2.0f;
                        spawn_unparented(811, x_ec, stage_surface_height(), facing_104, 1, pkt, 3);
                    }
                    for (int n = 0; n < 15; ++n) {
                        pkt[0] = RND(180);
                        pkt[1] = RND(15) + 5.0;
                        pkt[2] = 3;
                        spawn_unparented(811, x_ec, stage_surface_height(), facing_104, 1, pkt, 3);
                    }
                    RETIRE();
                }
            }
            break;
        case 1:
            SCALE(scale_x_11c * D(0.85f));
            FADE_OUT(15);
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 4:
            SCALE(scale_x_11c + D(0.2f));
            FADE_OUT(20);
            break;
        case 5:
            if (field_190 == 5) RETIRE();
            if (field_378 <= scale_x_11c * 100.0) {
                field_378 += 20.0;
                x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 20.0 * facing_104 + x_ec;
                y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * 20.0 + y_f0;
            } else {
                byte_194 = 0;
            }
            if (time_counter_144 >= params_35c[1]) {
                SCALE(scale_x_11c * D(0.99f));
                FADE(7);
            }
            break;
        case 6:
            if (field_190 == 5) RETIRE();
            if (word_36c == 0) {
                if (field_378 <= scale_x_11c * 115.0) {
                    field_378 += 25.0;
                    x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 25.0 * facing_104 + x_ec;
                    y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * 25.0 + y_f0;
                } else if (word_370 == 0) {
                    byte_194 = 1;
                    word_370 = 1;
                }
                if (emit_repeated(0, 1, 2)) RETIRE();
                if (owner_398->action_id_13c >= 565 && owner_398->action_id_13c <= 569) {
                    if (owner_398->sequence_index_13e == 2 && owner_398->frame_index_140 == 4) {
                        word_36c = 1;
                        byte_194 = 1;
                        field_190 = 0;
                        params_35c[1] = RND(25) + 35.0;
                        return;
                    }
                } else {
                    for (float n = 0; n < 8.0f; n += 1.0) {
                        float pkt[3];
                        pkt[0] = RND(360);
                        pkt[1] = RND(5) + 5.0;
                        pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(100)) > 50) + 8.0);
                        spawn_unparented(
                            826,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * (n * 20.0) *
                                                   facing_104 + x_ec),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * (n * 20.0) + y_f0),
                            facing_104, 1, pkt, 3);
                    }
                    RETIRE();
                }
            }
            if (word_36c == 1) {
                MOVE();
                advance_six(0);
                if (time_counter_144 % 5 == 0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(5) + 5.0;
                    pkt[2] = 3;
                    SPAWN(826, 1, pkt, 3);
                }
                if (field_190 != 0 && field_190 != 1) {
                for (float n = 0; n < 8.0f; n += 1.0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(5) + 5.0;
                    pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(100)) > 50) + 8.0);
                    spawn_unparented(
                        826,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * (n * 20.0) *
                                               facing_104 + x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * (n * 20.0) + y_f0),
                        facing_104, 1, pkt, 3);
                }
                    RETIRE();
                }
                if (y_f0 >= 1480.0f) RETIRE();
            }
            break;
        case 7:
            break;
        case 8:
        case 9:
            SHARD_FALL();
            break;
        case 10:
            if (emit_repeated(0, 0, 0)) RETIRE();
            if (target_170->health_184 <= 0) RETIRE();
            if (time_counter_144 >= 300) RETIRE();
            if ((owner_398->action_id_13c == 505 || owner_398->action_id_13c == 506) &&
                owner_398->sequence_index_13e == 0)
                RETIRE();
            if (time_counter_144 % 6 == 0) {
                float pkt[3];
                pkt[0] = static_cast<float>(time_counter_144 * 4.0);
                pkt[1] = 3;
                pkt[2] = 2;
                if (lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 4.0)) > 0.0f) {
                    RING_FLAKE(-1);
                    pkt[0] = static_cast<float>(pkt[0] + 180.0);
                    RING_FLAKE(1);
                } else {
                    RING_FLAKE(1);
                    pkt[0] = static_cast<float>(pkt[0] + 180.0);
                    RING_FLAKE(-1);
                }
            }
            {
                ChirnoUpdateOwnerView *foe = target_170;
                if (absolute_scalar_float(foe->x_ec - x_ec) < 150.0f &&
                    absolute_scalar_float(foe->y_f0 - y_f0) < 100.0) {
                    float pkt[3];
                    pkt[1] = 30.0f;
                    pkt[2] = 5.0f;
                    for (float n = 0; n < 6.0f; n += 1.0) {
                        pkt[0] = static_cast<float>(-85.0 - RND(10));
                        float dy = static_cast<float>(RND(40) - 20.0);
                        spawn_unparented(811, static_cast<float>(RND(100) + x_ec - 175.0 + n * 50.0),
                                         static_cast<float>(dy + y_f0 - 120.0), facing_104,
                                         static_cast<signed char>(1 - (dy > 0.0f) * 2), pkt, 3);
                    }
                    pkt[2] = 6.0f;
                    for (float n = 0; n < 3.0f; n += 1.0) {
                        pkt[0] = static_cast<float>(-85.0 - RND(10));
                        float dy = static_cast<float>(RND(20) - 10.0);
                        spawn_unparented(811, static_cast<float>(RND(60) + x_ec - 130.0 + n * 100.0),
                                         static_cast<float>(dy + y_f0 - 240.0), facing_104,
                                         static_cast<signed char>(1 - (dy > 0.0f) * 2), pkt, 3);
                    }
                    pkt[2] = 11.0f;
                    SPAWN(811, 1, pkt, 3);
                    RETIRE();
                }
            }
            break;
        case 11:
            if (time_counter_144 >= 10) RETIRE();
            break;
        }
        STEP();
        FRAME_EXIT();

    case 827:
        switch (sequence_index_13e) {
        case 1:
        case 2:
            SCALE(scale_x_11c - D(0.001f));
            rotation_12c += field_378;
            velocity_y_f8 -= 0.5;
            FADE(4);
            if (x_ec > 1380.0f || x_ec < -100.0) RETIRE();
            STEP();
            break;
        case 3:
            SCALE(scale_x_11c * D(0.995f));
            rotation_12c += field_378;
            field_378 *= D(0.99f);
            field_37c -= D(0.1f);
            MOVE();
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.95f));
            if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
            if (params_35c[1] == 1.0f) FADE(10);
            velocity_y_f8 += field_37c;
            STEP();
            break;
        case 4:
            SCALE(scale_x_11c + D(0.001f));
            rotation_12c += field_378;
            field_378 *= D(0.95f);
            MOVE();
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.95f));
            if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
            if (params_35c[1] == 1.0f) FADE(10);
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8 * D(0.15f);
            break;
        case 5:
            SCALE(scale_x_11c + D(0.3f));
            FADE(20);
            break;
        case 6:
            SCALE(scale_x_11c * D(0.9f));
            FADE(30);
            break;
        case 7:
        case 8:
        case 10:
        case 11:
            if (owner_398->action_id_13c < 570 || owner_398->action_id_13c > 574) RETIRE();
            if (owner_398->sequence_index_13e > 1 && owner_398->sequence_index_13e != 3) RETIRE();
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0;
            break;
        case 9:
        case 12:
            if (owner_398->action_id_13c < 570 || owner_398->action_id_13c > 574) RETIRE();
            if (owner_398->sequence_index_13e != 2) RETIRE();
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0;
            if (owner_398->frame_index_140 >= 5) RETIRE();
            break;
        }
        if (owner_398->action_id_13c >= 570 && owner_398->action_id_13c <= 574 &&
            owner_398->sequence_index_13e == 2 && owner_398->hit_stop_196 > 0)
            return;
        if (advance_frame()) --lifetime_34c;
        FROST_NOVA();
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 13)
            --lifetime_34c;
        return;

    case 848:
        switch (sequence_index_13e) {
        case 0:
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0;
            if (owner_398->action_id_13c != 322 && owner_398->action_id_13c != 418 && owner_398->action_id_13c != 696)
                RETIRE();
            break;
        case 1:
            if (owner_398->action_id_13c != 408) RETIRE();
            x_ec = (lookup_orientation_cosine_quantized_abs(-params_35c[0]) * field_378 + 58.0) * facing_104 +
                   owner_398->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * field_378 + (owner_398->y_f0 + 107.0);
            if (owner_398->hit_stop_196 == 0) {
                ++word_36c;
                field_378 += params_35c[1];
                params_35c[1] *= D(0.9f);
                scale_y_120 *= D(0.9f);
                if (time_counter_144 % 6 == 0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(6);
                    pkt[2] = 3;
                    spawn_unparented(848, static_cast<float>(RND(40) + x_ec - 20.0),
                                     static_cast<float>(RND(40) + y_f0 - 20.0), facing_104, 1, pkt, 3);
                }
                if (word_36c >= 10) RETIRE();
            }
            break;
        case 2:
            SCALE(scale_x_11c * D(0.8f));
            if (scale_x_11c <= 0.5f) FADE(40);
            break;
        case 3:
            rotation_12c += field_378;
            MOVE();
            params_35c[1] *= D(0.9f);
            field_37c = static_cast<float>(field_37c - D(0.1f));
            velocity_y_f8 += field_37c;
            SCALE(scale_x_11c * D(0.97f));
            FADE(10);
            STEP();
            break;
        case 4:
            if (owner_398->action_id_13c != 301 && owner_398->action_id_13c != 321) RETIRE();
            if (owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0) RETIRE();
            if (owner_398->frame_index_140 <= 9) {
                FOLLOW_CASTER_HAND();
                if (time_counter_144 % 2 == 0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(8) + 8.0;
                    pkt[2] = 3;
                    SPAWN(848, 1, pkt, 3);
                }
                if (time_counter_144 % 2 == 0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(4) + 4.0;
                    pkt[2] = 5.0f;
                    SPAWN(848, 1, pkt, 3);
                }
            } else {
                SCALE(scale_x_11c * D(0.98f));
            }
            break;
        case 5:
            rotation_12c += field_378;
            MOVE();
            params_35c[1] *= D(0.9f);
            field_37c = static_cast<float>(field_37c - D(0.1f));
            velocity_y_f8 += field_37c;
            SCALE(scale_x_11c * D(0.97f));
            FADE(5);
            STEP();
            break;
        case 6:
            SCALE(scale_x_11c * D(0.9f));
            if (time_counter_144 >= 4) RETIRE();
            break;
        case 7:
            if (owner_398->action_id_13c != 304 && owner_398->action_id_13c != 418) RETIRE();
            if (owner_398->frame_index_140 == 0 && owner_398->sequence_index_13e == 0) RETIRE();
            if (owner_398->action_id_13c == 304) {
                if (owner_398->frame_index_140 <= 11) {
                    FOLLOW_CASTER_HAND();
                    if (time_counter_144 % 2 == 0) HAND_MIST();
                }
                if (owner_398->frame_index_140 >= 9) {
                    SCALE(scale_x_11c * D(0.98f));
                    FADE(10);
                } else {
                    HAND_SWELL(0.2f);
                }
            }
            if (owner_398->action_id_13c == 418) {
                if (owner_398->frame_index_140 <= 7) {
                    FOLLOW_CASTER_HAND();
                    if (time_counter_144 % 2 == 0) HAND_MIST();
                }
                if (owner_398->frame_index_140 >= 5) {
                    SCALE(scale_x_11c * D(0.98f));
                    FADE(10);
                } else {
                    HAND_SWELL(0.2f);
                }
            }
            break;
        }
        if (sequence_index_13e == 4 || sequence_index_13e == 6) FRAME_EXIT();
        if (owner_398->hit_stop_196 != 0) return;
        if (advance_frame()) --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1)
            --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2)
            --lifetime_34c;
        return;

    case 849:
        if (sequence_index_13e == 0) {
            x_ec = facing_104 * 109 + owner_398->x_ec;
            y_f0 = static_cast<float>(owner_398->y_f0 + 84.0);
            if (owner_398->action_id_13c != 500 || owner_398->sequence_index_13e != 1) RETIRE();
        }
        if (sequence_index_13e == 1) {
            x_ec = facing_104 * 61 + owner_398->x_ec;
            y_f0 = static_cast<float>(owner_398->y_f0 + 232.0);
            if ((owner_398->action_id_13c != 520 && owner_398->action_id_13c != 521) ||
                owner_398->sequence_index_13e != 1)
                RETIRE();
        }
        if (sequence_index_13e == 2) {
            x_ec = facing_104 * 61 + owner_398->x_ec;
            y_f0 = static_cast<float>(owner_398->y_f0 + 232.0);
            if (owner_398->action_id_13c != 606 || owner_398->sequence_index_13e != 1) RETIRE();
        }
        if (sequence_index_13e == 3 || sequence_index_13e == 4 || sequence_index_13e == 5) {
            skill_index_18c = 5;
            if (field_190 == 6) {
                byte_194 += 1;
                field_190 = 0;
            }
            if (field_190 != 0 && ++word_36c > 5) {
                field_190 = 0;
                word_36c = 0;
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
        case 0:
            if (word_36c == 0) {
                if ((owner_398->action_id_13c == 600 || owner_398->action_id_13c == 650) &&
                    owner_398->sequence_index_13e <= 1) {
                    x_ec = owner_398->facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec;
                    y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c;
                    SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 2.0)) * 0.25 +
                          field_378);
                    field_378 += D(0.01f);
                    if (time_counter_144 % 10 == 0) {
                        float pkt[3];
                        pkt[0] = 0;
                        pkt[1] = 0;
                        pkt[2] = 1;
                        spawn_unparented(850, static_cast<float>(x_ec + 50.0 - RND(100)),
                                         static_cast<float>(y_f0 + 50.0 - RND(100)), facing_104, 1, pkt, 3);
                    }
                } else {
                    word_36c = 1;
                }
            } else {
                SCALE(scale_x_11c * D(0.9f));
                FADE_OUT(10);
            }
            break;
        case 1:
        case 4:
            SCALE(scale_x_11c * D(0.85f));
            FADE_OUT(15);
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 5:
            if (field_190 == 5) RETIRE();
            if (emit_repeated(0, 0, 4)) RETIRE();
            if (field_190 != 0) {
                owner_398->dispatch_character_wave_handle(1);
                for (int n = 0; n < 4; ++n) {
                    float pkt[3];
                    pkt[0] = -RND(180);
                    pkt[1] = RND(5) + 5.0;
                    pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(10)) > 5) + 8.0);
                    SPAWN(850, 1, pkt, 3);
                }
                RETIRE();
            }
            break;
        case 8:
        case 9:
            SHARD_FALL();
            break;
        }
        if (is_out_of_arena()) RETIRE();
        STEP();
        FRAME_EXIT();

    case 851:
        switch (sequence_index_13e) {
        case 0:
            if (word_36c == 0) {
                if (owner_398->action_id_13c < 505 || owner_398->action_id_13c > 508) RETIRE();
                CHARGE_BALL(300.0);
                if (owner_398->sequence_index_13e == 2) word_36c = 1;
            } else {
                MOVE();
                if (y_f0 < stage_surface_height()) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 10.0f;
                    spawn_unparented(811, x_ec, stage_surface_height(), facing_104, 1, pkt, 3);
                    pkt[2] = 4;
                    spawn_unparented(811, x_ec, stage_surface_height(), facing_104, 1, pkt, 3);
                    for (float n = 0; n < 8.0f; n += 1.0) {
                        pkt[0] = RND(30) + n * 45.0;
                        pkt[1] = 15.0f;
                        pkt[2] = 2.0f;
                        spawn_unparented(811, x_ec, stage_surface_height(), facing_104, 1, pkt, 3);
                    }
                    for (int n = 0; n < 15; ++n) {
                        pkt[0] = RND(180);
                        pkt[1] = RND(15) + 5.0;
                        pkt[2] = 3;
                        spawn_unparented(811, x_ec, stage_surface_height(), facing_104, 1, pkt, 3);
                    }
                    RETIRE();
                }
            }
            break;
        case 1:
            SCALE(scale_x_11c * D(0.85f));
            FADE_OUT(15);
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 4:
            SCALE(scale_x_11c + D(0.2f));
            FADE_OUT(20);
            break;
        case 5:
            if (field_190 == 5) RETIRE();
            if (field_378 <= scale_x_11c * 100.0) {
                field_378 += 20.0;
                x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 20.0 * facing_104 + x_ec;
                y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * 20.0 + y_f0;
            } else {
                byte_194 = 0;
            }
            if (time_counter_144 >= params_35c[1]) {
                for (int n = 0; n < 3; ++n) {
                    float pkt[3];
                    pkt[0] = -RND(180);
                    pkt[1] = RND(10) + 10.0;
                    pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(100)) < 50) + 8.0);
                    spawn_unparented(851, static_cast<float>(x_ec + 20.0 - RND(40)),
                                     static_cast<float>(RND(100) + y_f0), facing_104, 1, pkt, 3);
                }
                RETIRE();
            }
            break;
        case 6:
            if (field_190 == 5) RETIRE();
            if (field_378 <= scale_x_11c * 230.0) {
                field_378 += 50.0;
                x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 50.0 * facing_104 + x_ec;
                y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * 50.0 + y_f0;
            } else {
                byte_194 = 0;
            }
            if (time_counter_144 >= params_35c[1]) {
                for (int n = 0; n < 4; ++n) {
                    float pkt[3];
                    pkt[0] = -RND(180);
                    pkt[1] = RND(10) + 10.0;
                    pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(100)) < 50) + 8.0);
                    spawn_unparented(851, static_cast<float>(x_ec + 20.0 - RND(40)),
                                     static_cast<float>(RND(150) + y_f0), facing_104, 1, pkt, 3);
                }
                RETIRE();
            }
            break;
        case 8:
        case 9:
            velocity_y_f8 -= 0.5;
            rotation_12c += field_378;
            FADE_OUT(10);
            if (velocity_y_f8 < 0.0f && y_f0 <= stage_surface_height()) {
                velocity_y_f8 *= -0.75;
                velocity_x_f4 *= 0.5;
            }
            break;
        case 10:
            x_ec = facing_104 * 30 + x_ec;
            y_f0 = stage_surface_height();
            if (x_ec >= 1380.0f || x_ec < -100.0) RETIRE();
            if (time_counter_144 % 4 == 0) {
                float pkt[3];
                pkt[0] = static_cast<float>(time_counter_144 * 4.0);
                pkt[1] = 3;
                pkt[2] = 2;
                if (lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 4.0)) > 0.0f) {
                    PILLAR_FLAKE(-1);
                    pkt[0] = static_cast<float>(pkt[0] + 180.0);
                    PILLAR_FLAKE(1);
                } else {
                    PILLAR_FLAKE(1);
                    pkt[0] = static_cast<float>(pkt[0] + 180.0);
                    PILLAR_FLAKE(-1);
                }
            }
            if (time_counter_144 % 3 == 0) {
                float pkt[3];
                pkt[1] = 30.0f;
                pkt[2] = 5.0f;
                {
                    pkt[0] = static_cast<float>(-85.0 - RND(10));
                    float dy = static_cast<float>(RND(40) - 20.0);
                    spawn_unparented(851, static_cast<float>(RND(150) + x_ec - 75.0),
                                     static_cast<float>(dy + y_f0 - 120.0), facing_104,
                                     static_cast<signed char>(1 - (dy > 0.0f) * 2), pkt, 3);
                }
                {
                    pkt[2] = 6.0f;
                    pkt[0] = static_cast<float>(-85.0 - RND(10));
                    float dy = static_cast<float>(RND(20) - 10.0);
                    spawn_unparented(851, static_cast<float>(RND(100) + x_ec - 50.0),
                                     static_cast<float>(dy + y_f0 - 240.0), facing_104,
                                     static_cast<signed char>(1 - (dy > 0.0f) * 2), pkt, 3);
                }
                {
                    pkt[1] = RND(5) * D(0.1f) + 1.0;
                    pkt[2] = RND(4) + 11.0;
                    float dy = static_cast<float>(RND(10) - 5.0);
                    float y = dy + y_f0;
                    spawn_unparented(851, static_cast<float>(RND(100) + x_ec - 50.0), y, facing_104, 1, pkt, 3);
                }
            }
            break;
        case 11:
        case 12:
        case 13:
        case 14:
            if (time_counter_144 >= 60) {
                SCALE(scale_x_11c - D(0.005f));
                FADE_OUT(6);
            } else {
                scale_x_11c = static_cast<float>(scale_x_11c + D(0.1f));
                if (scale_x_11c > params_35c[1]) scale_x_11c = params_35c[1];
                scale_y_120 = scale_x_11c;
            }
            break;
        case 7:
            break;
        }
        STEP();
        FRAME_EXIT();

    case 852:
        switch (sequence_index_13e) {
        case 0:
            if (word_36c == 0) {
                if (related_39c != 0) {
                    x_ec = related_39c->x_ec;
                    y_f0 = related_39c->y_f0;
                    SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144)) * D(0.3f) + 1.0);
                } else {
                    word_36c = 1;
                }
            } else {
                SCALE(scale_x_11c * D(0.9f));
                FADE_OUT(10);
            }
            break;
        case 1: {
            float pkt[3];
            MOVE();
            if (time_counter_144 % 6 == 0) {
                pkt[0] = RND(360);
                pkt[1] = RND(3) + 1.0;
                pkt[2] = 2;
                SPAWN(852, 1, pkt, 3);
            }
            if (time_counter_144 % 12 == 0) {
                pkt[0] = RND(360);
                pkt[1] = RND(10) + 8.0;
                pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(10)) > 4) + 10.0);
                SPAWN(852, 1, pkt, 3);
            }
            if (time_counter_144 % 15 == 0) {
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 7.0f;
                spawn_parented(852, x_ec, y_f0, facing_104, 1, pkt, 3);
            }
            if (time_counter_144 % 3 == 0 && field_378 <= 56.0 && time_counter_144 >= 15) {
                pkt[0] = static_cast<float>(field_378 * 20.0);
                pkt[1] = 10.0f;
                pkt[2] = 5.0f;
                BURST_SPIKE();
                pkt[2] = 4;
                BURST_SPIKE();
                field_378 += D(1.0f);
            }
            if (time_counter_144 == 180) {
                owner_398->dispatch_character_wave_handle(15);
                for (float n = 0; n < 18.0f; n += 1.0) {
                    pkt[0] = static_cast<float>(n * 20.0);
                    pkt[1] = 10.0f;
                    pkt[2] = 5.0f;
                    BURST_SPIKE();
                    pkt[2] = 4;
                    BURST_SPIKE();
                }
                RETIRE();
            }
            break;
        }
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 4:
        case 6:
            SCALE(scale_x_11c * D(0.85f));
            FADE_OUT(15);
            break;
        case 5:
            if (field_190 == 5) RETIRE();
            if (field_190 != 0) {
                owner_398->dispatch_character_wave_handle(1);
                for (int n = 0; n < 3; ++n) {
                    float pkt[3];
                    pkt[0] = -RND(180);
                    pkt[1] = RND(5) + 5.0;
                    pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(10)) > 5) + 8.0);
                    SPAWN(852, 1, pkt, 3);
                }
                RETIRE();
            }
            if (time_counter_144 >= 30) {
                byte_194 = 0;
                SCALE(scale_x_11c * D(0.98f));
                FADE_OUT(15);
            }
            break;
        case 7:
            SCALE(scale_x_11c + D(0.05f));
            FADE_OUT(10);
            if (related_39c != 0) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
            }
            break;
        case 8:
        case 9:
            SHARD_FALL();
            break;
        case 10:
        case 11:
            velocity_y_f8 -= D(0.2f);
            rotation_12c += field_378;
            field_378 *= D(0.98f);
            FADE_OUT(5);
            break;
        }
        if (x_ec > 1580.0f || x_ec < -300.0f || y_f0 > 1000.0 || y_f0 < -100.0) RETIRE();
        STEP();
        FRAME_EXIT();

    case 854:
        switch (sequence_index_13e) {
        case 0: {
            float pkt[3];
            if (word_36c == 0) {
                if (owner_398->action_id_13c != 604 && owner_398->action_id_13c != 654) {
                    word_36c = 1;
                } else {
                    if (owner_398->sequence_index_13e >= 1) {
                        word_360 = 0;
                        {
                            pkt[0] = RND(360);
                            pkt[1] = 25.0f;
                            pkt[2] = 4;
                            SPAWN(854, 1, pkt, 3);
                        }
                        if (time_counter_144 % 10 == 0) {
                            pkt[0] = 0;
                            pkt[1] = 0;
                            pkt[2] = 1;
                            spawn_parented(854, x_ec, y_f0, facing_104, 1, pkt, 3);
                        }
                        if (time_counter_144 % 6 == 0) {
                            owner_398->dispatch_character_wave_handle(102);
                            pkt[0] = RND(360);
                            pkt[1] = RND(4) + 4.0;
                            pkt[2] = 2;
                            SPAWN(854, 1, pkt, 3);
                        }
                        if (time_counter_144 % 12 == 0) {
                            pkt[0] = RND(360);
                            pkt[1] = RND(10) + 8.0;
                            pkt[2] = 3;
                            SPAWN(854, 1, pkt, 3);
                        }
                    }
                    if (owner_398->sequence_index_13e >= 2 && owner_398->frame_index_140 >= 9) {
                        word_36c = 1;
                        break;
                    }
                    x_ec = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec;
                    y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c;
                    HAND_SWELL(0.1f);
                }
            } else {
                SCALE(scale_x_11c * D(0.9f));
                FADE_OUT(10);
            }
            break;
        }
        case 1:
            SCALE(scale_x_11c + D(0.3f));
            FADE_OUT(10);
            if (related_39c != 0) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
            }
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 4:
            MOVE();
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.98f));
            if (params_35c[1] <= 3.0f) params_35c[1] = 3.0f;
            if (field_190 == 5) RETIRE();
            if (field_190 == 4 || field_190 == 6) {
                rotation_x_124 = RND(60) - 30.0;
                rotation_y_128 = RND(60) - 30.0;
                select_sequence(7);
                return;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 < -300.0f || y_f0 > 800.0) RETIRE();
            if (owner_398->action_id_13c != 604 && owner_398->action_id_13c != 654) {
                word_36c = 1;
                break;
            }
            if (word_36c == 0 && owner_398->sequence_index_13e == 2 && owner_398->field_7d0 == 1) {
                velocity_x_f4 = 0;
                velocity_y_f8 = 0;
                params_35c[1] = 0;
                select_sequence(5);
                return;
            }
            break;
        case 5:
            if (time_counter_144 >= 90) {
                select_sequence(6);
                params_35c[0] = RND(360);
                field_190 = 0;
                byte_194 = 1;
                return;
            }
            break;
        case 6:
            MOVE();
            params_35c[1] += D(0.1f);
            if (field_190 == 5) RETIRE();
            if (field_190 != 0) {
                rotation_x_124 = RND(60) - 30.0;
                rotation_y_128 = RND(60) - 30.0;
                select_sequence(7);
                return;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 < -300.0f || y_f0 > 800.0) RETIRE();
            break;
        case 7:
            SCALE(scale_x_11c + field_378);
            field_378 *= D(0.92f);
            velocity_x_f4 = 0;
            velocity_y_f8 = 0;
            if (time_counter_144 >= 15) FADE_OUT(10);
            break;
        case 8:
        case 9:
            SHARD_FALL();
            break;
        case 10:
        case 11:
            velocity_y_f8 -= D(0.2f);
            rotation_12c += field_378;
            field_378 *= D(0.98f);
            FADE_OUT(5);
            break;
        case 12:
            SCALE(scale_x_11c * D(0.99f));
            if (time_counter_144 >= 5) {
                byte_194 = 0;
                FADE_OUT(8);
            }
            break;
        case 13: {
            float pkt[3];
            SCALE(scale_x_11c + D(0.6f));
            {
                pkt[0] = RND(360);
                pkt[1] = 0;
                pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(10)) > 5) + 8.0);
                double reach = scale_x_11c * 60.0 - RND(50);
                float radius = static_cast<float>(reach);
                spawn_unparented(
                    854,
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) * radius * facing_104 +
                                       x_ec),
                    static_cast<float>(lookup_orientation_sine_quantized_abs(-pkt[0]) * radius + y_f0),
                    facing_104, 1, pkt, 3);
            }
            {
                pkt[0] = RND(360);
                pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(10)) > 5) + 8.0);
                double reach = scale_x_11c * 60.0 - RND(50);
                float radius = static_cast<float>(reach);
                spawn_unparented(
                    854,
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) * radius * facing_104 +
                                       x_ec),
                    static_cast<float>(lookup_orientation_sine_quantized_abs(-pkt[0]) * radius + y_f0),
                    facing_104, 1, pkt, 3);
            }
            {
                pkt[0] = RND(360);
                pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(10)) > 5) + 8.0);
                double reach = scale_x_11c * 60.0 - RND(50);
                float radius = static_cast<float>(reach);
                spawn_unparented(
                    854,
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) * radius * facing_104 +
                                       x_ec),
                    static_cast<float>(lookup_orientation_sine_quantized_abs(-pkt[0]) * radius + y_f0),
                    facing_104, 1, pkt, 3);
            }
            if (time_counter_144 >= 20) FADE_OUT(10);
            break;
        }
        case 14:
            SCALE(scale_x_11c + params_35c[1]);
            params_35c[1] *= D(0.92f);
            if (time_counter_144 >= 10) FADE_OUT(4);
            break;
        case 15:
            if (related_39c == 0) RETIRE();
            x_ec = related_39c->x_ec;
            y_f0 = related_39c->y_f0;
            if (related_39c->sequence_index_13e != 4) RETIRE();
            break;
        }
        if (x_ec > 1580.0f || x_ec < -300.0f || y_f0 > 1000.0 || y_f0 < -100.0) RETIRE();
        STEP();
        FRAME_EXIT();

    case 855:
        switch (sequence_index_13e) {
        case 0:
            if (word_36c == 0) {
                if (related_39c != 0) {
                    x_ec = related_39c->x_ec;
                    y_f0 = related_39c->y_f0;
                    SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144)) * D(0.3f) + 1.0);
                } else {
                    word_36c = 1;
                }
            } else {
                SCALE(scale_x_11c * D(0.9f));
                FADE_OUT(10);
            }
            break;
        case 1: {
            float pkt[3];
            MOVE();
            if (time_counter_144 % 6 == 0) {
                pkt[0] = RND(360);
                pkt[1] = RND(3) + 1.0;
                pkt[2] = 2;
                SPAWN(855, 1, pkt, 3);
            }
            if (time_counter_144 % 12 == 0) {
                pkt[0] = RND(360);
                pkt[1] = RND(10) + 8.0;
                pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(10)) > 4) + 10.0);
                SPAWN(855, 1, pkt, 3);
            }
            if (time_counter_144 % 15 == 0) {
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 7.0f;
                spawn_parented(852, x_ec, y_f0, facing_104, 1, pkt, 3);
            }
            if (time_counter_144 % 3 == 0 && field_378 <= 36.0f) {
                pkt[0] = static_cast<float>(field_378 * 20.0);
                pkt[1] = 10.0f;
                pkt[2] = 5.0f;
                SHORT_SPIKE();
                pkt[2] = 4;
                SHORT_SPIKE();
                field_378 += D(1.0f);
            }
            if (time_counter_144 == 120) {
                for (float n = 0; n < 18.0f; n += 1.0) {
                    pkt[0] = static_cast<float>(n * 20.0);
                    pkt[1] = 10.0f;
                    pkt[2] = 5.0f;
                    SHORT_SPIKE();
                    pkt[2] = 4;
                    SHORT_SPIKE();
                }
                RETIRE();
            }
            break;
        }
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 4:
        case 6:
            SCALE(scale_x_11c * D(0.85f));
            FADE_OUT(15);
            break;
        case 5:
            if (field_190 == 5) RETIRE();
            if (field_190 != 0) {
                for (int n = 0; n < 3; ++n) {
                    float pkt[3];
                    pkt[0] = -RND(180);
                    pkt[1] = RND(5) + 5.0;
                    pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(10)) > 5) + 8.0);
                    SPAWN(855, 1, pkt, 3);
                }
                RETIRE();
            }
            if (time_counter_144 >= 12) {
                byte_194 = 0;
                SCALE(scale_x_11c * D(0.98f));
                FADE_OUT(15);
            }
            break;
        case 7:
            SCALE(scale_x_11c + D(0.05f));
            FADE_OUT(10);
            if (related_39c != 0) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
            }
            break;
        case 8:
        case 9:
            SHARD_FALL();
            break;
        case 10:
        case 11:
            velocity_y_f8 -= D(0.2f);
            rotation_12c += field_378;
            field_378 *= D(0.98f);
            FADE_OUT(5);
            break;
        }
        if (x_ec > 1580.0f || x_ec < -300.0f || y_f0 > 1000.0 || y_f0 < -100.0) RETIRE();
        STEP();
        FRAME_EXIT();

    case 856:
        switch (sequence_index_13e) {
        case 0:
            if (word_36c == 0) {
                x_ec = owner->x_ec;
                y_f0 = static_cast<float>(owner->y_f0 + 115.0);
                if (owner->action_id_13c != 606) {
                    word_36c = 1;
                    break;
                }
                if (owner->sequence_index_13e == 0 ||
                    (owner->sequence_index_13e == 4 && owner->time_counter_144 >= 120)) {
                    word_36c = 1;
                    break;
                }
                scale_x_11c = static_cast<float>(scale_x_11c + D(0.1f));
                if (scale_x_11c >= 10.0f) scale_x_11c = 10.0f;
                scale_y_120 = static_cast<float>(scale_x_11c * D(0.3f));
                publish_bounds(static_cast<int>(scale_x_11c * -80.0), static_cast<int>(scale_y_120 * 80.0),
                               static_cast<int>(scale_x_11c * 80.0), static_cast<int>(scale_y_120 * -80.0), 0, 0, 0);
                advance_six(0);
                advance_phase(0);
                if (field_190 != 0 && ++word_36e >= 8) {
                    word_36e = 0;
                    field_190 = 0;
                    byte_194 = 1;
                }
                if (time_counter_144 % 2 == 0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(75) + 25.0;
                    pkt[2] = 1;
                    ORBIT_MOTE(pkt[0]);
                }
                if (time_counter_144 % 18 == 0) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 4;
                    spawn_parented(856,
                                   static_cast<float>((selector_random_roll(200) - 100u) * scale_x_11c + x_ec),
                                   static_cast<float>((selector_random_roll(200) - 100u) * scale_y_120 + y_f0),
                                   facing_104,
                                   static_cast<signed char>(
                                       1 - (lookup_orientation_sine_quantized_abs(pkt[0]) >= 0.0f) * 2),
                                   pkt, 3);
                }
                if (time_counter_144 % 12 == 0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(75) + 25.0;
                    pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(100)) >= 50) + 10.0);
                    ORBIT_MOTE(pkt[0]);
                }
                if (time_counter_144 % 8 == 0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(50) + 50.0;
                    pkt[2] = 7.0f;
                    spawn_parented(856, x_ec, y_f0,
                                   static_cast<unsigned char>(
                                       1 - (static_cast<unsigned>(selector_random_roll(100)) >= 50) * 2),
                                   1, pkt, 3);
                }
            } else {
                scale_x_11c = static_cast<float>(scale_x_11c * D(1.005f));
                scale_y_120 = static_cast<float>(scale_y_120 * D(1.005f));
                FADE_OUT(8);
            }
            break;
        case 1:
            if (related_39c == 0) RETIRE();
            {
            params_35c[0] = static_cast<float>(field_378 + params_35c[0]);
            {
                ChirnoObjectUpdateView *const core = related_39c;
                x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) *
                           (core->scale_x_11c * params_35c[1]) * facing_104 +
                       core->x_ec;
            }
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) *
                       (related_39c->scale_y_120 * params_35c[1]) +
                   related_39c->y_f0;
            byte_358 = static_cast<signed char>(
                1 - (lookup_orientation_sine_quantized_abs(params_35c[0]) >= 0.0f) * 2);
                double stretch = absolute_scalar_float(lookup_orientation_sine_quantized_abs(-params_35c[0])) + 1.0;
                scale_x_11c = static_cast<float>(
                    (1.0 - lookup_orientation_sine_quantized_abs(-params_35c[0]) * D(0.3f)) * field_37c * stretch);
                scale_y_120 = static_cast<float>(
                    (1.0 - lookup_orientation_sine_quantized_abs(-params_35c[0]) * D(0.3f)) * field_37c);
            }
            field_37c *= D(0.95f);
            FADE(9);
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 4:
            SCALE(scale_x_11c * D(0.8f));
            FADE_OUT(20);
            break;
        case 5:
            if (field_190 == 5) RETIRE();
            if (field_190 != 0) {
                for (int n = 0; n < 3; ++n) {
                    float pkt[3];
                    pkt[0] = -RND(180);
                    pkt[1] = RND(5) + 5.0;
                    pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(10)) > 5) + 8.0);
                    SPAWN(852, 1, pkt, 3);
                }
                RETIRE();
            }
            if (time_counter_144 >= 30) {
                byte_194 = 0;
                SCALE(scale_x_11c * D(0.98f));
                FADE_OUT(15);
            }
            break;
        case 6:
            SCALE(scale_x_11c * D(0.85f));
            FADE_OUT(15);
            break;
        case 7:
            rotation_12c += 12.0;
            SCALE(scale_x_11c + D(0.01f));
            FADE_OUT(15);
            if (related_39c != 0) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
            }
            break;
        case 8:
        case 9:
            SHARD_FALL();
            break;
        case 10:
        case 11:
            if (related_39c == 0) RETIRE();
            rotation_12c += field_380;
            params_35c[0] = static_cast<float>(field_378 + params_35c[0]);
            {
                ChirnoObjectUpdateView *const core = related_39c;
                x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) *
                           (core->scale_x_11c * params_35c[1]) * facing_104 +
                       core->x_ec;
            }
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) *
                       (related_39c->scale_y_120 * params_35c[1]) +
                   related_39c->y_f0;
            byte_358 = static_cast<signed char>(
                1 - (lookup_orientation_sine_quantized_abs(params_35c[0]) >= 0.0f) * 2);
            field_37c *= D(0.999f);
            FADE(9);
            break;
        }
        if (x_ec > 1580.0f || x_ec < -300.0f || y_f0 > 1000.0 || y_f0 < -100.0) RETIRE();
        STEP();
        FRAME_EXIT();

    case 857:
        switch (sequence_index_13e) {
        case 1:
        case 2:
            SCALE(scale_x_11c - D(0.001f));
            rotation_12c += field_378;
            velocity_y_f8 -= 0.5;
            FADE(4);
            if (x_ec > 1380.0f || x_ec < -100.0) RETIRE();
            STEP();
            break;
        case 3:
            SCALE(scale_x_11c * D(0.995f));
            rotation_12c += field_378;
            field_378 *= D(0.99f);
            field_37c -= D(0.1f);
            MOVE();
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.95f));
            if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
            if (params_35c[1] == 1.0f) FADE(10);
            velocity_y_f8 += field_37c;
            STEP();
            break;
        case 4:
            SCALE(scale_x_11c + D(0.001f));
            rotation_12c += field_378;
            field_378 *= D(0.95f);
            MOVE();
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.95f));
            if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
            if (params_35c[1] == 1.0f) FADE(10);
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8 * D(0.15f);
            break;
        case 5:
            SCALE(scale_x_11c + D(0.3f));
            FADE(20);
            break;
        case 6:
            SCALE(scale_x_11c * D(0.9f));
            FADE(30);
            break;
        case 7:
        case 8:
            if (owner_398->action_id_13c != 607) RETIRE();
            if (owner_398->sequence_index_13e != 1) RETIRE();
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0;
            break;
        case 9:
            if (owner_398->action_id_13c != 607) RETIRE();
            if (owner_398->sequence_index_13e != 2) RETIRE();
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0;
            if (owner_398->frame_index_140 >= 11) RETIRE();
            break;
        }
        if (owner_398->action_id_13c == 607 && owner_398->sequence_index_13e == 2 && owner_398->hit_stop_196 > 0)
            return;
        if (advance_frame()) --lifetime_34c;
        FROST_NOVA();
        return;

    case 858:
        switch (sequence_index_13e) {
        case 0:
            if (word_36c == 0) {
                if (owner->action_id_13c != 608) RETIRE();
                x_ec = owner->x_ec;
                y_f0 = owner->y_f0;
                if (owner->frame_index_140 == 10) word_36c = 1;
            } else {
                FADE(10);
            }
            break;
        case 1:
        case 2:
            SCALE(scale_x_11c - D(0.001f));
            rotation_12c += field_378;
            velocity_y_f8 -= 0.5;
            FADE(4);
            if (x_ec > 1380.0f || x_ec < -100.0) RETIRE();
            STEP();
            break;
        case 3:
            SCALE(scale_x_11c * D(0.995f));
            rotation_12c += field_378;
            field_378 *= D(0.99f);
            field_37c -= D(0.1f);
            MOVE();
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.95f));
            if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
            if (params_35c[1] == 1.0f) FADE(10);
            velocity_y_f8 += field_37c;
            STEP();
            break;
        case 4:
            SCALE(scale_x_11c + D(0.001f));
            rotation_12c += field_378;
            field_378 *= D(0.95f);
            MOVE();
            params_35c[1] = static_cast<float>(params_35c[1] * D(0.95f));
            if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
            if (params_35c[1] == 1.0f) FADE(10);
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8 * D(0.15f);
            break;
        case 5:
            SCALE(scale_x_11c + D(0.3f));
            FADE(20);
            break;
        case 6:
            SCALE(scale_x_11c * D(0.9f));
            FADE(30);
            break;
        }
        if (advance_frame()) --lifetime_34c;
        FROST_NOVA();
        return;

    case 860:
        switch (sequence_index_13e) {
        case 0:
            x_ec = owner_398->x_ec;
            y_f0 = static_cast<float>(owner_398->y_f0 + 110.0);
            scale_x_11c = static_cast<float>(scale_x_11c + D(0.05f));
            if (scale_x_11c > 2.0f) scale_x_11c = 2.0f;
            scale_y_120 = scale_x_11c;
            if (word_36c == 0) {
                if (color_a_113 <= 245) color_a_113 += 10;
                else color_a_113 = 255;
                if (owner_398->field_890 <= 0) word_36c = 1;
                if (time_counter_144 % 8 == 0) {
                    float pkt[3];
                    pkt[0] = RND(360);
                    pkt[1] = RND(5);
                    pkt[2] = 2.0f;
                    SPAWN(860, -1, pkt, 3);
                }
                if (time_counter_144 % 8 == 0 && owner_398->action_id_13c != 610) {
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 6.0f;
                    SPAWN(860, -1, pkt, 3);
                }
            } else {
                SCALE(scale_x_11c * D(0.98f));
                FADE(10);
            }
            break;
        case 1:
        case 4:
            SCALE(scale_x_11c * D(0.85f));
            FADE_OUT(15);
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 6: {
            float pkt[3];
            if (time_counter_144 % 15 == 0) {
                pkt[0] = RND(360);
                pkt[1] = RND(5);
                pkt[2] = 2.0f;
                SPAWN(860, -1, pkt, 3);
            }
            if (time_counter_144 >= 60) {
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 4;
                SPAWN(860, 1, pkt, 3);
                for (int n = 0; n < 12; ++n) {
                    pkt[0] = -RND(360);
                    pkt[1] = RND(7) + 8.0;
                    pkt[2] = static_cast<float>((static_cast<unsigned>(selector_random_roll(10)) > 5) + 8.0);
                    spawn_unparented(
                        860,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) *
                                               (pkt[1] * 5.0 * scale_x_11c) * facing_104 +
                                           x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-pkt[0]) *
                                               (pkt[1] * 5.0 * scale_y_120) +
                                           y_f0 + 100.0),
                        facing_104, 1, pkt, 3);
                }
                for (float n = 0; n < 6.0f; n += 1.0) {
                    pkt[0] = static_cast<float>(n * 60.0 - RND(30));
                    pkt[1] = RND(2) + 13.0;
                    pkt[2] = 2.0f;
                    spawn_unparented(
                        860,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-pkt[0]) * 50.0 * facing_104 +
                                           x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-pkt[0]) * 50.0 + y_f0 + 100.0),
                        facing_104, 1, pkt, 3);
                }
                RETIRE();
            }
            break;
        }
        case 8:
        case 9:
            SHARD_FALL();
            break;
        }
        STEP();
        FRAME_EXIT();

    case 863:
        switch (sequence_index_13e) {
        case 0:
            field_37c = static_cast<float>(field_37c + 35.0);
            if ((owner_398->action_id_13c == 613 || owner_398->action_id_13c == 663) &&
                owner_398->sequence_index_13e >= 4)
                word_374 = 1;
            if (owner_398->action_id_13c != 613 && owner_398->action_id_13c != 663) word_374 = 1;
            if (word_374 == 0) {
                x_ec = facing_104 * owner_398->frame_158->offset_x_98 + owner_398->x_ec;
                y_f0 = owner_398->y_f0 - owner_398->frame_158->offset_y_9c;
            } else {
                MOVE();
            }
            if (word_36c == 0) {
                if (params_35c[0] > 0.0f) {
                    if (owner_398->facing_104 * owner_398->field_754 > 0) {
                        if (params_35c[0] >= 15.0) {
                            params_35c[0] = static_cast<float>(params_35c[0] - 1.0);
                            if (params_35c[0] < 15.0) params_35c[0] = 15.0f;
                        }
                    }
                    if (owner_398->facing_104 * owner_398->field_754 < 0) {
                        if (params_35c[0] <= 75.0f) {
                            params_35c[0] = static_cast<float>(params_35c[0] + 1.0);
                            if (params_35c[0] >= 75.0f) params_35c[0] = 75.0f;
                        }
                    }
                }
                if (params_35c[0] < 0.0f) {
                    if (owner_398->facing_104 * owner_398->field_754 > 0) {
                        if (params_35c[0] <= -15.0) {
                            params_35c[0] = static_cast<float>(params_35c[0] + 1.0);
                            if (params_35c[0] >= -15.0) params_35c[0] = -15.0f;
                        }
                    }
                    if (owner_398->facing_104 * owner_398->field_754 < 0) {
                        if (params_35c[0] >= -75.0f) {
                            params_35c[0] = static_cast<float>(params_35c[0] - 1.0);
                            if (params_35c[0] <= -75.0f) params_35c[0] = -75.0f;
                        }
                    }
                }
                rotation_12c = params_35c[0];
                publish_bounds(0, static_cast<int>(scale_y_120 * 20.0), static_cast<int>(field_37c),
                               static_cast<int>(scale_y_120 * -20.0), static_cast<short>(params_35c[0]), 0, 0);
                advance_six(0);
                if (field_190 != 0) {
                    if (field_190 == 4) byte_194 = 0;
                    if (++word_36e >= 3) {
                        field_190 = 0;
                        word_36e = 0;
                    }
                }
                if (byte_194 <= 0 || time_counter_144 >= 300) {
                    word_36c = 1;
                    return;
                }
            } else {
                byte_194 = 0;
                scale_y_120 = static_cast<float>(scale_y_120 * D(0.85f));
                if (scale_y_120 <= D(0.05f)) RETIRE();
            }
            STEP();
            break;
        case 1:
            rotation_12c = RND(360);
            if (related_39c != 0) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
                if (related_39c->word_36c != 0) {
                    SCALE(scale_x_11c * D(0.85f));
                    if (scale_x_11c < D(0.05f)) RETIRE();
                }
            } else {
                SCALE(scale_x_11c * D(0.85f));
                if (scale_x_11c < 0.01f) RETIRE();
            }
            break;
        case 2:
            rotation_12c = RND(360);
            if (related_39c == 0) RETIRE();
            {
                float reach = related_39c->field_37c;
                x_ec = lookup_orientation_cosine_quantized_abs(-related_39c->rotation_12c) * reach *
                           related_39c->facing_104 +
                       related_39c->x_ec;
                y_f0 = lookup_orientation_sine_quantized_abs(-related_39c->rotation_12c) * reach +
                       related_39c->y_f0;
            }
            if (related_39c->word_36c != 0) {
                scale_x_11c = scale_y_120 = static_cast<float>(scale_y_120 * D(0.8f));
                if (scale_y_120 <= D(0.05f)) RETIRE();
            }
            break;
        }
        if (advance_frame()) --lifetime_34c;
        if (sequence_index_13e == 0) setup_hitbox_bounds(0, 0, field_37c, 256.0f);
        return;

    case 900:
        switch (sequence_index_13e) {
        case 0:
            if (word_36c == 0) {
                if (owner_398->action_id_13c >= 710 && owner_398->action_id_13c <= 714 && owner_398->sequence_index_13e <= 2) {
                    x_ec = owner_398->x_ec;
                    y_f0 = static_cast<float>(owner_398->y_f0 + 220.0);
                    SCALE(lookup_orientation_sine_quantized_abs(time_counter_144 * 2.0f) * 0.25 + field_378);
                    field_378 += D(0.01f);
                } else {
                    word_36c = 1;
                }
            } else {
                SCALE(scale_x_11c * D(0.9f));
                FADE_OUT(10);
            }
            break;
        case 1:
        case 4:
            SCALE(scale_x_11c * D(0.85f));
            FADE_OUT(15);
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 5:
        case 7:
            if (field_190 == 5) RETIRE();
            ICE_FLIGHT(0.35f);
            if (ICE_LANDED()) {
                owner_398->dispatch_character_wave_handle(1);
                ICE_CHIPS(900, 2, 8.0);
                RETIRE();
            }
            break;
        case 6:
            if (field_190 == 5) RETIRE();
            ICE_FLIGHT(0.1f);
            if (ICE_LANDED()) {
                owner_398->dispatch_character_wave_handle(1);
                ICE_CHIPS(900, 2, 8.0);
                RETIRE();
            }
            break;
        case 8:
        case 9:
            SHARD_FALL();
            break;
        case 10:
        case 11:
            SATELLITE(owner_398->action_id_13c >= 710 && owner_398->action_id_13c <= 714 && owner_398->sequence_index_13e == 1, 220.0);
            break;
        case 12:
        case 13:
            SATELLITE(owner_398->action_id_13c == 712 && owner_398->sequence_index_13e <= 1, 100.0);
            break;
        case 14:
            if (word_36c == 0) {
                if (owner_398->action_id_13c == 712 && owner_398->sequence_index_13e <= 3) {
                    BARRIER_PULSE(0.005f);
                } else {
                    word_36c = 1;
                }
            } else {
                SCALE(scale_x_11c * D(0.9f));
                FADE_OUT(10);
            }
            break;
        }
        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 900.0 || y_f0 < -100.0) RETIRE();
        STEP();
        FRAME_EXIT();

    case 910:
        switch (sequence_index_13e) {
        case 0:
            if (word_36c == 0) {
                if (owner_398->action_id_13c >= 720 && owner_398->action_id_13c <= 724 && owner_398->sequence_index_13e <= 1) {
                    BARRIER_PULSE(0.01f);
                } else {
                    word_36c = 1;
                }
            } else {
                SCALE(scale_x_11c * D(0.9f));
                FADE_OUT(10);
            }
            break;
        case 1:
        case 4:
            SCALE(scale_x_11c * D(0.85f));
            FADE_OUT(15);
            break;
        case 2:
            SHARD_TUMBLE(1.005f, 0.1f, 5);
            break;
        case 3:
            rotation_12c += field_378;
            velocity_y_f8 -= D(0.1f);
            SCALE(scale_x_11c * D(0.98f));
            FADE(15);
            break;
        case 5:
            if (field_190 == 5) RETIRE();
            ICE_FLIGHT(0.05f);
            if (ICE_LANDED()) {
                ICE_CHIPS(900, 2, 8.0);
                RETIRE();
            }
            break;
        case 6: {
            float pkt[3];
            if (field_190 == 5) RETIRE();
            rotation_12c = params_35c[0];
            params_35c[1] = static_cast<float>(params_35c[1] - 0.5);
            if (params_35c[1] <= 1.0f) params_35c[1] = 1.0f;
            MOVE();
            if (time_counter_144 % 15 == 0) {
                pkt[0] = RND(360);
                pkt[1] = RND(5) + 2.0;
                pkt[2] = 2.0f;
                SPAWN(910, 1, pkt, 3);
            }
            if (!owner_398->is_in_hitstun() && health_184 >= 0) {
                if (time_counter_144 >= 180) {
                    owner_398->dispatch_character_wave_handle(1);
                    ICE_CHIPS_INTO(910, 4, 16.0);
                    int fast;
                    int middle;
                    int slow;
                    switch (g_match_identifier) {
                    case 3:
                        fast = 3;
                        middle = 3;
                        slow = 3;
                        break;
                    case 2:
                        fast = 3;
                        middle = 2;
                        slow = 2;
                        break;
                    case 1:
                        fast = 4;
                        middle = 2;
                        slow = 1;
                        break;
                    case 0:
                        fast = 3;
                        middle = 1;
                        slow = 0;
                        break;
                    }
                    ICE_CHIPS_INTO(910, 4, 16.0);
                    pkt[2] = 5.0f;
                    for (int n = 0; n < fast; ++n) {
                        pkt[0] = static_cast<float>(params_35c[0] - 15.0 + RND(30));
                        pkt[1] = RND(30) * D(0.1f) + 10.0;
                        SPAWN(910, 1, pkt, 3);
                    }
                    for (int n = 0; n < middle; ++n) {
                        pkt[0] = static_cast<float>(params_35c[0] - 20.0 + RND(40));
                        pkt[1] = RND(30) * D(0.1f) + 6.5;
                        SPAWN(910, 1, pkt, 3);
                    }
                    for (int n = 0; n < slow; ++n) {
                        pkt[0] = static_cast<float>(params_35c[0] - 25.0 + RND(50));
                        pkt[1] = RND(30) * D(0.1f) + 3.0;
                        SPAWN(910, 1, pkt, 3);
                    }
                    pkt[1] = 0.3f;
                    pkt[2] = 15.0f;
                    SPAWN(910, 1, pkt, 3);
                    RETIRE();
                }
            } else {
                owner_398->dispatch_character_wave_handle(1);
                ICE_CHIPS_INTO(910, 4, 16.0);
                RETIRE();
            }
            break;
        }
        case 8:
        case 9:
        case 16:
        case 17:
            SHARD_FALL();
            break;
        case 10:
        case 11:
            SATELLITE(owner_398->action_id_13c >= 710 && owner_398->action_id_13c <= 714 && owner_398->sequence_index_13e == 1, 220.0);
            break;
        case 12:
        case 13:
            SATELLITE(owner_398->action_id_13c == 712 && owner_398->sequence_index_13e <= 1, 100.0);
            break;
        case 14:
            if (word_36c == 0) {
                if (owner_398->action_id_13c == 712 && owner_398->sequence_index_13e <= 3) {
                    BARRIER_PULSE(0.005f);
                } else {
                    word_36c = 1;
                }
            } else {
                SCALE(scale_x_11c * D(0.9f));
                FADE_OUT(10);
            }
            break;
        case 15:
            SCALE(scale_x_11c + params_35c[1]);
            params_35c[1] *= D(0.92f);
            FADE_OUT(15);
            break;
        }
        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 900.0 || y_f0 < -100.0) RETIRE();
        STEP();
        FRAME_EXIT();

    case 980:
        update_ping_pong_motion();
        FRAME_EXIT();

    case 989:
        if (owner->action_id_13c < 300) RETIRE();
        if (owner->hit_stop_196 > 0) return;
        if (sequence_index_13e == 0) {
            x_ec = facing_104 * params_35c[0] + owner->x_ec;
            y_f0 = params_35c[1] + owner->y_f0;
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
            if (color_a_113 < 250) color_a_113 += 5;
            else color_a_113 = 255;
            scale_x_11c -= D(0.002f);
            scale_y_120 -= D(0.002f);
            if (related_39c != 0) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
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
        if (sequence_index_13e == 0) {
            if (owner->action_id_13c == 302) {
                if ((owner->sequence_index_13e == 0 && owner->frame_index_140 <= 9) ||
                    (owner->sequence_index_13e == 1 && owner->frame_index_140 <= 11)) {
                    FOLLOW_MUZZLE();
                    MUZZLE_EXIT();
                } else if (frame_index_140 <= 6) {
                    set_sequence_frame(7);
                    return;
                }
            } else if (owner->action_id_13c == 307 && owner->frame_index_140 <= 13) {
                FOLLOW_MUZZLE();
            } else if (owner->action_id_13c == 322 && owner->frame_index_140 <= 8) {
                FOLLOW_MUZZLE();
            } else if (owner->action_id_13c == 696 && owner->frame_index_140 <= 13) {
                FOLLOW_MUZZLE();
            } else if (frame_index_140 <= 6) {
                set_sequence_frame(7);
                return;
            }
        }
        MUZZLE_EXIT();
    case 998:
        if (sequence_index_13e == 0) {
            if (owner_398->action_id_13c > 153 && owner_398->action_id_13c < 158) {
                x_ec = facing_104 * 57 + owner_398->x_ec;
                y_f0 = static_cast<float>(owner_398->y_f0 + 60.0);
            }
            if (owner_398->action_id_13c > 149 && owner_398->action_id_13c < 154) {
                x_ec = facing_104 * 57 + owner_398->x_ec;
                y_f0 = static_cast<float>(owner_398->y_f0 + 94.0);
            }
            if (owner_398->action_id_13c == 158) {
                x_ec = facing_104 * 57 + owner_398->x_ec;
                y_f0 = static_cast<float>(owner_398->y_f0 + 100.0);
            }
            if (owner_398->action_id_13c < 150 || owner_398->action_id_13c > 158) {
                next_sequence_block();
                owner_398->byte_7f5 = 0;
            }
        }
        if (sequence_index_13e == 1) {
            velocity_y_f8 -= D(0.2f);
            scale_x_11c *= D(0.99f);
            scale_y_120 *= D(0.99f);
            FADE(10);
            y_f0 += velocity_y_f8;
        }
        FRAME_EXIT();

    case 999:
        switch (sequence_index_13e) {
        case 0:
        case 1:
            owner->x_ec = x_ec;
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
