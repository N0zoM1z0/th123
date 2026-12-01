#include "characters/TenshiObjectActionEntry.hpp"

namespace th123 {

#define SELECT() select_sequence(static_cast<int>(params_35c[2]))
#define MOVE() motion_004.set_components(params_35c[0], params_35c[1])
#define SPAWN(a, x, y, l) spawn_parented(a, x, y, static_cast<unsigned char>(facing_104), l, reinterpret_cast<const unsigned *>(payload), 3)
#define UNSPAWN(a, l) spawn_unparented(a, x_ec, y_f0, static_cast<unsigned char>(facing_104), l, reinterpret_cast<const unsigned *>(payload), 3)

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

void TenshiObjectEntryView::initialize_action_entry() {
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
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            byte_194 = 1;
            UNSPAWN(800, 1);
            payload[2] = 3;
            UNSPAWN(800, 1);
        }
        if (sequence_id_13e == 3)
            field_128 = 60;
        if (sequence_id_13e == 4) {
            byte_194 = 6;
            if (params_35c[3] != 0.0f)
                byte_194 = 8;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            UNSPAWN(800, 1);
            payload[2] = 3;
            UNSPAWN(800, 1);
        }
        if (sequence_id_13e == 6) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            byte_194 = 1;
            UNSPAWN(800, 1);
            payload[2] = 3;
            UNSPAWN(800, 1);
        }
        if (sequence_id_13e == 7 || sequence_id_13e == 8) {
            rotation_12c = random_float(360);
            MOVE();
        }
        break;
    }
    case 801:
        SELECT();
        if (sequence_id_13e == 0) {
            MOVE();
            double const heading = params_35c[0];
            byte_194 = 1;
            rotation_12c = heading;
            scale_y_120 = 0.1f;
        }
        if (sequence_id_13e == 3) {
            float scale = random_float(10) * static_cast<double>(0.1f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.5);
        }
        if (sequence_id_13e == 4) {
            field_378 = x_ec - owner_398->x_ec;
            field_37c = y_f0 - owner_398->y_f0;
            word_374 = static_cast<unsigned>(selector_random_roll(100)) <= 50;
        }
        break;
    case 810:
        byte_18c = 0;
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 1) {
            float scale = random_float(50) * static_cast<double>(0.01f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.5);
            replace_auxiliary(990);
            aux_154->scale_x_f8 = 10;
            aux_154->scale_y_fc = 10;
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = stage_height();
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            MOVE();
        }
        if (sequence_id_13e == 2 || sequence_id_13e == 3 || sequence_id_13e == 4) {
            float scale = random_float(20) * static_cast<double>(0.01f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.75);
            MOVE();
            field_37c = random_float(20) - 10.0;
        }
        if (sequence_id_13e == 5) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        if (sequence_id_13e == 6)
            byte_194 = 1;
        break;
    case 811:
        byte_18c = 4;
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 2 || sequence_id_13e == 3 || sequence_id_13e == 4) {
            float scale = random_float(20) * static_cast<double>(0.01f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.75);
            MOVE();
            field_37c = random_float(20) - 10.0;
        }
        if (sequence_id_13e == 5) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        if (sequence_id_13e == 6)
            byte_194 = 1;
        break;
    case 812:
        byte_18c = 8;
        SELECT();
        if (sequence_id_13e == 0) {
            byte_194 = 3;
            if (owner_398->byte_6ac >= 2)
                byte_194 = 4;
            if (owner_398->byte_6ac >= 4)
                byte_194 = 5;
        }
        if (sequence_id_13e == 1) {
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(50) * static_cast<double>(0.01f) + 0.75);
            rotation_12c = random_float(360);
        }
        if (sequence_id_13e == 2)
            rotation_12c = params_35c[0];
        break;
    case 815:
        byte_18c = 1;
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 8) {
            MOVE();
            byte_194 = 1;
            word_184 = (owner_398->byte_6a5 + 1) * 400;
            replace_auxiliary(990);
            aux_154->scale_x_f8 = 10;
            aux_154->scale_y_fc = 10;
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = stage_height();
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        if (sequence_id_13e == 2 || sequence_id_13e == 3 || sequence_id_13e == 1) {
            rotation_12c = params_35c[0];
            float scale = random_float(20) * static_cast<double>(0.01f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.75);
            MOVE();
            field_37c = random_float(20) - 10.0;
        }
        if (sequence_id_13e == 4) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        break;
    case 816:
        byte_18c = 5;
        SELECT();
        if (sequence_id_13e == 0) {
            alpha_113 = 0;
            field_378 = 0.25f;
            byte_194 = 1;
            field_37c = 100;
        }
        if (sequence_id_13e == 3 || sequence_id_13e == 4) {
            float scale = random_float(20) * static_cast<double>(0.01f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.75);
            MOVE();
            field_37c = random_float(20) - 10.0;
        }
        break;
    case 817: {
        float payload[3];
        rotation_12c = params_35c[0];
        byte_18c = 9;
        SELECT();
        if (sequence_id_13e == 1) {
            rotation_12c = 90.0f;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            byte_194 = 0;
            UNSPAWN(817, 1);
            payload[2] = 3;
            UNSPAWN(817, 1);
            replace_auxiliary(990);
            aux_154->scale_x_f8 = 10;
            aux_154->scale_y_fc = 10;
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = stage_height();
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        if (sequence_id_13e == 3)
            field_124 = 60.0f;
        if (sequence_id_13e == 4) {
            byte_194 = 6;
            if (params_35c[3] != 0.0f)
                byte_194 = 8;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            UNSPAWN(817, 1);
            payload[2] = 3;
            UNSPAWN(817, 1);
        }
        if (sequence_id_13e == 6)
            alpha_113 = 0;
        if (sequence_id_13e == 7 || sequence_id_13e == 8) {
            rotation_12c = random_float(360);
            MOVE();
        }
        if (sequence_id_13e == 10) {
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(50) * static_cast<double>(0.01f) + 0.75);
            rotation_12c = random_float(360);
        }
        if (sequence_id_13e == 11 || sequence_id_13e == 12)
            byte_194 = 1;
        break;
    }
    case 820: {
        float payload[3];
        byte_18c = 2;
        SELECT();
        if (sequence_id_13e == 1) {
            field_384 = 1;
            scale_x_11c = 32;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 0;
            SPAWN(820, x_ec, y_f0, layer_358);
            rotation_12c = params_35c[0];
            scale_y_120 = 0;
            if (parent_39c) {
                byte_194 = 1;
                field_378 = x_ec - parent_39c->x_ec;
                field_37c = y_f0 - parent_39c->y_f0;
            }
        }
        if (sequence_id_13e == 2) {
            scale_y_120 = 0;
            rotation_12c = params_35c[0];
            if (parent_39c) {
                byte_194 = 1;
                field_378 = x_ec - parent_39c->x_ec;
                field_37c = y_f0 - parent_39c->y_f0;
            }
        }
        if (sequence_id_13e == 3) {
            field_378 = x_ec - owner_398->x_ec;
            field_37c = y_f0 - owner_398->y_f0;
            field_380 = 5;
        }
        if (sequence_id_13e == 5) {
            scale_x_11c = 32;
            field_384 = 2;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            SPAWN(820, x_ec, y_f0, layer_358);
            rotation_12c = params_35c[0];
            scale_y_120 = 0;
            if (parent_39c) {
                byte_194 = 1;
                field_378 = x_ec - parent_39c->x_ec;
                field_37c = y_f0 - parent_39c->y_f0;
            }
        }
        break;
    }
    case 821:
        byte_18c = 6;
        SELECT();
        if (sequence_id_13e == 1 || sequence_id_13e == 9) {
            byte_194 = 1;
            field_37c = 15;
            alpha_113 = 0;
            field_378 = params_35c[3];
        }
        if (sequence_id_13e == 4 || sequence_id_13e == 5 || sequence_id_13e == 6) {
            float scale = random_float(20) * static_cast<double>(0.01f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.75);
            MOVE();
            field_37c = random_float(20) - 10.0;
        }
        if (sequence_id_13e == 7 || sequence_id_13e == 12)
            byte_194 = 1;
        if (sequence_id_13e == 8)
            rotation_12c = params_35c[0];
        break;
    case 822:
        byte_18c = 10;
        SELECT();
        if (sequence_id_13e == 0)
            byte_194 = 1;
        if (sequence_id_13e == 1)
            byte_194 = 1;
        if (sequence_id_13e == 4)
            byte_194 = 1;
        if (sequence_id_13e == 5)
            byte_194 = 1;
        if (sequence_id_13e == 9)
            byte_194 = 1;
        if (sequence_id_13e == 10)
            byte_194 = 1;
        if (sequence_id_13e == 11)
            byte_194 = 1;
        if (sequence_id_13e == 12 || sequence_id_13e == 13)
            byte_194 = 3;
        break;
    case 825:
        byte_18c = 3;
        SELECT();
        if (sequence_id_13e == 0) {
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(50) * static_cast<double>(0.01f) + 0.5);
            rotation_12c = random_float(360);
        }
        break;
    case 827:
        byte_18c = 11;
        SELECT();
        if (sequence_id_13e == 0) {
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(50) * static_cast<double>(0.01f) + 0.75);
            rotation_12c = random_float(360);
        }
        break;
    case 848:
        SELECT();
        if (sequence_id_13e == 0)
            field_378 = params_35c[0];
        if (sequence_id_13e == 1) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        if (sequence_id_13e == 2) {
            scale_x_11c = 0;
            scale_y_120 = 0;
            field_378 = 1;
        }
        if (sequence_id_13e == 3) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        break;
    case 850:
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 1) {
            float scale = random_float(25) * static_cast<double>(0.01f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 1.0);
            replace_auxiliary(990);
            aux_154->scale_x_f8 = 10;
            aux_154->scale_y_fc = 10;
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = stage_height();
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            MOVE();
        }
        if (sequence_id_13e == 2 || sequence_id_13e == 3 || sequence_id_13e == 4) {
            float scale = random_float(20) * static_cast<double>(0.01f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.75);
            MOVE();
            field_37c = random_float(20) - 10.0;
        }
        if (sequence_id_13e == 5) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        if (sequence_id_13e == 6)
            byte_194 = 1;
        break;
    case 851:
        SELECT();
        if (sequence_id_13e == 0)
            scale_y_120 = scale_x_11c = static_cast<float>(params_35c[1] + 1.0);
        if (sequence_id_13e == 5)
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 0.5);
        break;
    case 852:
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 1) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        if (sequence_id_13e == 2) {
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 1.0);
            rotation_12c = random_float(360);
            field_378 = random_float(10) - 5.0;
        }
        break;
    case 853:
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 2 || sequence_id_13e == 3 || sequence_id_13e == 4) {
            float scale = random_float(20) * static_cast<double>(0.01f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.75);
            MOVE();
            field_37c = random_float(20) - 10.0;
        }
        if (sequence_id_13e == 5) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        if (sequence_id_13e == 6 || sequence_id_13e == 7)
            byte_194 = 1;
        break;
    case 854:
        SELECT();
        if (sequence_id_13e == 0) {
            byte_194 = 5;
            rotation_12c = params_35c[0];
        }
        if (sequence_id_13e == 1)
            field_378 = 0.4f;
        if (sequence_id_13e == 2) {
            float scale = random_float(40) * static_cast<double>(0.01f);
            field_378 = scale + static_cast<double>(0.2f);
        }
        if (sequence_id_13e == 3) {
            word_360 = 1;
            alpha_113 = 0;
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
            x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] * facing_104 + owner_398->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * params_35c[1] + (owner_398->y_f0 + 100.0);
        }
        if (sequence_id_13e == 4)
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 0.5);
        if (sequence_id_13e == 5) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        if (sequence_id_13e == 6) {
            byte_194 = 10;
            rotation_12c = params_35c[0];
        }
        if (sequence_id_13e == 7) {
            scale_y_120 = 40;
            rotation_12c = params_35c[0];
        }
        if (sequence_id_13e == 8) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        break;
    case 855:
        SELECT();
        if (sequence_id_13e == 0)
            byte_194 = 1;
        if (sequence_id_13e == 2 || sequence_id_13e == 3 || sequence_id_13e == 4) {
            float scale = random_float(20) * static_cast<double>(0.01f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.75);
            MOVE();
            field_37c = random_float(20) - 10.0;
        }
        break;
    case 856:
        SELECT();
        if (sequence_id_13e == 1) {
            rotation_12c = params_35c[0];
            float scale = random_float(20) * static_cast<double>(0.01f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.75);
            MOVE();
            field_37c = random_float(20) - 10.0;
        }
        break;
    case 857: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 1) {
            float scale = random_float(10) * static_cast<double>(0.1f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.5);
            rotation_12c = random_float(360);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        if (sequence_id_13e == 3) {
            rotation_12c = params_35c[0];
            byte_194 = 1;
            scale_y_120 = 2;
            payload[0] = params_35c[0];
            payload[1] = 0;
            payload[2] = 5;
            SPAWN(857, x_ec, y_f0, 1);
        }
        if (sequence_id_13e == 6)
            rotation_12c = params_35c[0];
        break;
    }
    case 858:
        SELECT();
        break;
    case 859:
        SELECT();
        if (sequence_id_13e == 0) {
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(75) * static_cast<double>(0.01f) + 0.75);
            MOVE();
            byte_194 = 1;
        }
        if (sequence_id_13e == 1) {
            float scale = random_float(10) * static_cast<double>(0.1f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.5);
            rotation_12c = random_float(360);
        }
        break;
    case 899:
        byte_194 = 1;
        SELECT();
        if (sequence_id_13e == 1)
            rotation_12c = random_float(360);
        break;
    case 900:
        SELECT();
        if (sequence_id_13e == 0) {
            alpha_113 = 0;
            scale_x_11c = 0;
            scale_y_120 = 3;
        }
        if (sequence_id_13e == 1) {
            byte_194 = 1;
            MOVE();
        }
        if (sequence_id_13e == 3) {
            rotation_12c = random_float(360);
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(75) * static_cast<double>(0.01f) + 0.75);
            MOVE();
        }
        break;
    case 920: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            word_36c = static_cast<short>(static_cast<int>(params_35c[0]));
            field_378 = 200;
            byte_194 = 1;
            replace_auxiliary(990);
            aux_154->scale_x_f8 = 4;
            aux_154->scale_y_fc = 4;
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = stage_height();
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        if (sequence_id_13e == 1) {
            scale_x_11c = 1.5f;
            scale_y_120 = 1.5f;
            word_36c = static_cast<short>(static_cast<int>(params_35c[0]));
            byte_194 = 1;
            motion_004.set_components(-90, params_35c[1]);
            replace_auxiliary(990);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = stage_height();
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        if (sequence_id_13e == 4) {
            MOVE();
            double const heading = params_35c[0];
            byte_194 = 1;
            rotation_12c = heading;
            scale_y_120 = 0.1f;
        }
        if (sequence_id_13e == 6) {
            float scale = random_float(10) * static_cast<double>(0.1f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.5);
        }
        if (sequence_id_13e == 8) {
            field_378 = x_ec - owner_398->x_ec;
            field_37c = y_f0 - owner_398->y_f0;
            word_374 = static_cast<unsigned>(selector_random_roll(100)) <= 50;
        }
        if (sequence_id_13e == 9) {
            MOVE();
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(920, x_ec, stage_height(), -1);
            replace_auxiliary(990);
            aux_154->scale_x_f8 = 4;
            aux_154->scale_y_fc = 4;
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = stage_height();
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        if (sequence_id_13e == 10)
            alpha_113 = 0;
        break;
    }
    case 930:
        SELECT();
        if (sequence_id_13e == 0) {
            MOVE();
            byte_194 = 1;
        }
        if (sequence_id_13e == 2) {
            float scale = random_float(10) * static_cast<double>(0.1f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.5);
        }
        break;
    case 940: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 1) {
            rotation_12c = random_float(360);
            word_360 = 1;
            alpha_113 = 0;
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
            float scale = random_float(10) * static_cast<double>(0.1f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.5);
            x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] * facing_104 + owner_398->x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0]) * params_35c[1] + owner_398->y_f0;
        }
        if (sequence_id_13e == 2) {
            MOVE();
            rotation_12c = params_35c[0];
            scale_y_120 = 0.1f;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            byte_194 = 1;
            UNSPAWN(940, 1);
        }
        if (sequence_id_13e == 4)
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 0.5);
        if (sequence_id_13e == 7) {
            scale_x_11c = 40;
            rotation_12c = params_35c[0];
            scale_y_120 = 0;
            field_378 = 1;
            payload[0] = params_35c[0];
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(940, x_ec, y_f0, 1);
        }
        if (sequence_id_13e == 8) {
            float scale = random_float(10) * static_cast<double>(0.1f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.5);
            rotation_12c = random_float(360);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        if (sequence_id_13e == 9) {
            rotation_12c = params_35c[0];
            byte_194 = 1;
            payload[0] = params_35c[0];
            payload[1] = 0;
            payload[2] = 11;
            SPAWN(940, x_ec, y_f0, 1);
        }
        if (sequence_id_13e == 12)
            rotation_12c = params_35c[0];
        if (sequence_id_13e == 13) {
            owner_398->dispatch_character_wave_handle(56);
            int_144 = 0;
            payload[0] = params_35c[0];
            payload[1] = 180;
            payload[2] = 9;
            SPAWN(940, static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 100.0 * facing_104 + x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[0]) * 100.0 + y_f0), 1);
        }
        break;
    }
    case 960:
    case 961:
        SELECT();
        if (sequence_id_13e <= 7) {
            if (g_event_effect_id == 19) {
                color_111 = 128;
                color_112 = 128;
            }
            replace_auxiliary(989);
            aux_154->scale_x_f8 = 1.05f;
            aux_154->scale_y_fc = 1;
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = 0;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        break;
    case 962: {
        float payload[3];
        SELECT();
        if (sequence_id_13e <= 7) {
            if (g_event_effect_id == 19) {
                color_111 = 128;
                color_112 = 128;
            }
            replace_auxiliary(989);
            aux_154->scale_x_f8 = 1.05f;
            aux_154->scale_y_fc = 1;
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = -owner_398->field_914;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            payload[1] = 20;
            payload[2] = 4;
            for (float n = 0; n < 8; n += 1.0) {
                payload[0] = random_float(30) + n * 45.0;
                if (payload[0] >= 0 && payload[0] <= 180)
                    spawn_unparented(815, x_ec, stage_height(), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned *>(payload), 3);
                else
                    spawn_unparented(815, x_ec, stage_height(), static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned *>(payload), 3);
            }
        }
        break;
    }
    case 980:
        continue_action_980();
        break;
    case 997:
        velocity_x_f4 = 5;
        velocity_y_f8 = 20;
        SELECT();
        if (sequence_id_13e == 3) {
            float scale = random_float(10) * static_cast<double>(0.1f);
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.5);
            rotation_12c = random_float(360);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        if (sequence_id_13e == 4)
            rotation_12c = -90;
        break;
    default:
        continue_default_action();
        break;
    }
}

#undef UNSPAWN
#undef SPAWN
#undef MOVE
#undef SELECT

} // namespace th123
