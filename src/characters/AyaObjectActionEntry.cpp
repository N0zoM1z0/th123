#include "characters/AyaObjectActionEntry.hpp"

namespace th123 {

__forceinline static float unsigned_random_as_float(int limit)
{
    return static_cast<float>(
        static_cast<unsigned int>(selector_random_roll(limit)));
}

__forceinline static float unsigned_mt_mod_as_float(unsigned int limit)
{
    return static_cast<float>(mt19937_next_u32() % limit);
}

void AyaObjectEntryView::initialize_action_entry()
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

    float shared_scalar;

    switch (action_id_13c) {
    case 800:
        byte_194 = 1;
        scale_x_11c = 2.0f;
        scale_y_120 = 2.0f;
        rotation_12c = params_35c[0];
        word_36c = 3;
        select_sequence(static_cast<int>(params_35c[2]));
        break;

    case 801:
        byte_194 = 1;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        break;

    case 803: {
        float *const heading = params_35c;
        byte_194 = 1;
        select_sequence(static_cast<int>(heading[2]));
        if (sequence_id_13e == 0)
            byte_194 = 3;
        break;
    }

    case 804:
        byte_194 = 1;
        rotation_12c = params_35c[0];
        break;

    case 807: {
        byte_194 = 1;
        scale_x_11c = 2.0f;
        scale_y_120 = 2.0f;
        rotation_12c = unsigned_mt_mod_as_float(360);
        float *const heading = params_35c;
        field_124 = 65.0f;
        motion_004.set_components(heading[0], heading[1]);
        select_sequence(static_cast<int>(params_35c[2]));
        break;
    }

    case 810:
        byte_18c = 0;
        scale_x_11c = 1.5f;
        byte_194 = 1;
        scale_y_120 = 1.5f;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        break;

    case 811:
        byte_18c = 4;
        byte_194 = 1;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        break;

    case 812: {
        byte_18c = 8;
        byte_194 = 1;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            rotation_12c = unsigned_random_as_float(20) - 10.0f;
            scale_y_120 = scale_x_11c = unsigned_random_as_float(75) * 0.01f + 1.0f;
        }
        if (sequence_id_13e == 2) {
            rotation_12c = unsigned_random_as_float(20) - 10.0f;
            scale_y_120 = scale_x_11c = unsigned_random_as_float(50) * 0.01f + 0.75f;
        }
        break;
    }

    case 815:
        rotation_12c = params_35c[0];
        break;

    case 816:
        rotation_12c = params_35c[0];
        break;

    case 817: {
        byte_18c = 9;
        select_sequence(static_cast<int>(params_35c[2]));
        switch (sequence_id_13e) {
        case 2: {
            float const scale = unsigned_mt_mod_as_float(10) * 0.1f + 1.0f;
            scale_x_11c = scale;
            scale_y_120 = scale;
            rotation_12c = unsigned_random_as_float(360);
            field_378 = unsigned_random_as_float(20) + 10.0f;
            field_128 = unsigned_random_as_float(25) + 50.0f;
            field_124 = static_cast<float>(facing_104) * params_35c[0];
            break;
        }
        case 0: {
            byte_194 = 1;
            rotation_12c = params_35c[0];
            float payload[3] = {0.0f, 0.0f, 1.0f};
            spawn_unparented(817, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                             reinterpret_cast<const unsigned int *>(payload), 3);
            break;
        }
        }
        break;
    }

