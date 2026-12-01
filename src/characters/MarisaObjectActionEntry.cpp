// JP1.10a 0x004E3F60: MarisaObject primary slot +0x3C action entry initializer.
#include "characters/MarisaObjectActionEntry.hpp"

namespace th123 {

#define SELECT() select_sequence(static_cast<int>(params_35c[2]))
#define FRAME() select_frame(static_cast<int>(params_35c[3]))
#define MOVE() motion_004.set_components(params_35c[0], params_35c[1])
#define SPAWN(a, l, c) spawn_parented(a, x_ec, y_f0, facing_104, l, reinterpret_cast<const unsigned *>(payload), c)
#define UNSPAWN(a, l, c) spawn_unparented(a, x_ec, y_f0, facing_104, l, reinterpret_cast<const unsigned *>(payload), c)

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

__forceinline static float modulo_float(unsigned n) {
    return static_cast<float>(mt19937_next_u32() % n);
}

void MarisaObjectEntryView::initialize_action_entry() {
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
        scale_y_120 = scale_x_11c = 2;
        byte_194 = 1;
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            if (params_35c[3] != 0.0f)
                replace_secondary(989, 15, 5, 1, 2);
        }
        if (sequence_id_13e > 1 && sequence_id_13e < 6)
            scale_y_120 = scale_x_11c = 1;
        if (sequence_id_13e == 7) {
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(200) * static_cast<double>(0.01f) + 2.0);
            rotation_12c = random_float(360);
            float const magnitude = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 10.0);
            params_35c[1] = magnitude;
        }
        break;
    case 801:
        byte_194 = 1;
        SELECT();
        if (sequence_id_13e == 0)
            replace_secondary(989, 20, 6, 2, 2);
        if (sequence_id_13e == 1)
            replace_secondary(989, 20, 6, 2, 2);
        if (sequence_id_13e == 2) {
            unsigned const roll = selector_random_roll(80);
            rotation_12c = static_cast<float>(static_cast<float>(roll) + params_35c[0] - 40.0);
        }
        if (sequence_id_13e == 3)
            byte_194 = 3;
        if (sequence_id_13e == 4)
            byte_194 = 5;
        if (sequence_id_13e == 5) {
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(200) * static_cast<double>(0.01f) + 2.0);
            rotation_12c = random_float(360);
            float const magnitude = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 10.0);
            params_35c[1] = magnitude;
            unsigned const heading = selector_random_roll(360);
            params_35c[0] = static_cast<float>(heading);
        }
        break;
    case 802:
        byte_194 = 1;
        SELECT();
        if (sequence_id_13e == 0) {
            velocity_x_f4 = static_cast<float>(params_35c[1] * 6.0 + 6.0);
            velocity_y_f8 = static_cast<float>(params_35c[1] * 6.0 + 12.5);
        }
        if (sequence_id_13e == 2) {
            field_378 = static_cast<float>(random_float(10) - 5.0);
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(200) * static_cast<double>(0.01f) + 1.0);
            rotation_12c = random_float(360);
            float const magnitude = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 15.0);
            params_35c[1] = magnitude;
            unsigned const heading = selector_random_roll(360);
            params_35c[0] = static_cast<float>(heading);
        }
        if (sequence_id_13e == 3) {
            field_378 = static_cast<float>(random_float(10) - 5.0);
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(200) * static_cast<double>(0.01f) + 1.0);
            rotation_12c = random_float(360);
            float const magnitude = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 15.0);
            params_35c[1] = magnitude;
            unsigned const heading = selector_random_roll(360);
            params_35c[0] = static_cast<float>(heading);
        }
        break;
    case 803: {
        float payload[3];
        byte_194 = 10;
        SELECT();
        if (sequence_id_13e <= 2)
            field_108 = -40;
        if (sequence_id_13e == 4) {
            setup_hitbox_bounds(0, 0, 0, 256);
            scale_x_11c = 1;
            byte_194 = 10;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            SPAWN(803, 1, 3);
            payload[2] = 5;
            SPAWN(803, 1, 3);
            setup_hitbox_bounds(0, 0, 0, 256);
            field_380 = 35;
        }
        break;
    }
    case 804:
        byte_194 = 1;
        break;
    case 809:
        scale_x_11c = params_35c[1];
        scale_y_120 = params_35c[1];
        color_a_113 = 128;
        SELECT();
        rotation_12c = params_35c[0];
        break;
    case 810:
        rotation_12c = random_float(360);
        SELECT();
        scale_y_120 = scale_x_11c = static_cast<float>(random_float(50) * static_cast<double>(0.01f) + 0.5);
        break;
    case 811: {
        float payload[4];
        byte_18c = 4;
        SELECT();
        if (sequence_id_13e == 0) {
            field_378 = 5;
            byte_194 = 1;
            for (int n = 0; n < 16; ++n) {
                payload[0] = static_cast<float>(80.0 - random_float(160));
                payload[1] = static_cast<float>(random_float(250) * static_cast<double>(0.1f) + 10.0);
                payload[2] = 3;
                payload[3] = random_float(45);
                UNSPAWN(811, 1, 4);
            }
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            payload[3] = 0;
            UNSPAWN(811, 1, 4);
            MOVE();
            rotation_12c = params_35c[0];
        }
        if (sequence_id_13e == 2)
            field_378 = 1;
        if (sequence_id_13e == 3) {
            rotation_12c = random_float(360);
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(100) * static_cast<double>(0.04f) + 1.0);
            field_378 = static_cast<float>(random_float(20) - 10.0);
            field_37c = static_cast<float>(random_float(20) + 5.0);
        }
        if (sequence_id_13e == 4)
            field_378 = 1;
        if (sequence_id_13e == 5) {
            scale_y_120 = scale_x_11c = static_cast<float>(modulo_float(100) * static_cast<double>(0.01f) + 1.0);
            rotation_12c = modulo_float(360);
        }
        break;
    }
    case 812:
        byte_18c = 8;
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 2)
            byte_194 = 4;
        if (sequence_id_13e == 3) {
            rotation_12c = random_float(360);
            field_378 = static_cast<float>(random_float(11) - 5.0);
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 0.5);
        }
        if (sequence_id_13e == 4 || sequence_id_13e == 6) {
            byte_194 = 4;
            rotation_12c = params_35c[0];
        }
        break;
    case 817:
        byte_18c = 9;
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 0)
            MOVE();
        if (sequence_id_13e == 1 || sequence_id_13e == 6)
            byte_194 = 6;
        if (sequence_id_13e == 5) {
            scale_y_120 = scale_x_11c = static_cast<float>(modulo_float(100) * static_cast<double>(0.01f) + 1.0);
            rotation_12c = modulo_float(360);
        }
        break;
    case 820: {
        float payload[3];
        byte_18c = 2;
        byte_194 = 1;
        SELECT();
        if (sequence_id_13e == 0) {
            velocity_x_f4 = static_cast<float>(params_35c[1] * 6.0 + 3.0);
            velocity_y_f8 = static_cast<float>(params_35c[1] * 6.0 + 6.0);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            SPAWN(820, -1, 3);
            field_138 = -6.0f;
            byte_135 = 1;
        }
        if (sequence_id_13e == 1) {
            velocity_y_f8 = -25;
            velocity_x_f4 = 5;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            SPAWN(820, -1, 3);
            field_138 = -6.0f;
            byte_135 = 1;
        }
        if (sequence_id_13e == 5) {
            scale_y_120 = scale_x_11c = static_cast<float>(modulo_float(100) * static_cast<double>(0.01f) + 1.0);
            rotation_12c = modulo_float(360);
        }
        if (sequence_id_13e == 11) {
            field_124 = 80;
            color_a_113 = 0;
        }
        break;
    }
    case 821: {
        float payload[1];
        byte_18c = 6;
        byte_194 = 1;
        select_sequence(static_cast<int>(params_35c[0]));
        if (sequence_id_13e <= 2) {
            velocity_x_f4 = 6;
            velocity_y_f8 = 4.5f;
            velocity_x_f4 = params_35c[1];
            velocity_y_f8 = params_35c[2];
            byte_135 = 1;
            field_138 = -6.0f;
        }
        if (sequence_id_13e == 5) {
            velocity_y_f8 = params_35c[1];
            payload[0] = 7;
            UNSPAWN(821, 1, 1);
            payload[0] = 8;
            UNSPAWN(821, -1, 1);
        }
        if (sequence_id_13e == 6)
            velocity_y_f8 = 0;
        break;
    }
    case 822:
        byte_18c = 10;
        SELECT();
        if (sequence_id_13e == 0) {
            velocity_x_f4 = params_35c[0];
            velocity_y_f8 = params_35c[1];
            byte_135 = 1;
            field_138 = -6.0f;
        }
        if (sequence_id_13e == 1)
            byte_194 = 1;
        if (sequence_id_13e == 2) {
            scale_y_120 = scale_x_11c = static_cast<float>(modulo_float(100) * static_cast<double>(0.01f) + 1.0);
            rotation_12c = modulo_float(360);
        }
        break;
    case 825:
        byte_18c = 3;
        byte_194 = 1;
        SELECT();
        if (sequence_id_13e <= 3)
            replace_secondary(sequence_id_13e + 991, 20, 6, 2, 2);
        word_36c = 0;
        break;
    case 826: {
        float payload[3];
        byte_18c = 7;
        byte_194 = 10;
        SELECT();
        if (sequence_id_13e == 0) {
            field_108 = -60;
            field_10c = 0;
            scale_y_120 = 1.2f;
        }
        if (sequence_id_13e == 6) {
            field_108 = -60;
            field_10c = 0;
            scale_y_120 = 1.8f;
        }
        if (sequence_id_13e == 10) {
            setup_hitbox_bounds(0, 0, 0, 256);
            scale_x_11c = 1;
            scale_y_120 = params_35c[0];
            byte_194 = 10;
            payload[0] = params_35c[0];
            payload[1] = 0;
            payload[2] = 9;
            SPAWN(826, 1, 3);
            payload[2] = 11;
            SPAWN(826, 1, 3);
            setup_hitbox_bounds(0, 0, 0, 256);
        }
        if (sequence_id_13e == 9 || sequence_id_13e == 11)
            scale_y_120 = scale_x_11c = params_35c[0];
        break;
    }
    case 827:
        field_37c = 255;
        byte_18c = 11;
        SELECT();
        field_190 = 0;
        if (sequence_id_13e == 1) {
            scale_x_11c = 0;
            scale_y_120 = 0;
        }
        if (sequence_id_13e == 5) {
            float product = static_cast<float>(random_float(150) * static_cast<double>(0.01f));
            scale_y_120 = scale_x_11c = static_cast<float>(product + 1.0);
        }
        if (sequence_id_13e == 7) {
            field_378 = 20;
            word_36e = (owner_398->skill_6af + 1) * 10;
            MOVE();
        }
        break;
    case 848:
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 2) {
            rotation_12c = params_35c[0];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        break;
    case 849:
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 2)
            scale_y_120 = scale_x_11c = 2;
        if (sequence_id_13e == 3 || sequence_id_13e == 4 || sequence_id_13e == 5) {
            byte_18c = 5;
            byte_194 = 5;
        }
        break;
    case 850:
        byte_194 = 1;
        scale_x_11c = 3;
        scale_y_120 = 1.5f;
        SELECT();
        if (sequence_id_13e == 2)
            scale_y_120 = scale_x_11c = 2;
        break;
    case 851:
        scale_x_11c = 10;
        scale_y_120 = 0;
        SELECT();
        if (sequence_id_13e == 2)
            scale_y_120 = scale_x_11c = 2;
        break;
    case 852:
        scale_x_11c = 4;
        scale_y_120 = 0;
        rotation_12c = -30;
        SELECT();
        if (sequence_id_13e == 2)
            scale_y_120 = scale_x_11c = 3;
        if (sequence_id_13e == 5) {
            scale_x_11c = 1;
            scale_y_120 = 1;
            field_124 = static_cast<float>(modulo_float(20) - 50.0);
            field_128 = static_cast<float>(modulo_float(20) + 50.0);
            rotation_12c = modulo_float(360);
        }
        break;
    case 853:
        scale_x_11c = 4;
        scale_y_120 = 0;
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 4) {
            replace_auxiliary(995);
            aux_154->field_f8 = 22;
            aux_154->field_fc = 22;
            aux_154->field_e8 = 640;
            aux_154->field_ec = 0;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        if (sequence_id_13e == 2)
            scale_y_120 = scale_x_11c = 3;
        if (sequence_id_13e == 5) {
            scale_x_11c = 1;
            scale_y_120 = 1;
            field_124 = facing_104 * params_35c[0];
            field_128 = static_cast<float>(modulo_float(20) + 50.0);
            rotation_12c = modulo_float(360);
        }
        if (sequence_id_13e == 10) {
            word_360 = 1;
            field_378 = 1;
            scale_x_11c = 0;
            scale_y_120 = 0;
            field_124 = 75;
        }
        if (sequence_id_13e == 11) {
            word_360 = 1;
            scale_y_120 = scale_x_11c = params_35c[1];
            field_124 = 75;
        }
        break;
    case 854: {
        float payload[3];
        SELECT();
        if (sequence_id_13e <= 4) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            spawn_parented(854, x_ec + facing_104 * 50, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
            payload[2] = 9;
            spawn_parented(854, x_ec + facing_104 * 50, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
            field_378 = 10;
            field_37c = 7.5f;
        }
        if (sequence_id_13e == 5) {
            field_124 = static_cast<float>(random_float(100) - 50.0);
            field_128 = static_cast<float>(random_float(100) - 50.0);
        }
        if (sequence_id_13e == 7) {
            setup_hitbox_bounds(0, 0, 0, 256);
            scale_x_11c = 1;
            byte_194 = 1;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(854, 1, 3);
            payload[2] = 8;
            SPAWN(854, 1, 3);
            field_380 = 15;
        }
        if (sequence_id_13e == 9) {
            setup_hitbox_bounds(0, 0, 0, 256);
            scale_x_11c = 1;
            scale_y_120 = 0.2f;
            field_380 = 15;
        }
        break;
    }
    case 855:
        rotation_12c = params_35c[0];
        SELECT();
        break;
    case 856:
        SELECT();
        if (sequence_id_13e == 6) {
            field_190 = 0;
            byte_194 = 1;
        }
        break;
    case 857:
        word_360 = 1;
        SELECT();
        if (sequence_id_13e == 4) {
            byte_194 = 1;
            field_190 = 0;
        }
        if (sequence_id_13e == 5)
            rotation_12c = modulo_float(360);
        break;
    case 858: {
        float payload[4];
        if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
            field_378 = 8;
        else
            field_378 = -8;
        SELECT();
        FRAME();
        if (sequence_id_13e < 4 && frame_id_140 == 0) {
            rotation_12c = random_float(360);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            payload[3] = sequence_id_13e;
            byte_194 = 1;
            field_190 = 0;
            owner_398->spawn_owned(858, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 4);
        }
        if (sequence_id_13e < 4 && frame_id_140 == 1)
            rotation_12c = params_35c[0];
        break;
    }
    case 859: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 1)
            byte_194 = 1;
        if (sequence_id_13e == 2) {
            scale_y_120 = scale_x_11c = static_cast<float>(modulo_float(100) * static_cast<double>(0.01f) + 1.0);
            rotation_12c = modulo_float(360);
        }
        if (sequence_id_13e == 5) {
            MOVE();
            rotation_12c = params_35c[0];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            byte_194 = 1;
            UNSPAWN(859, 1, 3);
            scale_y_120 = scale_x_11c = 1.5f;
        }
        if (sequence_id_13e == 8) {
            field_37c = static_cast<float>(random_float(9) - 4.0);
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(50) * static_cast<double>(0.01f) + 0.75);
            rotation_12c = random_float(360);
        }
        if (sequence_id_13e == 9) {
            field_37c = static_cast<float>(random_float(9) - 4.0);
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(50) * static_cast<double>(0.01f) + 0.25);
            rotation_12c = random_float(360);
        }
        break;
    }
    case 861: {
        float payload[4];
        SELECT();
        FRAME();
        if (sequence_id_13e == 0) {
            field_378 = 5;
            byte_194 = 6;
            payload[0] = params_35c[0];
            payload[1] = 0;
            payload[2] = 3;
            payload[3] = 0;
            UNSPAWN(861, 1, 4);
            payload[2] = 4;
            payload[3] = 0;
            SPAWN(861, 1, 4);
        }
        if (sequence_id_13e == 1)
            rotation_12c = params_35c[0];
        if (sequence_id_13e == 2) {
            rotation_12c = random_float(360);
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(100) * static_cast<double>(0.01f) + 0.5);
            unsigned const heading = selector_random_roll(360);
            params_35c[0] = static_cast<float>(heading);
            unsigned const magnitude = selector_random_roll(30) + 10;
            params_35c[1] = static_cast<float>(magnitude);
            field_378 = static_cast<float>(random_float(20) - 10.0);
            field_37c = static_cast<float>(random_float(20) + 5.0);
        }
        if (sequence_id_13e == 3)
            rotation_12c = params_35c[0];
        if (sequence_id_13e == 4)
            field_378 = 5;
        break;
    }
    case 862: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            rotation_12c = random_float(360);
            field_378 = static_cast<float>(random_float(20) * static_cast<double>(0.1f) + 4.0);
            velocity_x_f4 = params_35c[0];
            velocity_y_f8 = params_35c[1];
            byte_135 = 1;
            field_138 = -6.0f;
        }
        if (sequence_id_13e == 1) {
            rotation_12c = params_35c[0];
            byte_194 = 1;
            for (float n = 0; n < 8; n += 1.0) {
                payload[0] = random_float(20) + n * 45.0;
                payload[1] = random_float(5) + 20.0;
                payload[2] = 4;
                UNSPAWN(862, 1 - 2 * (lookup_orientation_sine_quantized_abs(-payload[0]) > 0.0f), 3);
            }
            payload[1] = 0.75f;
            payload[2] = 3;
            UNSPAWN(862, -1, 3);
        }
        if (sequence_id_13e == 3)
            field_124 = 80;
        if (sequence_id_13e == 4) {
            scale_y_120 = scale_x_11c = static_cast<float>(modulo_float(100) * static_cast<double>(0.01f) + 1.0);
            rotation_12c = modulo_float(360);
            field_37c = static_cast<float>(random_float(10) - 5.0);
        }
        break;
    }
    case 864:
        SELECT();
        if (sequence_id_13e == 0) {
            velocity_x_f4 = params_35c[0];
            velocity_y_f8 = params_35c[1];
            byte_135 = 1;
            field_138 = -6.0f;
        }
        if (sequence_id_13e == 1)
            byte_194 = 1;
        if (sequence_id_13e == 2) {
            scale_y_120 = scale_x_11c = static_cast<float>(modulo_float(100) * static_cast<double>(0.01f) + 1.0);
            rotation_12c = modulo_float(360);
        }
        break;
    case 865:
        SELECT();
        if (sequence_id_13e == 8) {
            rotation_12c = params_35c[0];
            byte_194 = 1;
        }
        if (sequence_id_13e == 19) {
            scale_x_11c = 2;
            byte_194 = 1;
            if (related_39c)
                rotation_12c = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(-related_39c->params_35c[0] - owner_398->field_898)) * -4.0);
            scale_y_120 = 0.1f;
        }
        if (sequence_id_13e == 24) {
            rotation_12c = random_float(360);
            scale_y_120 = scale_x_11c = static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(10))) * static_cast<double>(0.1f) + scale_x_11c);
        }
        break;
    case 869: {
        float payload[4];
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 1 || sequence_id_13e == 3 || sequence_id_13e == 5)
            scale_x_11c = 10;
        if (sequence_id_13e == 2)
            scale_x_11c = 10;
        if (sequence_id_13e == 4)
            scale_x_11c = 6;
        if (sequence_id_13e == 6)
            scale_x_11c = 4;
        if (sequence_id_13e == 10) {
            scale_x_11c = 10;
            scale_y_120 = 0;
        }
        if (sequence_id_13e == 11) {
            payload[0] = params_35c[0];
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(869, 1, 3);
            payload[1] = 5;
            payload[2] = 9;
            payload[3] = 0.2f;
            SPAWN(869, 1, 4);
            payload[1] = 15;
            payload[3] = 0.4f;
            SPAWN(869, 1, 4);
        }
        if (sequence_id_13e == 12)
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(5) * static_cast<double>(0.1f) + 0.5);
        break;
    }
    case 900: {
        float payload[3];
        SELECT();
        if (sequence_id_13e <= 3) {
            rotation_12c = random_float(360);
            byte_194 = 1;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            UNSPAWN(900, 1, 3);
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(30) * static_cast<double>(0.01f) + static_cast<double>(0.8f));
            field_380 = static_cast<float>(random_float(5) + 2.0);
        }
        if (sequence_id_13e == 12) {
            switch (g_match_identifier) {
            case 3: word_36e = 240; break;
            case 2: word_36e = 180; break;
            case 0: case 1: word_36e = 120; break;
            }
        }
        if (sequence_id_13e == 13) {
            byte_194 = 0;
            scale_y_120 = scale_x_11c = 0.1f;
        }
        if (sequence_id_13e >= 14 && sequence_id_13e <= 17) {
            rotation_12c = random_float(360);
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(50) * static_cast<double>(0.01f) + 0.75);
        }
        if (sequence_id_13e == 18)
            byte_194 = 1;
        break;
    }
    case 910:
        SELECT();
        if (sequence_id_13e == 0) {
            rotation_12c = params_35c[0];
            byte_194 = 1;
            replace_secondary(993, 40, 60, 1, 2);
            MOVE();
        }
        if (sequence_id_13e == 1) {
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(50) * static_cast<double>(0.01f) + 0.5);
            rotation_12c = random_float(360);
            field_37c = static_cast<float>(random_float(10) - 5.0);
        }
        if (sequence_id_13e == 2) {
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(75) * static_cast<double>(0.01f) + 1.0);
            rotation_12c = random_float(360);
            field_37c = static_cast<float>(random_float(10) - 5.0);
        }
        if (sequence_id_13e >= 5 && sequence_id_13e <= 7)
            byte_194 = 1;
        break;
    case 920: {
        float payload[4];
        SELECT();
        if (sequence_id_13e == 0) {
            field_108 = -60;
            field_10c = 0;
            scale_y_120 = 1.2f;
        }
        if (sequence_id_13e == 1) {
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(75) * static_cast<double>(0.01f) + 0.75);
            rotation_12c = random_float(360);
        }
        if (sequence_id_13e == 2) {
            byte_194 = 1;
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(75) * static_cast<double>(0.01f) + 0.75);
            rotation_12c = random_float(360);
        }
        if (sequence_id_13e == 6)
            color_a_113 = 0;
        if (sequence_id_13e == 10) {
            setup_hitbox_bounds(0, 0, 0, 256);
            scale_x_11c = 1;
            scale_y_120 = params_35c[3];
            byte_194 = 99;
            payload[0] = params_35c[0];
            payload[1] = 0;
            payload[2] = 9;
            payload[3] = params_35c[3];
            SPAWN(920, 1, 4);
            payload[2] = 11;
            SPAWN(920, 1, 4);
            setup_hitbox_bounds(0, 0, 0, 256);
        }
        if (sequence_id_13e == 9 || sequence_id_13e == 11)
            scale_y_120 = scale_x_11c = params_35c[3];
        if (sequence_id_13e == 12) {
            replace_auxiliary(995);
            aux_154->field_f8 = 25;
            aux_154->field_fc = 10;
            aux_154->field_e8 = 640;
            aux_154->field_ec = 0;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            rotation_12c = params_35c[0];
            setup_hitbox_bounds(0, 0, 0, 256);
            scale_x_11c = 1;
            scale_y_120 = params_35c[3];
            byte_194 = 99;
            payload[0] = params_35c[0];
            payload[1] = 0;
            payload[2] = 9;
            payload[3] = params_35c[3];
            SPAWN(920, 1, 4);
            payload[2] = 11;
            SPAWN(920, 1, 4);
            setup_hitbox_bounds(0, 0, 0, 256);
        }
        break;
    }
    case 921:
        rotation_12c = random_float(360);
        SELECT();
        byte_194 = 1;
        MOVE();
        scale_y_120 = scale_x_11c = static_cast<float>(random_float(50) * static_cast<double>(0.01f) + 0.75);
        break;
    case 970:
        SELECT();
        if (sequence_id_13e <= 7) {
            rotation_12c = random_float(360);
            field_378 = static_cast<float>(random_float(12) - 6.0);
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 0.5);
            field_37c = facing_104 * owner_398->frame_data_158->offset_x_98 + owner_398->x_ec;
            field_380 = owner_398->y_f0 - owner_398->frame_data_158->offset_y_9c;
        }
        break;
    case 980:
        continue_action_980();
        break;
    case 990:
        byte_134 = 0;
        break;
    case 998:
        rotation_12c = 0;
        field_128 = 60;
        break;
    case 999:
        SELECT();
        if (sequence_id_13e == 4) {
            velocity_x_f4 = params_35c[0];
            velocity_y_f8 = params_35c[1];
        }
        break;
    default:
        continue_default_action();
        break;
    }
}

#undef UNSPAWN
#undef SPAWN
#undef MOVE
#undef FRAME
#undef SELECT

} // namespace th123
