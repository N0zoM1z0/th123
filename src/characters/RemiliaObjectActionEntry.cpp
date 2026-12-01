#include "characters/RemiliaObjectActionEntry.hpp"

namespace th123 {

__forceinline static float random_float(int limit) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(limit)));
}

void RemiliaObjectEntryView::initialize_action_entry() {
    velocity_x_f4 = 0.0f;
    velocity_y_f8 = 0.0f;
    field_378 = 0.0f;
    field_37c = 0.0f;
    field_380 = 0.0f;
    field_384 = 0.0f;
    word_394 = 0;
    field_388 = 0.0f;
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
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            byte_194 = 1;
            motion_004.set_components(params_35c[0], params_35c[1]);
            rotation_12c = params_35c[0];
            float payload[3];
            payload[0] = params_35c[0];
            payload[1] = 0.0f;
            payload[2] = 1.0f;
            spawn_parented(800, x_ec, y_f0, facing_104, -1,
                           reinterpret_cast<const unsigned *>(payload), 3);
            replace_secondary(991, 5.0f, 5, 1, 2);
        }
        if (sequence_id_13e == 1)
            rotation_12c = params_35c[0];
        if (sequence_id_13e == 2 || sequence_id_13e == 3) {
            rotation_12c = random_float(360);
            scale_y_120 = scale_x_11c = random_float(10) * 0.05f + 1.0f;
            motion_004.set_components(params_35c[0], params_35c[1]);
        }
        break;
    case 801:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            byte_194 = 10;
            motion_004.set_components(params_35c[0], params_35c[1]);
            rotation_12c = params_35c[0];
            replace_secondary(991, 20.0f, 20, 1, 2);
        }
        if (sequence_id_13e == 2) {
            byte_194 = 7;
            motion_004.set_components(params_35c[0], params_35c[1]);
            rotation_12c = params_35c[0];
            replace_secondary(991, 20.0f, 20, 1, 2);
        }
        break;
    case 803:
        byte_194 = 1;
        select_sequence(static_cast<int>(params_35c[2]));
        break;
    case 810:
        byte_18c = 0;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            rotation_12c = random_float(360);
            scale_y_120 = scale_x_11c = random_float(10) * 0.05f + 1.0f;
        }
        break;
    case 811:
        select_sequence(static_cast<int>(params_35c[2]));
        break;
    case 815:
        byte_194 = 1;
        rotation_12c = params_35c[0];
        byte_18c = 1;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            field_128 = 70.0f;
            field_378 = 1.0f;
            field_37c = random_float(360) - 180.0f;
            field_384 = (field_37c < 0.0f) * 2;
            field_388 = 10.0f;
        }
        if (sequence_id_13e == 1) {
            replace_secondary(991, 10.0f, 20, 1, 2);
            byte_194 = 2;
            motion_004.set_components(params_35c[0], params_35c[1]);
            rotation_12c = params_35c[0];
        }
        if (sequence_id_13e == 2) {
            field_128 = 70.0f;
            field_378 = 0.15f;
        }
        if (sequence_id_13e == 3) {
            field_128 = 70.0f;
            field_378 = 0.2f;
            field_37c = 12.0f;
        }
        break;
    case 816:
        rotation_12c = params_35c[0];
        byte_18c = 5;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e <= 4)
            byte_194 = 1;
        if (sequence_id_13e == 5 || sequence_id_13e == 6) {
            if (params_35c[4] != 0.0f)
                byte_194 = 1;
        }
        break;
    case 817:
        byte_194 = 1;
        rotation_12c = params_35c[0];
        byte_18c = 9;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0)
            motion_004.set_components(params_35c[0], params_35c[1]);
        break;
    case 820:
        select_sequence(static_cast<int>(params_35c[2]));
        break;
    case 821:
        byte_18c = 6;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0)
            byte_194 = 4;
        if (sequence_id_13e == 3)
            byte_194 = 4;
        if (sequence_id_13e == 4)
            byte_194 = 4;
        break;
    case 825:
        byte_18c = 3;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            field_108 = 0.0f;
            field_10c = 80.0f;
            rotation_12c = params_35c[0];
        }
        break;
    case 826:
        byte_18c = 7;
        select_sequence(static_cast<int>(params_35c[2]));
        switch (sequence_id_13e) {
        case 0:
            rotation_12c = random_float(360);
            field_124 = 85 * facing_104;
            break;
        case 1:
            rotation_12c = random_float(360);
            field_37c = random_float(20) * 0.1f - 1.0f;
            break;
        case 3:
            rotation_12c = random_float(360);
            field_124 = static_cast<float>(static_cast<unsigned>(selector_random_roll(20) + 50)) * facing_104;
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                field_128 = 180.0f;
            scale_y_120 = scale_x_11c = random_float(40) * 0.01f + 0.8f;
            break;
        case 4:
        case 6:
            byte_194 = 1;
            break;
        case 5:
            scale_x_11c = static_cast<float>(random_float(200) * 0.01f) + 1.0f;
            scale_y_120 = static_cast<float>(random_float(100) * 0.01f) + 1.0f;
            break;
        case 7:
            scale_x_11c = static_cast<float>(random_float(200) * 0.01f) + 1.0f;
            scale_y_120 = static_cast<float>(random_float(100) * 0.01f) + 1.0f;
            break;
        }
        break;
    case 827:
        byte_18c = 11;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0 || sequence_id_13e == 5) {
            motion_004.set_components(params_35c[0], params_35c[1]);
            byte_194 = 3;
            if (owner_398->skill_level_6af >= 2)
                byte_194 = 4;
            if (owner_398->skill_level_6af >= 3)
                byte_194 = 5;
        }
        if (sequence_id_13e == 2) {
            rotation_12c = random_float(360);
            scale_y_120 = scale_x_11c = random_float(50) * 0.01f + 0.75f;
        }
        if (sequence_id_13e == 4)
            rotation_12c = params_35c[0];
        break;
    case 848:
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        break;
    case 850:
        word_360 = 1;
        byte_194 = 1;
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        break;
    case 851:
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0 || sequence_id_13e == 1)
            word_360 = 1;
        if (sequence_id_13e == 2 || sequence_id_13e == 3) {
            double const angle = params_35c[0];
            byte_194 = 1;
            rotation_12c = static_cast<float>(angle);
        }
        if (sequence_id_13e == 4)
            field_378 = 0.25f;
        break;
    case 852:
        word_360 = 1;
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0 || sequence_id_13e == 1) {
            rotation_12c = random_float(360);
            field_128 = 45.0f;
            field_124 = -45 * facing_104;
            field_378 = 0.3f;
            field_37c = 12.0f;
        }
        break;
    case 853:
        word_360 = 1;
        byte_194 = 1;
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 4)
            field_378 = 1.0f;
        if (sequence_id_13e == 6) {
            scale_x_11c = static_cast<float>(random_float(100) * 0.01f) + 0.25f;
            replace_auxiliary(990);
            aux_154->scale_x_f8 = 10.0f;
            aux_154->scale_y_fc = 10.0f;
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = y_f0;
            aux_154->facing_104 = facing_104;
            velocity_y_f8 = 30.0f;
        }
        break;
    case 854:
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0 || sequence_id_13e == 1)
            word_360 = 1;
        if (sequence_id_13e == 2) {
            rotation_12c = params_35c[0];
            byte_194 = 5;
            float payload[3];
            payload[0] = params_35c[0];
            payload[1] = 0.0f;
            payload[2] = 6.0f;
            spawn_parented(854, x_ec, y_f0, facing_104, 1,
                           reinterpret_cast<const unsigned *>(payload), 3);
        }
        if (sequence_id_13e == 3)
            rotation_12c = params_35c[0];
        if (sequence_id_13e == 4)
            field_378 = 0.25f;
        if (sequence_id_13e == 5) {
            field_128 = 70.0f;
            field_378 = 0.4f;
            field_37c = 12.0f;
        }
        if (sequence_id_13e == 6)
            rotation_12c = params_35c[0];
        if (sequence_id_13e == 7)
            field_378 = 0.4f;
        break;
    case 855:
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0 || sequence_id_13e == 1) {
            rotation_12c = random_float(360);
            field_128 = 60.0f;
            field_124 = -50 * facing_104;
            field_378 = 0.6f;
            field_37c = 12.0f;
        }
        if (sequence_id_13e == 2) {
            rotation_12c = -120.0f;
            field_378 = 1.0f;
        }
        break;
    case 856:
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0 || sequence_id_13e == 1) {
            rotation_12c = random_float(360);
            field_128 = 60.0f;
            field_124 = 50 * facing_104;
            field_378 = 0.6f;
            field_37c = 12.0f;
        }
        if (sequence_id_13e == 2) {
            rotation_12c = -60.0f;
            field_378 = 1.0f;
        }
        break;
    case 857:
        byte_194 = 1;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        break;
    case 858:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0)
            alpha_113 = 0;
        break;
    case 859:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 1)
            scale_y_120 = scale_x_11c = 0.5f;
        if (sequence_id_13e == 2) {
            scale_y_120 = scale_x_11c = random_float(5) * 0.1f + 0.75f;
            rotation_12c = random_float(360);
        }
        if (sequence_id_13e == 6) {
            scale_y_120 = scale_x_11c = random_float(15) * 0.1f + 0.5f;
            rotation_12c = random_float(360);
        }
        break;
    case 900:
        byte_194 = 1;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        break;
    case 901:
        select_sequence(static_cast<int>(params_35c[2]));
        switch (sequence_id_13e) {
        case 0:
            rotation_12c = random_float(360);
            field_124 = 85 * facing_104;
            break;
        case 1:
            rotation_12c = random_float(360);
            field_37c = random_float(20) * 0.1f - 1.0f;
            break;
        case 2:
            rotation_12c = params_35c[0];
            break;
        case 3:
            rotation_12c = random_float(360);
            field_124 = static_cast<float>(static_cast<unsigned>(selector_random_roll(20) + 50)) * facing_104;
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                field_128 = 180.0f;
            scale_y_120 = scale_x_11c = random_float(40) * 0.01f + 0.8f;
            break;
        case 4:
            byte_194 = 1;
            break;
        case 5:
            scale_x_11c = static_cast<float>(random_float(200) * 0.01f) + 1.0f;
            scale_y_120 = static_cast<float>(random_float(100) * 0.01f) + 1.0f;
            break;
        case 6:
            scale_y_120 = scale_x_11c = 3.0f;
            alpha_113 = 0;
            field_124 = 85.0f;
            break;
        case 7:
            byte_194 = 1;
            motion_004.set_components(params_35c[0], params_35c[1]);
            break;
        case 8:
            rotation_12c = params_35c[0];
            break;
        case 9:
            rotation_12c = params_35c[0];
            break;
        case 10:
            rotation_12c = random_float(360);
            field_128 = static_cast<float>(static_cast<unsigned>(selector_random_roll(20) + 50));
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                field_124 = 180.0f;
            scale_y_120 = scale_x_11c = random_float(40) * 0.01f + 0.8f;
            break;
        }
        break;
    case 902:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0 || sequence_id_13e == 5) {
            byte_194 = 1;
            rotation_12c = params_35c[0];
            motion_004.set_components(params_35c[0], params_35c[1]);
        }
        if (sequence_id_13e == 1) {
            alpha_113 = 0;
            byte_194 = 0;
            rotation_12c = params_35c[0];
            motion_004.set_components(params_35c[0], params_35c[1]);
        }
        if (sequence_id_13e == 2) {
            field_378 = 1.0f;
            rotation_12c = random_float(360);
            field_124 = random_float(140) - 70.0f;
            field_128 = random_float(140) - 70.0f;
        }
        if (sequence_id_13e == 3)
            scale_y_120 = scale_x_11c = random_float(10) * 0.1f + 0.5f;
        break;
    case 903:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0)
            rotation_12c = params_35c[0];
        if (sequence_id_13e == 1)
            byte_194 = 1;
        if (sequence_id_13e == 2)
            scale_y_120 = scale_x_11c = random_float(10) * 0.1f + 0.5f;
        if (sequence_id_13e == 3) {
            byte_194 = 1;
            rotation_12c = params_35c[0];
            motion_004.set_components(params_35c[0], params_35c[1]);
        }
        if (sequence_id_13e == 5)
            scale_y_120 = scale_x_11c = random_float(15) * 0.1f + 0.25f;
        if (sequence_id_13e == 6) {
            field_378 = 1.0f;
            rotation_12c = random_float(360);
            field_124 = random_float(140) - 70.0f;
            field_128 = random_float(140) - 70.0f;
        }
        if (sequence_id_13e == 7) {
            field_378 = 1.0f;
            alpha_113 = 0;
        }
        break;
    case 980:
        continue_action_980();
        break;
    case 998:
        break;
    default:
        continue_default_action();
        break;
    }
}

} // namespace th123