    case 820: {
        field_378 = 0.5f;
        byte_18c = 2;
        byte_194 = 1;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 2 || sequence_id_13e == 3) {
            float const scale = unsigned_mt_mod_as_float(50) * 0.01f;
            scale_x_11c = scale;
            scale_y_120 = scale;
            field_124 = unsigned_mt_mod_as_float(60) + 60.0f;
            field_128 = unsigned_mt_mod_as_float(60) - 30.0f;
            rotation_12c = unsigned_mt_mod_as_float(360);
        }
        if (sequence_id_13e == 4 || sequence_id_13e == 5 || sequence_id_13e == 6) {
            rotation_12c = params_35c[0];
        }
        break;
    }

    case 821: {
        byte_18c = 6;
        byte_194 = 1;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 1) {
            if (static_cast<unsigned int>(selector_random_roll(100)) <= 49u)
                field_37c = 1.0f;
            else
                field_37c = -1.0f;
        }
        if (sequence_id_13e == 3) {
            velocity_x_f4 = params_35c[1];
            velocity_y_f8 = 0.0f;
        }
        if (sequence_id_13e == 5)
            field_124 = 80.0f;
        if (sequence_id_13e == 6) {
            field_124 = 80.0f;
            alpha_113 = 0x80;
        }
        break;
    }

    case 822: {
        byte_18c = 10;
        select_sequence(static_cast<int>(params_35c[2]));
        switch (sequence_id_13e) {
        case 2: {
            float const scale = unsigned_mt_mod_as_float(10) * 0.1f + 1.0f;
            scale_x_11c = scale;
            scale_y_120 = scale;
            rotation_12c = unsigned_random_as_float(360);
            field_378 = unsigned_random_as_float(20) + 10.0f;
            field_128 = unsigned_random_as_float(25) + 50.0f;
            field_124 = static_cast<float>(facing_104) * params_35c[0];
            break;
        }
        case 0: {
            byte_194 = 1;
            rotation_12c = params_35c[0];
            float payload[3] = {0.0f, 0.0f, 1.0f};
            spawn_unparented(822, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                             reinterpret_cast<const unsigned int *>(payload), 3);
            break;
        }
        }
        break;
    }

    case 825:
        byte_18c = 3;
        byte_194 = 1;
        select_sequence(static_cast<int>(params_35c[2]));
        break;

    case 826: {
        byte_18c = 7;
        byte_194 = 1;
        if (owner_398->skill_level_6ab == 3)
            byte_194 = 2;
        if (owner_398->skill_level_6ab >= 4)
            byte_194 = 3;
        field_378 = 0.3f;
        scale_x_11c = 0.25f;
        scale_y_120 = 0.25f;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 1) {
            field_124 = params_35c[0];
            field_128 = params_35c[1];
        }
        break;
    }

    case 827: {
        byte_18c = 11;
        byte_194 = 1;
        scale_x_11c = 0.25f;
        scale_y_120 = 0.25f;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            scale_x_11c = 2.0f;
            scale_y_120 = 2.0f;
        }
        if (sequence_id_13e == 1) {
            motion_004.set_components(params_35c[0], params_35c[1]);
            rotation_12c = unsigned_random_as_float(360);
            scale_y_120 = scale_x_11c = unsigned_random_as_float(50) * 0.01f + 0.75f;
        }
        if (sequence_id_13e == 2 || sequence_id_13e == 4) {
            rotation_12c = unsigned_random_as_float(360);
            scale_y_120 = scale_x_11c = unsigned_random_as_float(50) * 0.01f + 0.75f;
        }
        if (sequence_id_13e == 3) {
            velocity_y_f8 = -20.0f;
            rotation_12c = unsigned_random_as_float(360);
            scale_y_120 = scale_x_11c = unsigned_random_as_float(50) * 0.01f + 0.75f;
        }
        break;
    }

    case 850:
        byte_194 = 1;
        scale_x_11c = 1.0f;
        scale_y_120 = 2.0f;
        velocity_x_f4 = 10.0f;
        break;

    case 851:
        byte_194 = 1;
        scale_x_11c = 1.2f;
        scale_y_120 = 1.2f;
        break;

    case 852: {
        byte_194 = 1;
        float scale = unsigned_random_as_float(50) * 0.01f + 1.0f;
        scale_x_11c = scale;
        scale_y_120 = scale;
        rotation_12c = unsigned_random_as_float(360);
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 1) {
            scale = unsigned_random_as_float(100) * 0.01f + 1.0f;
            scale_x_11c = scale;
            scale_y_120 = scale;
        }
        if (sequence_id_13e > 1)
            motion_004.set_components(params_35c[0], params_35c[1]);
        if (sequence_id_13e == 2)
            field_378 = unsigned_random_as_float(20) - 10.0f;
        if (sequence_id_13e == 3)
            field_378 = unsigned_random_as_float(14) - 7.0f;
        break;
    }

    case 853: {
        field_378 = 0.5f;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0)
            word_360 = 1;
        if (sequence_id_13e == 2 || sequence_id_13e == 3) {
            word_360 = 1;
            float const scale = unsigned_mt_mod_as_float(50) * 0.01f;
            scale_x_11c = scale;
            scale_y_120 = scale;
            field_124 = unsigned_mt_mod_as_float(60) + 60.0f;
            field_128 = unsigned_mt_mod_as_float(60) - 30.0f;
            rotation_12c = unsigned_mt_mod_as_float(360);
        }
        if (sequence_id_13e == 4 || sequence_id_13e == 6)
            motion_004.set_components(params_35c[0], params_35c[1]);
        if (sequence_id_13e == 4 || sequence_id_13e == 5 || sequence_id_13e == 6 || sequence_id_13e == 7) {
            scale_x_11c = unsigned_random_as_float(35) * 0.01f + 0.85f;
            byte_194 = 1;
            rotation_12c = params_35c[0];
        }
        if (sequence_id_13e == 8)
            rotation_12c = 180.0f;
        if (sequence_id_13e == 9) {
            byte_194 = 1;
            rotation_12c = params_35c[0];
            scale_y_120 = scale_x_11c = unsigned_random_as_float(50) * 0.01f + 1.25f;
        }
        if (sequence_id_13e == 12)
            byte_194 = 1;
        if (sequence_id_13e == 13 || sequence_id_13e == 14) {
            rotation_12c = params_35c[0];
            scale_y_120 = scale_x_11c = unsigned_random_as_float(50) * 0.01f + 0.75f;
        }
        break;
    }

    case 854:
        byte_194 = 1;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        break;

    case 855:
        byte_194 = 7;
        velocity_x_f4 = 30.0f;
        scale_x_11c = 2.0f;
        scale_y_120 = 2.0f;
        break;

    case 856: {
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 1 || sequence_id_13e == 2 || sequence_id_13e == 3) {
            if (sequence_id_13e == 1) {
                replace_secondary(991, 100.0f, 10, 1, 2);
                AyaFighterView *const target = target_170;
                float const dx = (target->x_ec - x_ec) * static_cast<float>(facing_104);
                params_35c[0] = -atan2_degrees((target->y_f0 + 100.0f) - y_f0, dx);
                if (params_35c[0] > 10.0f)
                    params_35c[0] = 10.0f;
                if (params_35c[0] < -10.0f)
                    params_35c[0] = -10.0f;
            } else {
                scale_x_11c = 2.0f;
                scale_y_120 = unsigned_random_as_float(8) * 0.1f + 0.25f;
            }
            rotation_12c = params_35c[0];
            byte_194 = 1;
            motion_004.set_components(params_35c[0], params_35c[1]);
        }
        if (sequence_id_13e == 4)
            byte_194 = 1;
        if (sequence_id_13e == 5) {
            scale_y_120 = 30.0f;
            rotation_12c = params_35c[0];
            motion_004.set_components(params_35c[0], params_35c[1]);
        }
        if (sequence_id_13e == 6) {
            byte_194 = 1;
            scale_x_11c = 2.0f;
            scale_y_120 = 2.0f;
        }
        break;
    }

    case 857:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 1 || sequence_id_13e == 2) {
            motion_004.set_components(params_35c[0], params_35c[1]);
            rotation_12c = unsigned_random_as_float(360);
            scale_y_120 = scale_x_11c = unsigned_random_as_float(10) * 0.1f + 0.75f;
            field_378 = unsigned_random_as_float(40) * 0.1f - 2.0f;
            alpha_113 = 0;
        }
        break;

    case 858:
        byte_194 = 1;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 1) {
            motion_004.set_components(params_35c[0], params_35c[1]);
        }
        break;

    case 861:
        byte_194 = 10;
        field_378 = 0.3f;
        scale_x_11c = 0.25f;
        scale_y_120 = 0.25f;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 1) {
            field_124 = params_35c[0];
            field_128 = params_35c[1];
        }
        break;

    case 862: {
        scale_x_11c = 3.0f;
        scale_y_120 = 2.0f;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[1]));
        break;
    }

    case 900: {
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            float payload[3] = {0.0f, 0.0f, 1.0f};
            spawn_parented(900, x_ec, y_f0 + 100.0f,
                           static_cast<unsigned char>(facing_104), 1,
                           reinterpret_cast<const unsigned int *>(payload), 3);
            byte_194 = 1;
        }
        if (sequence_id_13e == 1) {
            scale_x_11c = 3.0f;
            scale_y_120 = 2.0f;
        }
        if (sequence_id_13e == 3) {
            scale_x_11c = 2.0f;
            scale_y_120 = 2.0f;
            byte_194 = 1;
            rotation_12c = params_35c[0];
        }
        if (sequence_id_13e == 5) {
            velocity_x_f4 = 30.0f;
            velocity_y_f8 = -2.0f;
        }
        break;
    }

    case 901: {
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            rotation_12c = params_35c[0];
            field_378 = params_35c[0];
            field_37c = 270.0f;
            byte_194 = 1;
        }
        if (sequence_id_13e == 1)
            rotation_12c = params_35c[0];
        if (sequence_id_13e == 2)
            rotation_12c = params_35c[0];
        if (sequence_id_13e == 3) {
            rotation_12c = params_35c[0];
            byte_194 = 1;
        }
        break;
    }

    case 902:
        byte_194 = 1;
        scale_x_11c = 1.0f;
        scale_y_120 = 2.0f;
        velocity_x_f4 = params_35c[1];
        break;

    case 903: {
        select_sequence(static_cast<int>(params_35c[2]));
        short const sequence = sequence_id_13e;
        if (sequence == 1 || sequence == 2 || sequence == 3) {
            byte_194 = 1;
            rotation_12c = params_35c[0];
        }
        if (sequence == 4 || sequence == 5)
            alpha_113 = 0;
        if (sequence == 6) {
            rotation_12c = params_35c[0];
            shared_scalar = unsigned_random_as_float(50) * 0.01f;
            scale_x_11c = shared_scalar + 1.0f;
            shared_scalar = unsigned_random_as_float(50) * 0.01f;
            scale_y_120 = shared_scalar + 1.0f;
        }
        if (sequence_id_13e == 7) {
            byte_194 = 1;
            motion_004.set_components(params_35c[0], params_35c[1]);
            field_378 = -5.0f - unsigned_random_as_float(50) * 0.1f;
        }
        break;
    }

    case 980:
        continue_action_980();
        break;

    case 990:
    case 998:
        rotation_12c = 0.0f;
        field_128 = 60.0f;
        break;

    case 997:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            velocity_x_f4 = 30.0f;
            velocity_y_f8 = 15.0f;
        }
        break;

    default:
        continue_default_action();
        break;
    }
}

} // namespace th123
