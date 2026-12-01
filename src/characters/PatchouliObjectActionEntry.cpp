// JP1.10a 0x005689E0: PatchouliObject primary slot +0x3C action entry initializer.
#include "characters/PatchouliObjectActionEntry.hpp"
#include <math.h>

namespace th123 {

#define SELECT() select_sequence(static_cast<int>(params_35c[2]))
#define MOVE() motion_004.set_components(params_35c[0], params_35c[1])
#define SPAWN(a, l, c) spawn_parented(a, x_ec, y_f0, facing_104, l, reinterpret_cast<const unsigned *>(payload), c)
#define UNSPAWN(a, l, c) spawn_unparented(a, x_ec, y_f0, facing_104, l, reinterpret_cast<const unsigned *>(payload), c)
#define SCALE(n, factor, base) scale_y_120 = scale_x_11c = static_cast<float>(random_float(n) * static_cast<double>(factor) + static_cast<double>(base))
#define ROUND_SCALE(n, factor, base) { float const product = random_float(n) * static_cast<double>(factor); scale_y_120 = scale_x_11c = static_cast<float>(product + static_cast<double>(base)); }

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

void PatchouliObjectEntryView::initialize_action_entry() {
    velocity_x_f4 = 0;
    velocity_y_f8 = 0;
    field_378 = 0;
    field_37c = 0;
    field_380 = 0;
    field_384 = 0;
    word_394 = 0;
    field_388 = 0;
    word_396 = 0;
    byte_194 = 0;
    field_198 = 1.0f;
    word_36c = 0;
    word_36e = 0;
    word_370 = 0;
    word_372 = 0;
    word_374 = 0;
    word_1a2 = 0;
    switch (action_id_13c) {
    case 800:
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 0)
            byte_194 = 1;
        if (sequence_id_13e == 1)
            ROUND_SCALE(50, 0.01f, 1.0);
        if (sequence_id_13e == 2)
            byte_194 = 3;
        return;
    case 801:
        byte_194 = 1;
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 2)
            field_378 = 0.7f;
        if (sequence_id_13e == 6)
            MOVE();
        if (sequence_id_13e == 8) {
            field_378 = 0.5f;
            MOVE();
            ROUND_SCALE(50, 0.01f, 1.0);
        }
        if (sequence_id_13e == 9) {
            byte_194 = 6;
            MOVE();
        }
        if (sequence_id_13e == 10) {
            ROUND_SCALE(50, 0.01f, 1.0);
            field_378 = random_float(10) - 5.0;
        }
        if (sequence_id_13e == 11)
            ROUND_SCALE(50, 0.01f, 1.0);
        if (sequence_id_13e == 12) {
            field_100 = 1;
            byte_194 = 3;
            velocity_x_f4 = params_35c[0];
            velocity_y_f8 = params_35c[1];
        }
        return;
    case 810: {
        float payload[3];
        byte_194 = 1;
        rotation_12c = params_35c[0];
        byte_18c = 0;
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 6) {
            payload[0] = params_35c[0];
            payload[1] = 0;
            payload[2] = 4;
            UNSPAWN(810, 1, 3);
        }
        if (sequence_id_13e == 0 || sequence_id_13e == 1 || sequence_id_13e == 6)
            MOVE();
        if (sequence_id_13e == 5) {
            SCALE(70, 0.01f, 0.8f);
            field_378 = 3.0 - random_float(6);
        }
        return;
    }
    case 811:
        byte_194 = 1;
        rotation_12c = params_35c[0];
        byte_18c = 5;
        SELECT();
        if (sequence_id_13e == 0) {
            rotation_12c = random_float(360);
            MOVE();
            field_378 = random_float(10) - 5.0;
        }
        if (sequence_id_13e == 1) {
            rotation_12c = random_float(360);
            MOVE();
            field_378 = random_float(10) - 5.0;
        }
        return;
    case 812:
        byte_18c = 10;
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 2)
            byte_194 = 1;
        if (sequence_id_13e == 1) {
            rotation_12c = random_float(360);
            field_378 = random_float(10) - 5.0;
        }
        return;
    case 815:
        field_378 = 0.5f;
        byte_18c = 1;
        SELECT();
        if (sequence_id_13e == 0) {
            byte_194 = 3;
            float const s = params_35c[0];
            scale_x_11c = scale_y_120 = s;
            replace_auxiliary(990);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = stage_height();
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            byte_194 = 3;
            int_190 = 0;
            velocity_y_f8 = params_35c[1];
        }
        if (sequence_id_13e == 2) {
            float const s = params_35c[1];
            scale_x_11c = scale_y_120 = s;
        }
        if (sequence_id_13e == 3) {
            alpha_113 = 0;
            rotation_12c = params_35c[0];
            field_124 = 85;
        }
        if (sequence_id_13e == 5) {
            rotation_12c = random_float(360);
            SCALE(50, 0.01f, 1.0);
            MOVE();
        }
        return;
    case 816:
        byte_18c = 6;
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 3) {
            scale_y_120 = scale_x_11c = 0.1f;
            byte_194 = 1;
            MOVE();
            field_378 = velocity_x_f4;
            field_37c = velocity_y_f8;
            velocity_x_f4 = 0;
            velocity_y_f8 = 0;
        }
        if (sequence_id_13e == 2) {
            rotation_12c = random_float(360);
            SCALE(75, 0.01f, 1.0);
            MOVE();
        }
        if (sequence_id_13e == 5 || sequence_id_13e == 6) {
            SCALE(30, 0.01f, 0.9f);
            MOVE();
            byte_194 = 1;
        }
        return;
    case 817:
        byte_18c = 11;
        SELECT();
        if (sequence_id_13e == 0) {
            scale_y_120 = scale_x_11c = 0.1f;
            byte_194 = 1;
            MOVE();
            field_380 = static_cast<float>(random_float(50) * static_cast<double>(0.01f) + 1.0);
        }
        if (sequence_id_13e == 2) {
            rotation_12c = random_float(360);
            SCALE(75, 0.01f, 1.0);
            MOVE();
        }
        if (sequence_id_13e == 3) {
            scale_y_120 = scale_x_11c = 0.5f;
            byte_194 = 1;
            alpha_113 = 0;
            velocity_y_f8 = 8;
            velocity_x_f4 = 4;
        }
        return;
    case 820:
        field_378 = random_float(10) + 5.0;
        byte_18c = 2;
        SELECT();
        if (sequence_id_13e == 1) {
            field_124 = random_float(80) + 50.0;
            field_128 = random_float(80) - 40.0;
            rotation_12c = random_float(360);
        }
        if (sequence_id_13e == 2)
            byte_194 = 1;
        return;
    case 821:
        byte_18c = 7;
        SELECT();
        if (sequence_id_13e == 1) {
            alpha_113 = 0;
            scale_y_120 = scale_x_11c = 3;
        }
        if (sequence_id_13e == 2)
            rotation_12c = params_35c[0];
        if (sequence_id_13e == 3)
            byte_194 = 1;
        if (sequence_id_13e == 5) {
            SCALE(100, 0.01f, 0.5);
        }
        if (sequence_id_13e == 7) {
            rotation_12c = random_float(360);
            SCALE(50, 0.01f, 1.0);
        }
        if (sequence_id_13e == 8)
            byte_194 = 1;
        if (sequence_id_13e == 9) {
            rotation_12c = random_float(360);
            field_128 = random_float(150) - 75.0;
            field_124 = random_float(150) - 75.0;
        }
        if (sequence_id_13e == 10) {
            field_124 = 80;
            alpha_113 = 0;
        }
        return;
    case 822: {
        float payload[4];
        byte_18c = 12;
        SELECT();
        if (sequence_id_13e == 0)
            byte_194 = 3;
        if (sequence_id_13e == 3) {
            byte_194 = 1;
            rotation_12c = params_35c[0];
            if (params_35c[3] != 0.0f) {
                payload[0] = static_cast<float>(params_35c[0] + 180.0);
                payload[1] = 0;
                payload[2] = 3;
                payload[3] = 0;
                spawn_parented(
                    822,
                    facing_104 * owner_398->frame_data_158->offset_x_98 + owner_398->x_ec,
                    owner_398->frame_data_158->offset_y_9c + owner_398->y_f0,
                    facing_104, 1, reinterpret_cast<const unsigned *>(payload), 4);
            }
            if (target_39c)
                attach_parent_link(target_39c);
        }
        if (sequence_id_13e == 4) {
            byte_194 = 1;
            rotation_12c = params_35c[0];
            if (params_35c[3] != 0.0f) {
                payload[0] = static_cast<float>(params_35c[0] + 180.0);
                payload[1] = 0;
                payload[2] = 4;
                payload[3] = 0;
                spawn_parented(
                    822,
                    facing_104 * owner_398->frame_data_158->offset_x_98 + owner_398->x_ec,
                    owner_398->frame_data_158->offset_y_9c + owner_398->y_f0,
                    facing_104, 1, reinterpret_cast<const unsigned *>(payload), 4);
            }
            if (target_39c)
                attach_parent_link(target_39c);
        }
        return;
    }
    case 825: {
        float payload[3];
        rotation_12c = params_35c[0];
        byte_18c = 3;
        SELECT();
        if (sequence_id_13e == 0) {
            scale_y_120 = 0;
            field_378 = x_ec - owner_398->x_ec;
            field_37c = y_f0 - owner_398->y_f0;
            payload[0] = params_35c[0];
            payload[1] = 40;
            payload[2] = 2;
            UNSPAWN(825, 1, 3);
        }
        if (sequence_id_13e == 2) {
            scale_y_120 = 0;
            field_378 = x_ec - owner_398->x_ec;
            field_37c = y_f0 - owner_398->y_f0;
            byte_194 = 1;
        }
        return;
    }
    case 826: {
        float payload[3];
        byte_18c = 8;
        SELECT();
        if (sequence_id_13e == 0) {
            MOVE();
            byte_194 = 3;
            if (owner_398->byte_6ac >= 2)
                byte_194 = 4;
            if (owner_398->byte_6ac >= 4)
                byte_194 = 5;
            payload[0] = rotation_12c;
            payload[1] = 0;
            payload[2] = 1;
            SPAWN(826, 1, 3);
        }
        if (sequence_id_13e == 2)
            rotation_12c = params_35c[0];
        return;
    }
    case 827: {
        float payload[3];
        rotation_12c = params_35c[0];
        byte_18c = 13;
        SELECT();
        if (sequence_id_13e <= 1) {
            velocity_y_f8 = 5;
            byte_194 = 1;
            field_37c = static_cast<float>(random_float(180) + 360.0);
            payload[0] = rotation_12c;
            payload[1] = 0;
            payload[2] = 4;
            SPAWN(827, 1, 3);
            replace_auxiliary(990);
            aux_154->scale_x_f8 = 3;
            aux_154->scale_y_fc = 2;
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = stage_height();
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        if (sequence_id_13e == 4)
            rotation_12c = params_35c[0];
        if (sequence_id_13e == 6) {
            rotation_12c = params_35c[0];
            payload[0] = params_35c[0];
            payload[1] = 0.2f;
            payload[2] = 7;
            UNSPAWN(827, 1, 3);
        }
        if (sequence_id_13e == 7)
            rotation_12c = params_35c[0];
        if (sequence_id_13e == 8) {
            rotation_12c = params_35c[0];
            replace_auxiliary(990);
            aux_154->scale_x_f8 = 3;
            aux_154->scale_y_fc = 2;
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = stage_height();
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        return;
    }
    case 830: {
        float payload[4];
        byte_18c = 4;
        SELECT();
        if (sequence_id_13e == 0) {
            replace_auxiliary(990);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = stage_height();
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            velocity_y_f8 = 60;
            byte_194 = 1;
            payload[1] = 15;
            payload[2] = 3;
            payload[3] = 0;
            for (float n = 0; n < 6; n += 1.0) {
                payload[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(40) - 20)) + n * 60.0;
                UNSPAWN(830, 1, 4);
            }
        }
        if (sequence_id_13e == 2) {
            field_378 = random_float(10) - 5.0;
            byte_194 = 1;
            rotation_12c = random_float(360);
            MOVE();
            SCALE(25, 0.01f, 1.0);
        }
        if (sequence_id_13e == 3) {
            rotation_12c = random_float(360);
            ROUND_SCALE(60, 0.01f, 0.7f);
        }
        if (sequence_id_13e == 4) {
            rotation_12c = random_float(360);
            ROUND_SCALE(10, 0.1f, 0.5);
        }
        if (sequence_id_13e == 5) {
            field_378 = random_float(14) - 7.0;
            rotation_12c = random_float(360);
            MOVE();
            SCALE(100, 0.01f, 0.5);
        }
        return;
    }
    case 831: {
        float payload[3];
        byte_18c = 9;
        SELECT();
        if (sequence_id_13e == 0) {
            if (target_39c)
                attach_parent_link(target_39c);
            byte_194 = 1;
            replace_auxiliary(990);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = static_cast<float>(y_f0 + 320.0);
            aux_154->scale_y_fc = aux_154->scale_x_f8 = 2;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            velocity_y_f8 = 80;
            payload[1] = 15;
            payload[2] = 1;
            for (float n = 0; n < 6; n += 1.0) {
                payload[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(40) - 20)) + n * 60.0;
                spawn_unparented(831, x_ec, static_cast<float>(y_f0 + 320.0), facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (facing_104 == 1) {
                payload[0] = -95;
                payload[1] = 100;
                if (owner_398->byte_6ad >= 4) {
                    payload[2] = 3;
                    spawn_parented(831, static_cast<float>(owner_398->x_ec + 110.0), static_cast<float>(owner_398->y_f0 - 420.0), -1, 1, reinterpret_cast<const unsigned *>(payload), 3);
                } else {
                    payload[2] = 0;
                    spawn_parented(831, static_cast<float>(owner_398->x_ec + 100.0), static_cast<float>(owner_398->y_f0 - 320.0), -1, 1, reinterpret_cast<const unsigned *>(payload), 3);
                }
            }
        }
        if (sequence_id_13e == 1) {
            rotation_12c = random_float(360);
            ROUND_SCALE(60, 0.01f, 0.7f);
            field_378 = random_float(10) - 5.0;
        }
        if (sequence_id_13e == 2) {
            rotation_12c = random_float(360);
            ROUND_SCALE(60, 0.01f, 0.7f);
            field_378 = random_float(10) - 5.0;
        }
        if (sequence_id_13e == 3) {
            if (target_39c)
                attach_parent_link(target_39c);
            byte_194 = 1;
            replace_auxiliary(990);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = static_cast<float>(y_f0 + 380.0);
            aux_154->scale_y_fc = aux_154->scale_x_f8 = 3;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            velocity_y_f8 = 80;
            payload[1] = 15;
            payload[2] = 1;
            for (float n = 0; n < 6; n += 1.0) {
                payload[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(40) - 20)) + n * 60.0;
                spawn_unparented(831, x_ec, static_cast<float>(y_f0 + 380.0), facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (facing_104 == 1) {
                payload[0] = -95;
                payload[1] = 100;
                if (owner_398->byte_6ad >= 4) {
                    payload[2] = 3;
                    spawn_parented(831, static_cast<float>(owner_398->x_ec + 110.0), static_cast<float>(owner_398->y_f0 - 380.0), -1, 1, reinterpret_cast<const unsigned *>(payload), 3);
                } else {
                    payload[2] = 0;
                    spawn_parented(831, static_cast<float>(owner_398->x_ec + 100.0), static_cast<float>(owner_398->y_f0 - 320.0), -1, 1, reinterpret_cast<const unsigned *>(payload), 3);
                }
            }
        }
        return;
    }
    case 832:
        byte_18c = 14;
        SELECT();
        if (sequence_id_13e == 2) {
            replace_auxiliary(990);
            aux_154->scale_y_fc = aux_154->scale_x_f8 = 10;
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = static_cast<float>(y_f0 + 150.0);
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            params_35c[0] = static_cast<float>(fabs(params_35c[0]));
            params_35c[0] = static_cast<float>(params_35c[0] * -1.0);
            rotation_12c = params_35c[0];
            MOVE();
            float const sx = static_cast<float>(random_float(30) * static_cast<double>(0.01f));
            scale_x_11c = static_cast<float>(sx + static_cast<double>(0.7f));
            float const sy = static_cast<float>(random_float(10) * static_cast<double>(0.01f));
            scale_y_120 = static_cast<float>(sy + static_cast<double>(0.9f));
        }
        return;
    case 848: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 5) {
            scale_y_120 = scale_x_11c = 0.2f;
            field_378 = x_ec - owner_398->x_ec;
            field_37c = y_f0 - owner_398->y_f0;
            byte_194 = 4;
        }
        if (sequence_id_13e == 7 && params_35c[1] == 1)
            scale_y_120 = scale_x_11c = 1.5f;
        if (sequence_id_13e == 8) {
            scale_y_120 = scale_x_11c = 0.2f;
            word_36e = 0;
            field_378 = x_ec - owner_398->x_ec;
            field_37c = y_f0 - owner_398->y_f0;
            byte_194 = 0;
        }
        if (sequence_id_13e == 9)
            word_36c = 1;
        if (sequence_id_13e == 10) {
            word_36c = 1;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 11;
            UNSPAWN(848, 1, 3);
        }
        if (sequence_id_13e == 11) {
            word_36c = 1;
            field_128 = 70;
        }
        if (sequence_id_13e == 12) {
            byte_194 = 0;
            word_36c = 1;
        }
        if (sequence_id_13e == 13) {
            word_36c = 1;
            field_378 = random_float(10) + 5.0;
            field_124 = random_float(80) + 50.0;
            field_128 = random_float(80) - 40.0;
            rotation_12c = random_float(360);
        }
        return;
    }
    case 850:
        byte_194 = 1;
        SELECT();
        if (sequence_id_13e == 0) {
            word_360 = 1;
            scale_y_120 = scale_x_11c = 0;
            byte_194 = 1;
        }
        if (sequence_id_13e == 2) {
            byte_194 = 1;
            rotation_12c = params_35c[0];
        }
        if (sequence_id_13e == 3)
            field_378 = 0.5f;
        if (sequence_id_13e == 4) {
            ROUND_SCALE(10, 0.1f, 0.25);
            word_36c = selector_random_roll(40);
        }
        if (sequence_id_13e == 5) {
            MOVE();
            field_378 = random_float(10) - 5.0;
        }
        if (sequence_id_13e == 6) {
            ROUND_SCALE(10, 0.1f, 0.75);
            rotation_12c = random_float(360);
        }
        return;
    case 851:
        byte_194 = 1;
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 1)
            MOVE();
        if (sequence_id_13e == 3) {
            field_378 = 0.5f;
            MOVE();
            ROUND_SCALE(50, 0.01f, 1.0);
        }
        return;
    case 852:
        scale_y_120 = scale_x_11c = 0;
        SELECT();
        if (sequence_id_13e == 3) {
            ROUND_SCALE(75, 0.01f, 0.75);
            rotation_12c = random_float(360);
            field_378 = random_float(10) + 10.0;
        }
        return;
    case 853:
        rotation_12c = params_35c[0];
        word_360 = 1;
        SELECT();
        if (sequence_id_13e == 0)
            field_378 = 1;
        if (sequence_id_13e == 4) {
            scale_y_120 = 0;
            if (params_35c[1] == 0) {
                field_380 = 2;
                float product = random_float(5) * static_cast<double>(0.1f);
                field_378 = product + 0.5;
                field_37c = 1;
            }
            if (params_35c[1] == 1) {
                field_380 = -4;
                float product = random_float(2) * static_cast<double>(0.1f);
                field_378 = product + static_cast<double>(0.2f);
                field_37c = 1;
            }
        }
        if (sequence_id_13e == 6)
            ROUND_SCALE(10, 0.1f, 0.5);
        if (sequence_id_13e == 7)
            ROUND_SCALE(125, 0.01f, 0.75);
        return;
    case 854: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            field_378 = 1;
            scale_y_120 = scale_x_11c = 0;
            word_360 = 1;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 1;
            SPAWN(854, -1, 3);
            payload[2] = 2;
            SPAWN(854, -1, 3);
            field_124 = 75;
        }
        if (sequence_id_13e == 1) {
            alpha_113 = 0;
            field_378 = 1;
            word_360 = 1;
            scale_y_120 = scale_x_11c = 0;
            field_124 = 75;
        }
        if (sequence_id_13e == 2) {
            word_360 = 1;
            field_378 = 1;
            scale_y_120 = scale_x_11c = 0;
            field_124 = 75;
        }
        if (sequence_id_13e == 3) {
            alpha_113 = 0;
            field_378 = 1;
            color_111 = 0;
            color_112 = 0;
            ROUND_SCALE(20, 0.1f, 1.0);
            field_378 = random_float(4) + 2.0;
            if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                field_378 = field_378 * -1.0;
            field_124 = 75;
        }
        if (sequence_id_13e == 4) {
            if (target_39c) {
                x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] * facing_104 + target_39c->x_ec;
                y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * params_35c[1] * static_cast<double>(0.2f) + target_39c->y_f0;
            }
            scale_y_120 = 0.01f;
            scale_x_11c = 0.01f;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            byte_194 = 99;
            SPAWN(854, layer_358, 3);
            payload[2] = 6;
            SPAWN(854, layer_358, 3);
        }
        if (sequence_id_13e == 5 || sequence_id_13e == 6)
            scale_y_120 = scale_x_11c = 0.1f;
        if (sequence_id_13e == 7)
            ROUND_SCALE(125, 0.01f, 0.75);
        if (sequence_id_13e == 8) {
            field_124 = 75;
            byte_194 = 1;
        }
        if (sequence_id_13e == 9) {
            alpha_113 = static_cast<unsigned char>(params_35c[1]);
            color_112 = static_cast<unsigned char>(params_35c[1]);
            color_111 = static_cast<unsigned char>(params_35c[1]);
            color_110 = static_cast<unsigned char>(params_35c[1]);
            scale_y_120 = scale_x_11c = params_35c[3];
            field_124 = 75;
        }
        return;
    }
    case 855:
        SELECT();
        if (sequence_id_13e <= 4) {
            field_378 = x_ec;
            field_37c = y_f0;
            field_380 = 1;
        }
        if (sequence_id_13e >= 5 && sequence_id_13e <= 9) {
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_id_13e >= 15 && sequence_id_13e <= 19)
            byte_194 = 0;
        if (sequence_id_13e >= 20 && sequence_id_13e <= 24)
            field_378 = 0.6f;
        return;
    case 856:
        SELECT();
        if (sequence_id_13e == 0)
            scale_y_120 = scale_x_11c = 0.1f;
        if (sequence_id_13e == 2 || sequence_id_13e == 4) {
            rotation_12c = random_float(360);
            SCALE(75, 0.01f, 1.0);
            MOVE();
        }
        if (sequence_id_13e == 3) {
            MOVE();
            scale_y_120 = scale_x_11c = 0.1f;
        }
        if (sequence_id_13e == 5) {
            MOVE();
            byte_194 = 1;
            SCALE(20, 0.01f, 0.9f);
        }
        return;
    case 857:
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 1) {
            field_378 = x_ec;
            field_37c = y_f0;
            field_380 = 8;
            replace_secondary(static_cast<unsigned short>(992 + (sequence_id_13e == 1)), 20, 20, 1, 2);
        }
        if (sequence_id_13e == 2 || sequence_id_13e == 3)
            field_378 = 1;
        if (sequence_id_13e == 4 || sequence_id_13e == 5)
            byte_194 = 1;
        if (sequence_id_13e == 6 || sequence_id_13e == 7)
            ROUND_SCALE(5, 0.1f, 1.0);
        if (sequence_id_13e == 8 || sequence_id_13e == 9)
            field_378 = 1;
        if (sequence_id_13e == 10 || sequence_id_13e == 11)
            ROUND_SCALE(10, 0.1f, 0.5);
        return;
    case 860:
        SELECT();
        if (sequence_id_13e == 0) {
            alpha_113 = 0;
            field_378 = 1;
        }
        return;
    case 861: {
        float payload[3];
        SELECT();
        if (sequence_id_13e <= 1) {
            MOVE();
            rotation_12c = params_35c[0];
        }
        if (sequence_id_13e == 2 || sequence_id_13e == 3) {
            SCALE(20, 0.01f, 0.9f);
            rotation_12c = params_35c[0];
            byte_194 = 1;
            for (int n = 0; n < 3; ++n) {
                payload[0] = random_float(360);
                payload[1] = static_cast<float>(random_float(10) + 6.0);
                payload[2] = static_cast<float>(sequence_id_13e + 2.0);
                UNSPAWN(861, 1, 3);
            }
        }
        if (sequence_id_13e == 4 || sequence_id_13e == 5) {
            rotation_12c = random_float(360);
            SCALE(10, 0.1f, 0.5);
            word_36c = 5 - selector_random_roll(10);
        }
        return;
    }
    case 862: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            byte_194 = 1;
            replace_auxiliary(990);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = static_cast<float>(y_f0 + 512.0);
            aux_154->scale_x_f8 = 4;
            aux_154->scale_y_fc = 10;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            velocity_y_f8 = 80;
            payload[1] = 15;
            payload[2] = 1;
            for (float n = 0; n < 6; n += 1.0) {
                payload[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(40) - 20)) + n * 60.0;
                spawn_unparented(831, x_ec, static_cast<float>(y_f0 + 512.0), facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
        }
        if (sequence_id_13e == 1) {
            rotation_12c = random_float(360);
            ROUND_SCALE(60, 0.01f, 0.7f);
            field_378 = random_float(10) - 5.0;
        }
        if (sequence_id_13e == 2) {
            rotation_12c = random_float(360);
            ROUND_SCALE(60, 0.01f, 0.7f);
            field_378 = random_float(10) - 5.0;
        }
        if (sequence_id_13e == 3) {
            attach_parent_link(target_39c);
            byte_194 = 1;
            replace_auxiliary(990);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = static_cast<float>(y_f0 + 480.0);
            aux_154->scale_y_fc = aux_154->scale_x_f8 = 3;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            velocity_y_f8 = 80;
            payload[1] = 15;
            payload[2] = 1;
            for (float n = 0; n < 6; n += 1.0) {
                payload[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(40) - 20)) + n * 60.0;
                spawn_unparented(831, x_ec, static_cast<float>(y_f0 + 480.0), facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
        }
        return;
    }
    case 863: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            field_378 = 0.075f;
            byte_194 = 1;
            scale_y_120 = scale_x_11c = 0.1f;
            rotation_12c = random_float(360);
        }
        if (sequence_id_13e == 1) {
            scale_x_11c = 2;
            rotation_12c = params_35c[0];
            MOVE();
            byte_194 = 1;
        }
        if (sequence_id_13e == 2) {
            SCALE(20, 0.1f, 1.0);
        }
        if (sequence_id_13e == 3)
            word_360 = 1;
        if (sequence_id_13e == 4) {
            field_378 = 17.5f;
            word_370 = 255;
            replace_secondary(992, 30, 60, 2, 2);
        }
        if (sequence_id_13e == 5) {
            for (float n = 0; n < 5; n += 1.0) {
                payload[0] = static_cast<float>(n * 72.0);
                payload[1] = 0;
                payload[2] = 4;
                SPAWN(863, 1, 3);
            }
        }
        return;
    }
    case 890:
        word_360 = 1;
        return;
    case 900: {
        float payload[3];
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            switch (g_match_identifier) {
            case 3: word_36e = selector_random_roll(5) + 20; break;
            case 2: word_36e = selector_random_roll(10) + 30; break;
            case 1: word_36e = selector_random_roll(20) + 40; break;
            case 0: word_36e = selector_random_roll(30) + 60; break;
            }
        }
        if (sequence_id_13e == 1) {
            MOVE();
            rotation_12c = random_float(360);
            field_378 = random_float(10) - 5.0;
            SCALE(10, 0.1f, 0.75);
        }
        if (sequence_id_13e == 2) {
            byte_194 = 1;
            MOVE();
            SCALE(5, 0.1f, 0.75);
        }
        if (sequence_id_13e == 3) {
            switch (g_match_identifier) {
            case 3: field_378 = 12; break;
            case 2: field_378 = 10; break;
            case 1: field_378 = 9; break;
            case 0: field_378 = 8; break;
            }
            for (float n = 0; n < params_35c[3]; n += 1.0) {
                payload[0] = static_cast<float>(n * 360.0 / params_35c[3]);
                payload[1] = 0;
                payload[2] = 0;
                SPAWN(900, 1, 3);
            }
        }
        return;
    }
    case 910:
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 1) {
            rotation_12c = params_35c[0];
            MOVE();
            byte_194 = 1;
        }
        if (sequence_id_13e == 2) {
            MOVE();
            rotation_12c = random_float(360);
            field_378 = random_float(10) - 5.0;
            SCALE(10, 0.1f, 0.75);
        }
        if (sequence_id_13e == 3) {
            x_ec = lookup_orientation_cosine_quantized_abs(-field_378) * params_35c[1] * facing_104 + owner_398->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(-field_378) * params_35c[1] + (owner_398->y_f0 + 100.0);
            field_378 = params_35c[3] + params_35c[0];
            scale_y_120 = scale_x_11c = 0.1f;
        }
        return;
    case 920:
        SELECT();
        if (sequence_id_13e == 0)
            field_128 = 90;
        if (sequence_id_13e == 7 || sequence_id_13e == 8) {
            MOVE();
            SCALE(6, 0.1f, 0.75);
        }
        if (sequence_id_13e == 9 || sequence_id_13e == 10) {
            rotation_12c = random_float(360);
            MOVE();
            SCALE(6, 0.1f, 0.75);
        }
        return;
    case 970:
        SELECT();
        if (sequence_id_13e <= 1) {
            rotation_12c = random_float(360);
            field_378 = static_cast<float>(random_float(12) - 6.0);
            SCALE(15, 0.1f, 0.5);
            field_37c = facing_104 * owner_398->frame_data_158->offset_x_98 + owner_398->x_ec;
            field_380 = owner_398->y_f0 - owner_398->frame_data_158->offset_y_9c;
        }
        return;
    case 980:
        continue_action_980();
        return;
    case 998:
        rotation_12c = 0;
        field_128 = 60;
        return;
    default:
        continue_default_action();
        return;
    }
}

#undef ROUND_SCALE
#undef SCALE
#undef UNSPAWN
#undef SPAWN
#undef MOVE
#undef SELECT

} // namespace th123
