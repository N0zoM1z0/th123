#include "characters/YoumuObjectActionEntry.hpp"

namespace th123 {

__forceinline static float random_float(int limit)
{
    return static_cast<float>(
        static_cast<unsigned int>(selector_random_roll(limit)));
}

void YoumuObjectEntryView::initialize_action_entry()
{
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
        byte_194 = 1;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 1) {
            field_380 = static_cast<float>(-atan2_degrees(
                static_cast<float>((target_170->y_f0 - y_f0) + 100.0),
                (target_170->x_ec - x_ec) * static_cast<float>(facing_104)));
            if (field_380 > params_35c[4] + 10.0f)
                field_380 = params_35c[4] + 10.0f;
            if (field_380 < params_35c[4] - 10.0f)
                field_380 = params_35c[4] - 10.0f;
            params_35c[0] = field_380;
            field_380 = 0.0f;
            rotation_12c = params_35c[0];
        }
        break;

    case 801:
        byte_194 = 1;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            float payload[3] = {0.0f, 0.0f, 2.0f};
            spawn_unparented(801, x_ec, y_f0,
                             static_cast<unsigned char>(facing_104),
                             1, reinterpret_cast<const unsigned int *>(payload), 3);
        }
        break;

    case 810: {
        byte_18c = 0;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e <= 3) {
            field_128 = -60.0f;
            field_124 = static_cast<float>(30 * static_cast<int>(facing_104));
            byte_194 = 1;
            YoumuFighterView *const owner = owner_398;
            if (owner->skill_level_6a4 == 0) {
                word_36c = 30;
                velocity_x_f4 = 2.0f;
            }
            if (owner->skill_level_6a4 >= 1) {
                word_36c = 50;
                velocity_x_f4 = 3.0f;
            }
            if (owner->skill_level_6a4 >= 4) {
                word_36c = 80;
                velocity_x_f4 = 4.0f;
            }
            if (sequence_id_13e == 1) {
                scale_x_11c = 1.1f;
                scale_y_120 = 1.1f;
            }
            if (sequence_id_13e == 2) {
                scale_x_11c = 1.2f;
                scale_y_120 = 1.2f;
            }
            if (sequence_id_13e == 3) {
                scale_x_11c = 1.3f;
                scale_y_120 = 1.3f;
            }
        } else {
            rotation_12c = params_35c[0];
            if (sequence_id_13e == 4) {
                byte_194 = 1;
                float payload[3];
                payload[0] = params_35c[0];
                payload[1] = 0.0f;
                payload[2] = 5.0f;
                spawn_unparented(810, x_ec, y_f0,
                                 static_cast<unsigned char>(facing_104), 1,
                                 reinterpret_cast<const unsigned int *>(payload), 3);
            }
        }
        break;
    }

    case 811:
        byte_18c = 1;
        select_sequence(static_cast<int>(params_35c[2]));
        break;

    case 812:
        byte_18c = 2;
        select_sequence(static_cast<int>(params_35c[2]));
        break;

    case 813:
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            float const scale = random_float(50) * 0.01f + 0.5f;
            scale_x_11c = scale;
            scale_y_120 = scale;
        }
        if (sequence_id_13e == 1) {
            rotation_12c = random_float(360);
            field_124 = static_cast<float>(facing_104) * params_35c[0];
            field_128 = static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(30) + 50));
        }
        break;

    case 815:
        byte_18c = 4;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            byte_194 = 1;
            field_108 = 40.0f;
            field_10c = 90.0f;
        }
        if (sequence_id_13e == 3) {
            byte_194 = 1;
            if (owner_398->skill_level_6a8 >= 4)
                byte_194 = 2;
            field_108 = 40.0f;
            field_10c = 90.0f;
        }
        velocity_x_f4 = params_35c[0];
        velocity_y_f8 = params_35c[1];
        break;

    case 817:
        byte_18c = 6;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0 || sequence_id_13e == 2) {
            float const scale = params_35c[3];
            scale_x_11c = scale;
            scale_y_120 = scale;
            byte_194 = 1;
            field_108 = 220.0f;
            attach_owner(owner_398);
        }
        if (sequence_id_13e == 4) {
            rotation_12c = random_float(360);
            float const scaled = random_float(10) * 0.1f;
            scale_y_120 = scale_x_11c = scaled + 0.5f;
            motion_004.set_components(params_35c[0], params_35c[1]);
            field_378 = 3.0f - random_float(6);
        }
        break;

    case 818:
        rotation_12c = params_35c[0];
        byte_18c = 7;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            scale_x_11c = 0.5f;
            scale_y_120 = 0.5f;
            byte_194 = 1;
        }
        if (sequence_id_13e == 1) {
            rotation_12c = random_float(360);
            field_378 = 6.0f - random_float(12);
            scale_x_11c = 0.5f;
            scale_y_120 = 0.5f;
        }
        if (sequence_id_13e == 2) {
            float const scale = random_float(10) * 0.1f + 0.5f;
            scale_x_11c = scale;
            scale_y_120 = scale;
            rotation_12c = random_float(360);
        }
        break;

    case 820:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            byte_194 = 2;
            rotation_12c = random_float(360);
            field_124 = static_cast<float>(cos_degrees(-params_35c[0]) * 45.0);
            field_128 = static_cast<float>(sin_degrees(-params_35c[0]) * 45.0);
        }
        if (sequence_id_13e == 1) {
            byte_194 = 2;
            rotation_12c = random_float(360);
            field_124 = static_cast<float>(cos_degrees(-params_35c[0]) * 45.0);
            field_128 = static_cast<float>(sin_degrees(-params_35c[0]) * 45.0);
        }
        if (sequence_id_13e == 2) {
            rotation_12c = random_float(360);
            field_124 = params_35c[0];
            field_128 = params_35c[1];
        }
        break;

    case 821:
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        break;

    case 822:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            scale_y_120 = scale_x_11c = random_float(50) * 0.01f + 0.75f;
            rotation_12c = random_float(360);
            field_378 = 5.0f - random_float(11);
        }
        break;

    case 823:
        rotation_12c = params_35c[0];
        byte_18c = 11;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0 || sequence_id_13e == 5) {
            motion_004.set_components(params_35c[0], params_35c[1]);
            float payload[3] = {0.0f, 0.0f, 1.0f};
            byte_194 = 1;
            spawn_unparented(823, x_ec, y_f0,
                             static_cast<unsigned char>(facing_104),
                             1, reinterpret_cast<const unsigned int *>(payload), 3);
        }
        if (sequence_id_13e == 1)
            field_378 = 0.25f;
        if (sequence_id_13e == 3) {
            float const scale = random_float(10) * 0.1f + 0.25f;
            scale_x_11c = scale;
            scale_y_120 = scale;
        }
        if (sequence_id_13e == 4) {
            rotation_12c = random_float(360);
            float const scale = random_float(5) * 0.1f + 1.0f;
            scale_x_11c = scale;
            scale_y_120 = scale;
        }
        break;

    case 848:
        select_sequence(static_cast<int>(params_35c[2]));
        break;

    case 850:
        scale_x_11c = 2.0f;
        scale_y_120 = 2.0f;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        break;

    case 851:
        word_360 = 1;
        select_sequence(static_cast<int>(params_35c[2]));
        break;

    case 852:
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 1) {
            field_378 = random_float(5) + 10.0f;
            float const scaled_random = random_float(10) * 0.01f;
            field_37c = scaled_random + 0.4f;
        }
        break;

    case 853:
        word_360 = 1;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 2)
            byte_194 = 1;
        if (sequence_id_13e == 3)
            scale_y_120 = 3.0f;
        break;

    case 854:
        word_360 = 1;
        select_sequence(static_cast<int>(params_35c[2]));
        break;

    case 855:
        word_360 = 1;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 1) {
            field_378 = random_float(5) + 10.0f;
            float const scaled_random = random_float(10) * 0.01f;
            field_37c = scaled_random + 0.6f;
        }
        if (sequence_id_13e == 2) {
            float const scaled_random = random_float(10) * 0.1f;
            scale_y_120 = scaled_random + 1.0f;
            scale_x_11c = static_cast<float>(mt19937_next_u32()) + 0.75f;
        }
        break;

    case 856:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 1) {
            rotation_12c = random_float(360);
            float const scaled_random = random_float(10) * 0.1f;
            float const scale = scaled_random + 0.5f;
            scale_x_11c = scale;
            scale_y_120 = scale;
            motion_004.set_components(params_35c[0], params_35c[1]);
            field_378 = 3.0f - random_float(6);
        }
        if (sequence_id_13e == 2) {
            rotation_12c = params_35c[0];
            field_378 = 0.2f;
            float const scaled_x = random_float(15) * 0.1f;
            scale_x_11c = scaled_x + 0.5f;
            float const scaled_y = random_float(5) * 0.1f;
            scale_y_120 = scaled_y + 0.1f;
            replace_auxiliary(991);
            aux_154->scale_x_f8 = 10.0f;
            aux_154->scale_y_fc = 10.0f;
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = y_f0;
            aux_154->facing_104 = facing_104;
        }
        if (sequence_id_13e == 4)
            byte_194 = 1;
        break;

    case 857:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0)
            byte_194 = 1;
        if (sequence_id_13e == 4) {
            rotation_12c = random_float(360);
            float const scaled_random = random_float(100) * 0.01f;
            float const scale = scaled_random + 0.5f;
            scale_x_11c = scale;
            scale_y_120 = scale;
            motion_004.set_components(params_35c[0], params_35c[1]);
            field_378 = static_cast<float>(5.0 - random_float(10));
        }
        break;

    case 858:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            field_37c = 15.0f;
            field_380 = 45.0f;
        }
        if (sequence_id_13e == 4) {
            rotation_12c = random_float(360);
            float const scaled_random = random_float(100) * 0.01f;
            float const scale = scaled_random + 0.5f;
            scale_x_11c = scale;
            scale_y_120 = scale;
            motion_004.set_components(params_35c[0], params_35c[1]);
            field_378 = static_cast<float>(5.0 - random_float(10));
        }
        if (sequence_id_13e == 5) {
            field_124 = random_float(60) - 30.0f;
            field_128 = random_float(60) - 30.0f;
            rotation_12c = random_float(360);
            field_378 = random_float(11) - 5.0f;
            field_37c = random_float(11) - 5.0f;
            field_380 = random_float(11) - 5.0f;
            scale_y_120 = scale_x_11c = random_float(15) * 0.1f + 1.0f;
        }
        if (sequence_id_13e == 6) {
            field_378 = 10.0f;
            rotation_12c = params_35c[0];
            field_124 = 70.0f;
        }
        if (sequence_id_13e == 7) {
            rotation_12c = params_35c[0];
            field_124 = 70.0f;
        }
        if (sequence_id_13e == 8) {
            scale_x_11c = 3.0f;
            scale_y_120 = 6.0f;
        }
        if (sequence_id_13e == 9)
            field_124 = 70.0f;
        if (sequence_id_13e == 10)
            scale_y_120 = scale_x_11c = random_float(125) * 0.01f + 0.75f;
        break;

    case 862:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 2) {
            field_378 = random_float(9) - 4.0f;
            rotation_12c = random_float(360);
            scale_y_120 = scale_x_11c = random_float(50) * 0.01f + 0.75f;
        }
        break;

    case 899:
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        byte_1a1 = 1;
        if (sequence_id_13e == 1)
            velocity_y_f8 = 4.0f;
        if (sequence_id_13e == 4) {
            rotation_12c = random_float(360);
            field_124 = static_cast<float>(facing_104) * params_35c[0];
            field_128 = static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(30) + 50));
        }
        break;

    case 900:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0 || sequence_id_13e == 1) {
            velocity_y_f8 = 0.0f;
            rotation_12c = params_35c[0];
        }
        if (sequence_id_13e == 2) {
            byte_194 = 1;
            rotation_12c = params_35c[0];
        }
        if (sequence_id_13e == 5) {
            rotation_12c = random_float(360);
            float const scale = random_float(50) * 0.01f + 0.75f;
            scale_x_11c = scale;
            scale_y_120 = scale;
            field_37c = random_float(50) * 0.1f - 2.5f;
        }
        break;

    case 901:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 1) {
            rotation_12c = random_float(360);
            float const scaled_random = static_cast<float>(random_float(10) * 0.1f);
            float const scale = scaled_random + 0.5f;
            scale_x_11c = scale;
            scale_y_120 = scale;
            motion_004.set_components(params_35c[0], params_35c[1]);
            field_378 = static_cast<float>(3.0 - random_float(6));
        }
        if (sequence_id_13e == 2)
            rotation_12c = params_35c[0];
        if (sequence_id_13e == 3) {
            double const horizontal_random = random_float(80) - 40.0;
            field_124 = static_cast<float>(
                horizontal_random * static_cast<double>(facing_104));
            field_128 = static_cast<float>(random_float(80) - 40.0);
            byte_194 = 1;
        }
        if (sequence_id_13e == 4) {
            double const horizontal_random = random_float(80) - 40.0;
            field_124 = static_cast<float>(
                horizontal_random * static_cast<double>(facing_104));
            field_128 = static_cast<float>(random_float(80) - 40.0);
            byte_194 = 1;
        }
        if (sequence_id_13e == 6) {
            switch (g_match_identifier) {
            case 3:
                word_36e = 15;
                word_370 = 12;
                break;
            case 2:
                word_36e = 20;
                word_370 = 10;
                break;
            case 1:
                word_36e = 25;
                word_370 = 7;
                break;
            case 0:
                word_36e = 30;
                word_370 = 4;
                break;
            default:
                break;
            }
        }
        if (sequence_id_13e == 7) {
            byte_194 = 1;
            rotation_12c = params_35c[0];
        }
        break;

    case 902:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 1) {
            rotation_12c = random_float(360);
            float const scaled_random = random_float(100) * 0.01f;
            float const scale = scaled_random + 0.5f;
            scale_x_11c = scale;
            scale_y_120 = scale;
            motion_004.set_components(params_35c[0], params_35c[1]);
            unsigned int const decay_roll =
                static_cast<unsigned int>(selector_random_roll(6));
            field_378 = 3.0f - static_cast<float>(decay_roll);
            byte_194 = 1;
        }
        if (sequence_id_13e == 2) {
            rotation_12c = params_35c[0];
            field_378 = 0.2f;
            float const scaled_x = random_float(15) * 0.1f;
            scale_x_11c = scaled_x + 0.5f;
            float const scaled_y = random_float(5) * 0.1f;
            scale_y_120 = scaled_y + 0.1f;
            replace_auxiliary(991);
            aux_154->scale_x_f8 = 10.0f;
            aux_154->scale_y_fc = 10.0f;
            aux_154->x_e8 = x_ec;
            aux_154->y_ec = y_f0;
            aux_154->facing_104 = facing_104;
        }
        if (sequence_id_13e == 4)
            byte_194 = 1;
        if (sequence_id_13e == 6)
            byte_194 = 1;
        if (sequence_id_13e == 10) {
            rotation_12c = random_float(360);
            float const scaled_random = random_float(100) * 0.01f;
            float const scale = scaled_random + 0.5f;
            scale_x_11c = scale;
            scale_y_120 = scale;
            motion_004.set_components(params_35c[0], params_35c[1]);
            unsigned int const decay_roll =
                static_cast<unsigned int>(selector_random_roll(10));
            field_378 = 5.0f - static_cast<float>(decay_roll);
            byte_194 = 1;
        }
        break;

    case 930:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            rotation_12c = params_35c[0];
            scale_x_11c = 20.0f;
            scale_y_120 = 0.1f;
        }
        if (sequence_id_13e == 2) {
            rotation_12c = params_35c[0];
            motion_004.set_components(params_35c[0], params_35c[1]);
            byte_194 = 1;
        }
        if (sequence_id_13e == 3) {
            rotation_12c = params_35c[0];
            motion_004.set_components(params_35c[0], params_35c[1]);
            byte_194 = 1;
        }
        if (sequence_id_13e == 6)
            field_378 = 0.5f;
        break;

    case 980:
        continue_action_980();
        break;

    case 999:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            velocity_x_f4 = params_35c[0];
            velocity_y_f8 = params_35c[1];
        }
        if (sequence_id_13e == 3)
            velocity_y_f8 = -3.0f;
        break;

    default:
        continue_default_action();
        break;
    }
}

} // namespace th123
