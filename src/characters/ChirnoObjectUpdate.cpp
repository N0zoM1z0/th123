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
#define OUT_OF_ARENA() (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -100.0)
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
// Shard flight: spin, grow, slow down and fall.
#define SHARD_DRIFT() \
    { \
        rotation_12c += field_378; \
        field_378 *= D(0.95f); \
        SCALE(scale_x_11c * D(1.005f)); \
        MOVE(); \
        params_35c[1] *= D(0.95f); \
        velocity_y_f8 += field_37c; \
        field_37c = static_cast<float>(field_37c - D(0.05f)); \
        if (field_37c <= -5.0f) field_37c = -5.0f; \
        FADE(5); \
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
#define SHARD_BOUNCE() \
    { \
        rotation_12c += field_378; \
        velocity_y_f8 = static_cast<float>(velocity_y_f8 - 0.5); \
        if (velocity_y_f8 < 0.0f && y_f0 <= stage_surface_height()) { \
            velocity_y_f8 *= -0.75; \
            velocity_x_f4 *= 0.5; \
        } \
        if (time_counter_144 >= word_36c) FADE(10); \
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

// Placeholder for actions that are not reconstructed yet; keeps the dispatch table shape.
#define NOT_PORTED(n) \
    { \
        field_388 = (n); \
        break; \
    }

namespace th123 {

void ChirnoObjectUpdateView::update_action_state() {
    switch (action_id_13c) {
    case 800:
        if (field_190 == 5 || OUT_OF_ARENA()) RETIRE();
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
            SHARD_DRIFT();
            break;
        case 3:
            SHARD_SHRINK();
            break;
        case 4:
        case 5:
            SHARD_BOUNCE();
            break;
        case 6:
            SHARD_SETTLE();
            break;
        }
        STEP();
        FRAME_EXIT();

    case 801:
        if (field_190 == 5 || OUT_OF_ARENA()) RETIRE();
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
            SHARD_DRIFT();
            break;
        case 3:
            SHARD_SHRINK();
            break;
        case 4:
        case 5:
            SHARD_BOUNCE();
            break;
        case 6:
            SHARD_SETTLE();
            break;
        }
        STEP();
        FRAME_EXIT();

    case 802:
        if (field_190 == 5 || OUT_OF_ARENA()) RETIRE();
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
            SHARD_BOUNCE();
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
                    if (lookup_orientation_sine_quantized_abs(-pkt[0]) < 0.0f)
                        word_36c = 1;
                    else
                        word_36c = -1;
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
            if (OUT_OF_ARENA()) RETIRE();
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
        NOT_PORTED(806);

    case 807:
        NOT_PORTED(807);

    case 808:
        NOT_PORTED(808);

    case 810:
        NOT_PORTED(810);

    case 811:
        NOT_PORTED(811);

    case 812:
        NOT_PORTED(812);

    case 815:
        NOT_PORTED(815);

    case 816:
        NOT_PORTED(816);

    case 817:
        NOT_PORTED(817);

    case 820:
        NOT_PORTED(820);

    case 821:
        NOT_PORTED(821);

    case 822:
        NOT_PORTED(822);

    case 825:
        NOT_PORTED(825);

    case 826:
        NOT_PORTED(826);

    case 827:
        NOT_PORTED(827);

    case 848:
        NOT_PORTED(848);

    case 849:
        NOT_PORTED(849);

    case 850:
        NOT_PORTED(850);

    case 851:
        NOT_PORTED(851);

    case 852:
        NOT_PORTED(852);

    case 854:
        NOT_PORTED(854);

    case 855:
        NOT_PORTED(855);

    case 856:
        NOT_PORTED(856);

    case 857:
        NOT_PORTED(857);

    case 858:
        NOT_PORTED(858);

    case 860:
        NOT_PORTED(860);

    case 863:
        NOT_PORTED(863);

    case 900:
        NOT_PORTED(900);

    case 910:
        NOT_PORTED(910);

    case 980:
        NOT_PORTED(980);

    case 989:
        NOT_PORTED(989);

    case 990:
        NOT_PORTED(990);

    case 998:
        NOT_PORTED(998);

    case 999:
        NOT_PORTED(999);
    }
}

} // namespace th123
