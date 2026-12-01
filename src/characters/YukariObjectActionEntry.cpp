#include "characters/YukariObjectActionEntry.hpp"

namespace th123 {

#define SELECT() select_sequence(static_cast<int>(params_35c[2]))
#define MAYSELECT() if (params_35c[2] != 0.0f) SELECT()
#define SPAWN(a, x, y, layer, count) spawn_parented(a, x, y, static_cast<unsigned char>(facing_104), layer, reinterpret_cast<const unsigned *>(payload), count)
#define UNSPAWN(a, x, y, layer, count) spawn_unparented(a, x, y, static_cast<unsigned char>(facing_104), layer, reinterpret_cast<const unsigned *>(payload), count)

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

void YukariObjectEntryView::initialize_action_entry() {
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
        byte_194 = 1;
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 1) {
            replace_auxiliary(992);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = static_cast<float>(stage_height() - 3.0);
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        if (sequence_id_13e == 2) {
            replace_auxiliary(990);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = static_cast<float>(y_f0 - 10.0);
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        if (sequence_id_13e == 4)
            scale_x_11c = 0.0f;
        if (sequence_id_13e == 5) {
            float payload[3];
            payload[0] = 0.0f;
            payload[1] = 1.0f;
            payload[2] = 4.0f;
            UNSPAWN(800, x_ec, y_f0, -1, 3);
        }
        break;
    }
    case 801:
        byte_194 = 1;
        rotation_12c = params_35c[0];
        field_378 = 255;
        SELECT();
        if (sequence_id_13e == 4)
            scale_y_120 = scale_x_11c = static_cast<float>(motion_004.random_range(5, 15) * static_cast<double>(0.1f));
        break;
    case 810:
        byte_194 = 1;
        byte_18c = 0;
        SELECT();
        if (sequence_id_13e == 0)
            y_f0 = stage_height() + 650.0;
        if (sequence_id_13e == 1 || sequence_id_13e == 2 || sequence_id_13e == 3) {
            velocity_y_f8 = -25;
            replace_auxiliary(990);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = y_f0;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        if (sequence_id_13e == 5)
            byte_194 = static_cast<signed char>(params_35c[0]);
        break;
    case 811:
        byte_194 = 1;
        byte_18c = 4;
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 1) {
            velocity_y_f8 = -25;
            replace_auxiliary(993);
            aux_154->x_e8 = static_cast<float>(x_ec - (lookup_orientation_cosine_quantized_abs(-params_35c[0]) * 100.0 - 105.0) * facing_104);
            aux_154->y_ec = static_cast<float>(y_f0 - lookup_orientation_sine_quantized_abs(-params_35c[0]) * 100.0);
            aux_154->scale_x_f8 = 4;
            aux_154->scale_y_fc = 4;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        break;
    case 812: {
        float payload[3];
        byte_18c = 8;
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            field_378 = 1;
            scale_x_11c = 0;
            scale_y_120 = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            UNSPAWN(812, x_ec, y_f0, 1, 3);
        }
        if (sequence_id_13e == 1)
            field_378 = 18;
        if (sequence_id_13e == 2) {
            byte_194 = 1;
            scale_y_120 = 4;
        }
        if (sequence_id_13e == 4) {
            field_378 = 1;
            scale_x_11c = 0;
            scale_y_120 = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            UNSPAWN(812, x_ec, y_f0, 1, 3);
        }
        break;
    }
    case 815:
        byte_18c = 1;
        SELECT();
        break;
    case 816:
        byte_194 = 0;
        int_190 = 0;
        byte_18c = 5;
        SELECT();
        break;
    case 817: {
        float payload[3];
        byte_18c = 9;
        SELECT();
        if (sequence_id_13e == 0) {
            if (params_35c[1] == 0.0f && owner_398->byte_6ad >= 3) {
                payload[0] = 0.0f;
                payload[1] = 1.0f;
                payload[2] = 0.0f;
                SPAWN(817, static_cast<float>((facing_104 == -1) * 1280.0), static_cast<float>(y_f0 + 75.0), 1, 3);
                SPAWN(817, static_cast<float>((facing_104 == -1) * 1280.0), static_cast<float>(y_f0 - 75.0), 1, 3);
            }
            if (params_35c[1] == 0.0f && owner_398->byte_6ad >= 4) {
                payload[0] = 0.0f;
                payload[1] = 1.0f;
                payload[2] = 0.0f;
                SPAWN(817, static_cast<float>((facing_104 == -1) * 1280.0), static_cast<float>(y_f0 + 125.0), 1, 3);
                SPAWN(817, static_cast<float>((facing_104 == -1) * 1280.0), static_cast<float>(y_f0 - 125.0), 1, 3);
            }
        }
        if (sequence_id_13e == 1) {
            if (params_35c[1] == 0.0f && owner_398->byte_6ad >= 3) {
                payload[0] = 0.0f;
                payload[1] = 1.0f;
                payload[2] = 1.0f;
                SPAWN(817, static_cast<float>((facing_104 == -1) * 1280.0), static_cast<float>(y_f0 + 50.0), 1, 3);
                SPAWN(817, static_cast<float>((facing_104 == -1) * 1280.0), static_cast<float>(y_f0 - 50.0), 1, 3);
            }
            if (params_35c[1] == 0.0f && owner_398->byte_6ad >= 4) {
                payload[0] = 0.0f;
                payload[1] = 1.0f;
                payload[2] = 1.0f;
                SPAWN(817, static_cast<float>((facing_104 == -1) * 1280.0), static_cast<float>(y_f0 + 80.0), 1, 3);
                SPAWN(817, static_cast<float>((facing_104 == -1) * 1280.0), static_cast<float>(y_f0 - 80.0), 1, 3);
            }
        }
        if (sequence_id_13e == 0 || sequence_id_13e == 1) {
            byte_194 = 1;
            if (parent_39c != 0)
                attach_parent(parent_39c);
        }
        break;
    }
    case 820:
        byte_18c = 2;
        byte_194 = 1;
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 3 || sequence_id_13e == 9)
            scale_x_11c = 0;
        if (sequence_id_13e == 7)
            rotation_12c = params_35c[0];
        if (sequence_id_13e == 8) {
            field_124 = random_float(360);
            field_128 = random_float(360);
            rotation_12c = random_float(360);
        }
        break;
    case 821:
        byte_18c = 6;
        SELECT();
        if (sequence_id_13e == 0) {
            scale_x_11c = 0.0f;
            scale_y_120 = 0.0f;
        }
        if (sequence_id_13e == 2)
            byte_194 = 0;
        if (sequence_id_13e == 4) {
            rotation_12c = params_35c[0];
            scale_x_11c = 0.25f;
            scale_y_120 = 0.25f;
        }
        if (sequence_id_13e == 5) {
            rotation_12c = params_35c[0];
            scale_y_120 = scale_x_11c = static_cast<float>(motion_004.random_range(5, 15) * static_cast<double>(0.1f));
        }
        if (sequence_id_13e == 6) {
            field_378 = 0.25f;
            rotation_12c = params_35c[0];
            scale_x_11c = 0.5f;
            scale_y_120 = 0.5f;
        }
        break;
    case 822: {
        float payload[4];
        byte_18c = 10;
        SELECT();
        if (sequence_id_13e == 0)
            scale_x_11c = 0.0f;
        if (sequence_id_13e == 2) {
            alpha_113 = 0;
            if (params_35c[3] != 0.0f) {
                color_b_110 = 0;
                color_g_111 = 0;
            }
            payload[0] = params_35c[0];
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            payload[3] = params_35c[3];
            SPAWN(822, x_ec, y_f0, 1, 4);
        }
        if (sequence_id_13e == 3) {
            alpha_113 = 0;
            if (params_35c[3] != 0.0f) {
                color_b_110 = 0;
                color_g_111 = 0;
            }
        }
        if (sequence_id_13e == 5) {
            rotation_12c = params_35c[0];
            byte_194 = 1;
        }
        if (sequence_id_13e == 6 || sequence_id_13e == 7)
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(75) * static_cast<double>(0.01f) + 0.25);
        break;
    }
    case 825:
        byte_18c = 3;
        SELECT();
        if (sequence_id_13e == 0) {
            scale_x_11c = 0;
            field_378 = 0.2f;
        }
        if (sequence_id_13e == 1) {
            scale_x_11c = 0;
            field_378 = 0.1f;
            owner_398->replace_auxiliary(993);
            owner_398->aux_154->x_e8 = x_ec;
            owner_398->aux_154->y_ec = y_f0;
            owner_398->aux_154->scale_x_f8 = 2;
            owner_398->aux_154->scale_y_fc = 2;
            owner_398->aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        if (sequence_id_13e == 2) {
            owner_398->replace_auxiliary(990);
            owner_398->aux_154->x_e8 = x_ec;
            owner_398->aux_154->y_ec = y_f0;
            owner_398->aux_154->scale_x_f8 = 4;
            owner_398->aux_154->scale_y_fc = 2;
            owner_398->aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        break;
    case 826: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            replace_auxiliary(992);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = owner_398->y_f0;
            aux_154->scale_x_f8 = 10;
            aux_154->scale_y_fc = 2;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        if (sequence_id_13e == 4) {
            field_124 = 85;
            rotation_12c = random_float(360);
            field_378 = random_float(20) - 10.0;
        }
        if (sequence_id_13e == 5) {
            replace_auxiliary(992);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = y_f0;
            aux_154->scale_x_f8 = 2;
            aux_154->scale_y_fc = 2;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        if (sequence_id_13e == 9) {
            field_108 = 0;
            field_10c = 135;
            byte_194 = 1;
            velocity_x_f4 = 6;
            velocity_y_f8 = 30;
            field_378 = -230;
            replace_auxiliary(992);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = owner_398->y_f0;
            aux_154->scale_x_f8 = 10;
            aux_154->scale_y_fc = 2;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 0;
            SPAWN(826, x_ec, static_cast<float>(y_f0 + 130.0), 1, 3);
        }
        if (sequence_id_13e == 10) {
            field_108 = 0;
            field_10c = 135;
            byte_194 = 1;
            field_378 = -250;
            replace_auxiliary(992);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = owner_398->y_f0;
            aux_154->scale_x_f8 = 10;
            aux_154->scale_y_fc = 2;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 0;
            SPAWN(826, x_ec, static_cast<float>(y_f0 + 130.0), 1, 3);
        }
        break;
    }
    case 827:
        byte_18c = 11;
        SELECT();
        break;
    case 848:
        SELECT();
        break;
    case 849:
        SELECT();
        if (sequence_id_13e == 0) {
            velocity_x_f4 = -6;
            velocity_y_f8 = 4;
        }
        if (sequence_id_13e == 1)
            velocity_x_f4 = 6;
        break;
    case 850:
        rotation_12c = params_35c[0];
        field_124 = -30 * facing_104;
        field_128 = 60;
        MAYSELECT();
        if (sequence_id_13e == 0) {
            scale_x_11c = 0.2f;
            scale_y_120 = 0.2f;
        }
        if (sequence_id_13e == 2)
            scale_y_120 = scale_x_11c = params_35c[1];
        break;
    case 851:
        MAYSELECT();
        if (sequence_id_13e == 0) {
            field_378 = 1;
            word_360 = 1;
            scale_x_11c = 0;
            scale_y_120 = 3;
        }
        break;
    case 852:
        MAYSELECT();
        if (sequence_id_13e == 0)
            byte_194 = 1;
        break;
    case 853:
        rotation_12c = params_35c[0];
        field_124 = -30 * facing_104;
        field_128 = 60;
        MAYSELECT();
        if (sequence_id_13e == 0) {
            scale_x_11c = 0.2f;
            scale_y_120 = 0.2f;
        }
        if (sequence_id_13e == 2)
            scale_y_120 = scale_x_11c = params_35c[1];
        if (sequence_id_13e == 3)
            scale_y_120 = scale_x_11c = params_35c[1];
        if (sequence_id_13e == 4) {
            field_124 = 75;
            rotation_12c = 0;
            alpha_113 = 0;
            field_128 = 0;
        }
        break;
    case 854:
        MAYSELECT();
        if (sequence_id_13e == 0) {
            field_378 = 1;
            byte_194 = 1;
            scale_x_11c = 0;
            word_360 = 1;
            scale_y_120 = 3;
        }
        break;
    case 855:
        MAYSELECT();
        if (sequence_id_13e == 1)
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 0.5);
        if (sequence_id_13e == 3) {
            byte_194 = 1;
            motion_004.set_components(params_35c[0], params_35c[1]);
        }
        if (sequence_id_13e == 4) {
            scale_x_11c = random_float(10) * static_cast<double>(0.05f) + 1.0;
            scale_y_120 = random_float(10) * static_cast<double>(0.1f) + 1.0;
            rotation_12c = params_35c[0];
        }
        break;
    case 856:
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            scale_x_11c = 0;
            word_360 = 1;
            scale_y_120 = 0;
            field_378 = random_float(75) * static_cast<double>(0.01f) + 0.75;
            field_37c = 1;
            field_380 = 1;
        }
        if (sequence_id_13e == 1) {
            motion_004.set_components(params_35c[0], params_35c[1]);
            byte_194 = 1;
            replace_auxiliary(993);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = y_f0;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            scale_x_11c = 1.5f;
            scale_y_120 = random_float(5) * static_cast<double>(0.1f) + 0.5;
        }
        if (sequence_id_13e == 2)
            field_378 = 0.4f;
        break;
    case 857: {
        float payload[3];
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            field_378 = 1;
            scale_x_11c = 0;
            scale_y_120 = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            UNSPAWN(857, x_ec, y_f0, 1, 3);
        }
        if (sequence_id_13e == 1)
            field_378 = 18;
        if (sequence_id_13e == 2) {
            byte_194 = 1;
            scale_y_120 = 4;
        }
        if (sequence_id_13e == 4) {
            field_378 = 1;
            scale_x_11c = 0;
            scale_y_120 = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            UNSPAWN(857, x_ec, y_f0, 1, 3);
        }
        break;
    }
    case 858: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            scale_x_11c = 0.0f;
            word_360 = 1;
            scale_y_120 = field_378 = static_cast<float>(random_float(5) * static_cast<double>(0.1f) + 0.5);
            rotation_12c = random_float(360);
        }
        if (sequence_id_13e == 2) {
            word_360 = 1;
            alpha_113 = 0;
            payload[0] = params_35c[0];
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            if (parent_39c != 0)
                scale_y_120 = scale_x_11c = parent_39c->field_378;
            SPAWN(858, x_ec, y_f0, 1, 3);
        }
        if (sequence_id_13e == 3) {
            word_360 = 1;
            alpha_113 = 0;
            if (parent_39c != 0)
                scale_y_120 = scale_x_11c = parent_39c->scale_x_11c;
        }
        if (sequence_id_13e == 5) {
            rotation_12c = params_35c[0];
            byte_194 = 1;
        }
        if (sequence_id_13e == 6 || sequence_id_13e == 7)
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(75) * static_cast<double>(0.01f) + 0.25);
        break;
    }
    case 865:
        byte_194 = 1;
        SELECT();
        if (sequence_id_13e == 0)
            field_378 = 0.3f;
        if (sequence_id_13e == 1) {
            byte_135 = 1;
            replace_auxiliary(993);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = y_f0;
            aux_154->scale_x_f8 = 20;
            aux_154->scale_y_fc = 4;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        break;
    case 899:
        SELECT();
        if (sequence_id_13e == 0) {
            scale_x_11c = 0;
            field_378 = 0.1f;
            owner_398->replace_auxiliary(993);
            owner_398->aux_154->x_e8 = x_ec;
            owner_398->aux_154->y_ec = y_f0;
            owner_398->aux_154->scale_x_f8 = 2;
            owner_398->aux_154->scale_y_fc = 2;
            owner_398->aux_154->facing_104 = static_cast<unsigned char>(owner_398->facing_104);
        }
        if (sequence_id_13e == 4) {
            field_124 = 85;
            rotation_12c = random_float(360);
            field_378 = random_float(20) - 10.0;
        }
        if (sequence_id_13e == 5) {
            replace_auxiliary(992);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = y_f0;
            aux_154->scale_x_f8 = 2;
            aux_154->scale_y_fc = 2;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        break;
    case 900:
        SELECT();
        if (sequence_id_13e == 0) {
            byte_194 = 1;
            field_380 = 10;
            field_378 = x_ec;
            field_37c = y_f0;
        }
        if (sequence_id_13e == 1) {
            field_380 = 12;
            byte_194 = 1;
            field_378 = x_ec;
            field_37c = y_f0;
        }
        break;
    case 910: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            replace_auxiliary(992);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = owner_398->y_f0;
            aux_154->scale_x_f8 = 10;
            aux_154->scale_y_fc = 2;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        if (sequence_id_13e == 4) {
            field_124 = 85;
            rotation_12c = random_float(360);
            field_378 = random_float(20) - 10.0;
        }
        if (sequence_id_13e == 5) {
            replace_auxiliary(992);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = y_f0;
            aux_154->scale_x_f8 = 2;
            aux_154->scale_y_fc = 2;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
        }
        if (sequence_id_13e == 9) {
            field_108 = 0;
            byte_194 = 1;
            field_10c = 135;
            velocity_x_f4 = 0;
            velocity_y_f8 = 20;
            field_378 = -230;
            replace_auxiliary(992);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = owner_398->y_f0;
            aux_154->scale_x_f8 = 10;
            aux_154->scale_y_fc = 2;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 0;
            SPAWN(910, x_ec, static_cast<float>(y_f0 + 130.0), 1, 3);
        }
        if (sequence_id_13e == 10) {
            field_108 = 0;
            byte_194 = 1;
            field_10c = 135;
            field_378 = -250;
            replace_auxiliary(992);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = owner_398->y_f0;
            aux_154->scale_x_f8 = 10;
            aux_154->scale_y_fc = 2;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 0;
            SPAWN(910, x_ec, static_cast<float>(y_f0 + 130.0), 1, 3);
        }
        if (sequence_id_13e == 12) {
            motion_004.set_components(params_35c[0], params_35c[1]);
            byte_194 = 1;
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(6) * static_cast<double>(0.1f) + 0.75);
            for (int n = 3; n != 0; --n) {
                payload[0] = -10.0 - random_float(80);
                payload[1] = random_float(8) + 5.0;
                payload[2] = 13;
                UNSPAWN(910, x_ec, y_f0, 1, 3);
            }
        }
        if (sequence_id_13e == 13) {
            motion_004.set_components(params_35c[0], params_35c[1]);
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(6) * static_cast<double>(0.1f) + 0.75);
        }
        break;
    }
    case 920:
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            scale_x_11c = 0;
            scale_y_120 = 0;
            field_378 = random_float(75) * static_cast<double>(0.01f) + 0.75;
            field_37c = 1;
            field_380 = 1;
        }
        if (sequence_id_13e == 1) {
            motion_004.set_components(params_35c[0], params_35c[1]);
            byte_194 = 1;
            replace_auxiliary(993);
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = y_f0;
            aux_154->facing_104 = static_cast<unsigned char>(facing_104);
            scale_x_11c = 1.5f;
            scale_y_120 = random_float(5) * static_cast<double>(0.1f) + 0.5;
        }
        if (sequence_id_13e == 2)
            field_378 = 0.4f;
        break;
    case 930: {
        float payload[3];
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            field_378 = 1;
            scale_x_11c = 0;
            scale_y_120 = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            UNSPAWN(930, x_ec, y_f0, 1, 3);
        }
        if (sequence_id_13e == 1)
            field_378 = 18;
        if (sequence_id_13e == 2) {
            byte_194 = 1;
            scale_y_120 = 4;
        }
        if (sequence_id_13e == 4) {
            field_378 = 1;
            scale_x_11c = 0;
            scale_y_120 = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            UNSPAWN(930, x_ec, y_f0, 1, 3);
        }
        break;
    }
    case 940:
        rotation_12c = params_35c[0];
        SELECT();
        if (sequence_id_13e == 1) {
            field_378 = 1;
            field_37c = 1;
            scale_x_11c = 0;
            scale_y_120 = 0.1f;
        }
        if (sequence_id_13e == 3) {
            byte_194 = 1;
            motion_004.set_components(params_35c[0], params_35c[1]);
        }
        break;
    case 980:
        continue_action_980();
        break;
    case 981:
        SELECT();
        if (sequence_id_13e == 6) {
            field_124 = 85;
            rotation_12c = random_float(360);
            field_378 = random_float(20) - 10.0;
        }
        break;
    case 998:
        field_124 = facing_104 * -30.0;
        field_128 = 65;
        break;
    case 999:
        field_108 = 60;
        byte_134 = 0;
        field_10c = 135;
        break;
    default:
        continue_default_action();
        break;
    }
}

#undef UNSPAWN
#undef SPAWN
#undef MAYSELECT
#undef SELECT

} // namespace th123
