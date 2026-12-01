// JP1.10a 0x005C6DA0: YuyukoObject primary slot +0x3C action entry initializer.
#include "characters/YuyukoObjectActionEntry.hpp"

namespace th123 {

#define SELECT() select_sequence(static_cast<int>(params_35c[2]))
#define MOVE() motion_004.set_components(params_35c[0], params_35c[1])
#define SPAWN(a, l, c) spawn_parented(a, x_ec, y_f0, static_cast<unsigned char>(facing_104), l, reinterpret_cast<const unsigned *>(payload), c)
#define UNSPAWN(a, l, c) spawn_unparented(a, x_ec, y_f0, static_cast<unsigned char>(facing_104), l, reinterpret_cast<const unsigned *>(payload), c)
#define SCALE(n, factor, base) scale_y_120 = scale_x_11c = static_cast<float>(random_float(n) * static_cast<double>(factor) + static_cast<double>(base))
#define ROUND_SCALE(n, factor, base) { float const product = random_float(n) * static_cast<double>(factor); scale_y_120 = scale_x_11c = static_cast<float>(product + static_cast<double>(base)); }
#define JITTER() { float const product = random_float(100) * static_cast<double>(0.1f); field_378 = product - 5.0; }

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

void YuyukoObjectEntryView::initialize_action_entry() {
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
    case 800: {
        float payload[3];
        byte_194 = 1;
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e >= 0 && sequence_id_13e <= 3) {
            scale_y_120 = scale_x_11c = 0.1f;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_id_13e + 8;
            SPAWN(800, -1, 3);
        }
        if (sequence_id_13e >= 4 && sequence_id_13e <= 7) {
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_id_13e >= 12 && sequence_id_13e <= 15) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_id_13e - 4;
            SPAWN(800, -1, 3);
        }
        break;
    }
    case 801:
        SELECT();
        if (sequence_id_13e == 1) {
            MOVE();
            byte_194 = 1;
        }
        if (sequence_id_13e == 2) {
            velocity_y_f8 = y_f0;
            velocity_x_f4 = 0;
        }
        if (sequence_id_13e == 3)
            byte_194 = 3;
        if (sequence_id_13e == 4)
            velocity_y_f8 = 2;
        if (sequence_id_13e == 5) {
            MOVE();
            byte_194 = 1;
        }
        break;
    case 810: {
        float payload[3];
        byte_194 = 1;
        rotation_12c = params_35c[0];
        byte_18c = 0;
        SELECT();
        if (sequence_id_13e >= 0 && sequence_id_13e <= 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_id_13e + 8;
            SPAWN(810, -1, 3);
        }
        if (sequence_id_13e >= 4 && sequence_id_13e <= 7) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_id_13e == 13)
            velocity_y_f8 = 5;
        break;
    }
    case 811: {
        float payload[3];
        rotation_12c = params_35c[0];
        byte_18c = 4;
        SELECT();
        if (sequence_id_13e >= 0 && sequence_id_13e <= 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_id_13e + 8;
            SPAWN(811, 1, 3);
        }
        if (sequence_id_13e >= 4 && sequence_id_13e <= 7) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_id_13e >= 8 && sequence_id_13e <= 11) {
            byte_194 = 1;
            field_378 = x_ec;
            field_37c = y_f0;
            scale_x_11c = 0;
            scale_y_120 = 2;
        }
        if (sequence_id_13e == 13)
            velocity_y_f8 = 5;
        if (sequence_id_13e == 14) {
            if (owner_398->byte_6a8 <= 1) {
                for (float n = 0; n < 3; n += 1.0) {
                    payload[0] = n * 15.0 - params_35c[0];
                    payload[1] = 20;
                    payload[2] = n;
                    SPAWN(811, 1, 3);
                }
                word_374 = 3;
            } else if (owner_398->byte_6a8 <= 2) {
                for (float n = 0; n < 4; n += 1.0) {
                    payload[0] = n * 15.0 - params_35c[0];
                    payload[1] = 20;
                    payload[2] = n;
                    SPAWN(811, 1, 3);
                }
                word_374 = 4;
            } else if (owner_398->byte_6a8 <= 3) {
                for (float n = 0; n < 5; n += 1.0) {
                    payload[0] = n * 15.0 - params_35c[0];
                    payload[1] = 20;
                    payload[2] = static_cast<int>(n) % 4;
                    SPAWN(811, 1, 3);
                }
                word_374 = 5;
            } else {
                for (float n = 0; n < 6; n += 1.0) {
                    payload[0] = n * 15.0 - params_35c[0];
                    payload[1] = 20;
                    payload[2] = static_cast<int>(n) % 4;
                    SPAWN(811, 1, 3);
                }
                word_374 = 6;
            }
        }
        break;
    }
    case 812:
        rotation_12c = params_35c[0];
        byte_18c = 8;
        SELECT();
        if (sequence_id_13e == 1 || sequence_id_13e == 4 || sequence_id_13e == 5)
            byte_194 = 1;
        if (sequence_id_13e == 2) {
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_id_13e == 3) {
            SCALE(10, 0.1f, 0.5);
        }
        break;
    case 815:
        byte_194 = 5;
        byte_18c = 1;
        SELECT();
        if (sequence_id_13e >= 1 && sequence_id_13e <= 3) {
            scale_x_11c = 10;
            scale_y_120 = 0.1f;
        }
        break;
    case 816: {
        float payload[3];
        byte_194 = 1;
        byte_18c = 5;
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e >= 0 && sequence_id_13e <= 3) {
            SCALE(4, 0.1f, 0.8f);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_id_13e + 8;
            SPAWN(816, -1, 3);
        }
        if (sequence_id_13e >= 4 && sequence_id_13e <= 7) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_id_13e == 12) {
            MOVE();
            payload[0] = 0;
            payload[2] = 13;
            UNSPAWN(816, 1, 3);
            payload[1] = 0.5f;
            payload[2] = 14;
            UNSPAWN(816, 1, 3);
        }
        if (sequence_id_13e == 15)
            scale_y_120 = scale_x_11c = params_35c[1];
        if (sequence_id_13e == 16) {
            alpha_113 = 0;
            byte_194 = 0;
            rotation_12c = params_35c[0] + 180.0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 8;
            SPAWN(816, -1, 3);
        }
        break;
    }
    case 817:
        SELECT();
        byte_18c = 9;
        if (sequence_id_13e == 1) {
            word_36c = 1;
            velocity_x_f4 = params_35c[0];
            velocity_y_f8 = params_35c[1];
            byte_194 = 1;
        }
        if (sequence_id_13e == 2) {
            MOVE();
            SCALE(75, 0.01f, 0.75);
        }
        if (sequence_id_13e == 3) {
            MOVE();
            velocity_y_f8 = velocity_y_f8 + 2.0;
        }
        break;
    case 820:
        SELECT();
        byte_18c = 2;
        byte_194 = 3;
        field_378 = owner_398->x_ec + facing_104 * 50;
        field_37c = owner_398->y_f0 + 170.0;
        field_380 = 1;
        word_372 = 4;
        if (sequence_id_13e == 4) {
            if (owner_398->byte_6a6 >= 1)
                word_372 = 5;
            if (owner_398->byte_6a6 >= 3)
                ++word_372;
            if (owner_398->byte_6a6 >= 4)
                ++word_372;
        }
        if (sequence_id_13e == 3)
            velocity_y_f8 = 5;
        break;
    case 821:
        byte_18c = 6;
        SELECT();
        if (sequence_id_13e == 0)
            MOVE();
        if (sequence_id_13e == 1) {
            field_378 = 255;
            byte_194 = 1;
            MOVE();
        }
        if (sequence_id_13e == 3) {
            x_ec = lookup_orientation_cosine_quantized_abs(params_35c[0]) * params_35c[1] + parent_39c->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(params_35c[0]) * params_35c[1] + parent_39c->y_f0;
            ROUND_SCALE(10, 0.1f, 0.5);
        }
        break;
    case 822:
        SELECT();
        if (sequence_id_13e == 0)
            alpha_113 = 0;
        if (sequence_id_13e == 1) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_id_13e == 5) {
            scale_y_120 = scale_x_11c = static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) * static_cast<double>(0.1f) + scale_x_11c);
        }
        break;
    case 825:
        SELECT();
        if (sequence_id_13e == 0) {
            field_124 = 40;
            field_128 = facing_104 * -40;
            rotation_12c = random_float(360);
            scale_x_11c = static_cast<float>(random_float(25) * static_cast<double>(0.01f) + 0.5);
            if (owner_398->byte_6a7 >= 3)
                scale_x_11c = scale_x_11c + 0.25;
            scale_y_120 = scale_x_11c;
        }
        if (sequence_id_13e == 1) {
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_id_13e == 2) {
            rotation_12c = random_float(360);
            JITTER();
            MOVE();
            SCALE(150, 0.01f, 1.5);
            velocity_y_f8 = static_cast<float>(velocity_y_f8 * static_cast<double>(0.1f));
            if (velocity_y_f8 < 0.0f)
                velocity_y_f8 = -velocity_y_f8;
            velocity_y_f8 = static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(60))) * static_cast<double>(0.1f) + 3.0 + velocity_y_f8);
            word_36c = selector_random_roll(15) + 7;
        }
        break;
    case 826: {
        float payload[3];
        rotation_12c = params_35c[0];
        byte_18c = 7;
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 5) {
            for (int n = 0; n < 8; ++n) {
                payload[0] = random_float(360);
                payload[1] = random_float(50) * static_cast<double>(0.1f) + 5.0;
                payload[2] = 1;
                UNSPAWN(826, 1, 3);
            }
            return;
        }
        if (sequence_id_13e >= 1 && sequence_id_13e <= 4) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        break;
    }
    case 827:
        rotation_12c = params_35c[0];
        byte_18c = 11;
        SELECT();
        if (sequence_id_13e == 1) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        break;
    case 848:
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 3)
            field_124 = facing_104 * 60;
        if (sequence_id_13e == 4)
            field_124 = facing_104 * 20;
        if (sequence_id_13e == 10) {
            field_378 = x_ec - owner_398->x_ec;
            field_37c = y_f0 - owner_398->y_f0;
            velocity_x_f4 = 25;
            velocity_y_f8 = -3;
        }
        if (sequence_id_13e == 11) {
            ROUND_SCALE(5, 0.1f, 0.75);
        }
        if (sequence_id_13e == 12)
            field_124 = facing_104 * 60;
        break;
    case 850: {
        float payload[3];
        byte_194 = 1;
        SELECT();
        if (sequence_id_13e >= 0 && sequence_id_13e <= 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_id_13e + 8;
            SPAWN(850, 1, 3);
            params_35c[0] = params_35c[0] + 30.0;
            field_378 = 2;
        }
        if (sequence_id_13e >= 4 && sequence_id_13e <= 7) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        rotation_12c = params_35c[0];
        break;
    }
    case 851:
        SELECT();
        if (sequence_id_13e == 1) {
            replace_secondary(990, 20, 10, 1, 2);
            velocity_x_f4 = params_35c[1];
            byte_194 = 1;
            int_144 = static_cast<short>(selector_random_roll(360));
            ROUND_SCALE(50, 0.01f, 1.0);
            field_37c = random_float(5) + 3.0;
        }
        if (sequence_id_13e == 2) {
            rotation_12c = random_float(360);
            ROUND_SCALE(50, 0.01f, 1.0);
        }
        if (sequence_id_13e == 4) {
            scale_y_120 = scale_x_11c = 0;
            field_378 = 1;
        }
        break;
    case 852:
        SELECT();
        if (sequence_id_13e == 0)
            byte_194 = 1;
        if (sequence_id_13e == 1) {
            rotation_12c = random_float(360);
            ROUND_SCALE(50, 0.01f, 1.0);
        }
        if (sequence_id_13e == 2) {
            rotation_12c = random_float(360);
            ROUND_SCALE(50, 0.01f, 1.0);
        }
        if (sequence_id_13e == 3) {
            ROUND_SCALE(100, 0.01f, 1.0);
            word_36c = selector_random_roll(180) + 60;
            field_378 = random_float(360);
            float const product = random_float(20) * static_cast<double>(0.1f);
            field_37c = product + 1.0;
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                field_37c = field_37c * -1.0;
            alpha_113 = 0;
        }
        if (sequence_id_13e == 4)
            alpha_113 = 0;
        break;
    case 853: {
        float payload[3];
        byte_194 = 1;
        SELECT();
        if (sequence_id_13e >= 0 && sequence_id_13e <= 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_id_13e + 8;
            SPAWN(853, 1, 3);
            params_35c[0] = params_35c[0] + 30.0;
            field_378 = 2;
        }
        if (sequence_id_13e >= 4 && sequence_id_13e <= 7) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        rotation_12c = params_35c[0];
        break;
    }
    case 854:
        SELECT();
        if (sequence_id_13e == 1) {
            float const width = random_float(10) + 10.0;
            int const divisions = selector_random_roll(10) + 5;
            replace_secondary(990, width, divisions, 1, 2);
            velocity_y_f8 = params_35c[1];
            byte_194 = 1;
            int_144 = static_cast<short>(selector_random_roll(360));
            ROUND_SCALE(100, 0.01f, 1.0);
            field_37c = random_float(5) + 3.0;
        }
        if (sequence_id_13e == 2) {
            rotation_12c = random_float(360);
            ROUND_SCALE(50, 0.01f, 1.0);
        }
        if (sequence_id_13e == 3) {
            rotation_12c = random_float(360);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        if (sequence_id_13e == 4) {
            scale_y_120 = scale_x_11c = 0;
            field_37c = field_378 = 1;
        }
        if (sequence_id_13e == 5) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_id_13e == 5) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        break;
    case 855:
        SELECT();
        if (sequence_id_13e == 0)
            byte_194 = 1;
        if (sequence_id_13e == 1) {
            rotation_12c = random_float(360);
            ROUND_SCALE(50, 0.01f, 1.0);
        }
        if (sequence_id_13e == 2) {
            rotation_12c = random_float(360);
            ROUND_SCALE(50, 0.01f, 1.0);
        }
        if (sequence_id_13e == 3) {
            field_378 = random_float(360);
            float const product = random_float(20) * static_cast<double>(0.1f);
            field_37c = product + 1.0;
            field_380 = 200;
            field_384 = random_float(360);
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                field_37c = field_37c * -1.0;
            alpha_113 = 0;
        }
        if (sequence_id_13e == 4)
            alpha_113 = 0;
        if (sequence_id_13e == 5) {
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_id_13e == 6) {
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_id_13e == 7)
            byte_194 = 1;
        if (sequence_id_13e == 9) {
            JITTER();
            MOVE();
            SCALE(15, 0.1f, 1.0);
        }
        break;
    case 856: {
        float payload[3];
        byte_194 = 1;
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e >= 0 && sequence_id_13e <= 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_id_13e + 8;
            SPAWN(856, -1, 3);
        }
        if (sequence_id_13e >= 4 && sequence_id_13e <= 7) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_id_13e == 13)
            velocity_y_f8 = 5;
        break;
    }
    case 857: {
        float payload[3];
        byte_194 = 1;
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e >= 0 && sequence_id_13e <= 3) {
            SCALE(4, 0.1f, 0.8f);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_id_13e + 8;
            SPAWN(816, -1, 3);
        }
        if (sequence_id_13e >= 4 && sequence_id_13e <= 7) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_id_13e == 12) {
            MOVE();
            for (float n = 0; n < 6; n += 1.0) {
                payload[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(20))) + static_cast<double>(params_35c[0]) - 10.0;
                payload[1] = random_float(20) + 10.0;
                payload[2] = 0;
                UNSPAWN(857, -1, 3);
            }
            payload[0] = 0;
            payload[2] = 13;
            UNSPAWN(857, -1, 3);
            payload[1] = 0.5f;
            payload[2] = 15;
            UNSPAWN(857, 1, 3);
        }
        if (sequence_id_13e == 14) {
            scale_y_120 = scale_x_11c = 0.1f;
            word_360 = 1;
            field_378 = 1;
            field_10c = 200;
        }
        break;
    }
    case 858:
        SELECT();
        if (sequence_id_13e == 1) {
            field_380 = 1;
            field_378 = x_ec;
            field_37c = y_f0;
            byte_194 = 1;
            x_ec = lookup_orientation_cosine_quantized_abs(params_35c[0] + word_374 * 4) * params_35c[1] * facing_104 + field_378;
            y_f0 = lookup_orientation_sine_quantized_abs(params_35c[0] + word_374 * 4) * params_35c[1] + field_37c;
        }
        if (sequence_id_13e == 3) {
            velocity_y_f8 = 5;
            rotation_12c = random_float(360);
            SCALE(4, 0.1f, 0.8f);
        }
        break;
    case 859:
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            SCALE(40, 0.01f, 0.8f);
        }
        if (sequence_id_13e == 1) {
            field_378 = random_float(7) * static_cast<double>(0.1f) + static_cast<double>(0.3f);
            MOVE();
            rotation_12c = random_float(360);
            SCALE(25, 0.1f, 0.5);
            alpha_113 = 0;
            MOVE();
        }
        if (sequence_id_13e == 2)
            alpha_113 = 0;
        break;
    case 869: {
        float payload[3];
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 1 || sequence_id_13e == 3)
            scale_y_120 = scale_x_11c = 0.1f;
        if (sequence_id_13e == 2) {
            scale_x_11c = 5.0f;
            scale_y_120 = 0.1f;
            x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0] - owner_398->field_7dc) * params_35c[1] * facing_104 + owner_398->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0] - owner_398->field_7dc) * params_35c[1] * static_cast<double>(0.15f) + owner_398->y_f0;
            if (lookup_orientation_sine_quantized_abs(owner_398->field_7dc - params_35c[0]) > 0.0f)
                layer_358 = -1;
            else
                layer_358 = 1;
            rotation_12c = lookup_orientation_cosine_quantized_abs(owner_398->field_7dc - params_35c[0]) * params_35c[3] - 90.0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 1;
            SPAWN(869, layer_358, 3);
        }
        if (sequence_id_13e == 4) {
            scale_x_11c = 5.0f;
            scale_y_120 = 0.1f;
            x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0] - owner_398->field_7dc) * params_35c[1] * facing_104 + owner_398->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0] - owner_398->field_7dc) * params_35c[1] * static_cast<double>(0.15f) + owner_398->y_f0;
            if (lookup_orientation_sine_quantized_abs(owner_398->field_7dc - params_35c[0]) > 0.0f)
                layer_358 = -1;
            else
                layer_358 = 1;
            rotation_12c = lookup_orientation_cosine_quantized_abs(owner_398->field_7dc - params_35c[0]) * params_35c[3] - 90.0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            SPAWN(869, layer_358, 3);
        }
        if (sequence_id_13e == 6 || sequence_id_13e == 9) {
            scale_y_120 = scale_x_11c = 0.75f;
            byte_194 = 1;
            payload[0] = params_35c[0];
            payload[1] = 0;
            payload[2] = sequence_id_13e + 1;
            SPAWN(869, -1, 3);
        }
        break;
    }
    case 900:
        field_378 = owner_398->x_ec + facing_104 * 50;
        field_37c = owner_398->y_f0 + 170.0;
        field_380 = 1;
        SELECT();
        if (sequence_id_13e == 0)
            alpha_113 = 0;
        if (sequence_id_13e == 3)
            velocity_y_f8 = 5;
        if (sequence_id_13e == 4)
            alpha_113 = 0;
        if (sequence_id_13e == 5)
            rotation_12c = random_float(360);
        break;
    case 901:
        byte_194 = 1;
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 3)
            velocity_y_f8 = 5;
        if (sequence_id_13e == 5)
            rotation_12c = random_float(360);
        break;
    case 902: {
        float payload[3];
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e >= 0 && sequence_id_13e <= 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_id_13e + 8;
            byte_194 = 1;
            SPAWN(902, -1, 3);
        }
        if (sequence_id_13e >= 4 && sequence_id_13e <= 7) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        break;
    }
    case 920:
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            field_378 = x_ec;
            field_37c = y_f0;
            x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] * facing_104 + field_378;
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * params_35c[1] + field_37c;
            alpha_113 = 0;
        }
        break;
    case 922:
        SELECT();
        if (sequence_id_13e == 0) {
            scale_y_120 = scale_x_11c = 0.05f;
            field_108 = 0;
            field_10c = 100;
            field_37c = field_378 = 1;
        }
        if (sequence_id_13e == 1) {
            field_378 = 0.4f;
            field_108 = 0;
            field_10c = 100;
        }
        if (sequence_id_13e == 3) {
            SCALE(15, 0.1f, 0.5);
        }
        if (sequence_id_13e == 4) {
            field_378 = 0.6f;
            rotation_12c = random_float(360);
        }
        break;
    case 980:
        continue_action_980();
        break;
    case 998:
        rotation_12c = 0;
        field_128 = 60;
        break;
    default:
        continue_default_action();
        break;
    }
}

#undef JITTER
#undef ROUND_SCALE
#undef SCALE
#undef UNSPAWN
#undef SPAWN
#undef MOVE
#undef SELECT

} // namespace th123
