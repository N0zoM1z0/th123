#include "characters/KomachiObjectActionEntry.hpp"

namespace th123 {

#define SELECT() select_sequence(static_cast<int>(params_35c[2]))
#define MOVE() motion_004.set_components(params_35c[0], params_35c[1])
#define SPAWN(a) spawn_unparented(a, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3)

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

void KomachiObjectEntryView::initialize_action_entry() {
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
        byte_194 = 1;
        SELECT();
        break;
    case 801:
        byte_194 = 1;
        SELECT();
        if (sequence_id_13e == 0) {
            replace_secondary(991, 20, 30, 2, 2);
            field_378 = x_ec;
            field_37c = y_f0;
            MOVE();
        }
        if (sequence_id_13e == 1) {
            MOVE();
            rotation_12c = random_float(360);
            scale_x_11c = 1.25f;
            scale_y_120 = 1.25f;
        }
        if (sequence_id_13e == 3)
            rotation_12c = params_35c[0];
        if (sequence_id_13e == 4) {
            field_128 = params_35c[0];
            field_124 = params_35c[1];
        }
        break;
    case 810:
        byte_18c = 0;
        SELECT();
        if (sequence_id_13e == 0)
            byte_194 = 1;
        if (sequence_id_13e == 1 || sequence_id_13e == 4 || sequence_id_13e == 5) {
            byte_194 = 1;
            field_378 = 2;
        }
        if (sequence_id_13e == 2) {
            float scale = static_cast<float>(random_float(15) * static_cast<double>(0.1f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 1.0);
            rotation_12c = random_float(360);
        }
        if (sequence_id_13e == 3) {
            float scale = static_cast<float>(random_float(15) * static_cast<double>(0.1f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 1.0);
            word_36c = static_cast<short>(selector_random_roll(20) + 10);
            rotation_12c = random_float(360);
        }
        break;
    case 811:
        byte_18c = 4;
        byte_194 = 1;
        SELECT();
        break;
    case 812:
        byte_18c = 8;
        SELECT();
        if (sequence_id_13e == 0) {
            byte_194 = 1;
            y_f0 = stage_height();
        }
        if (sequence_id_13e == 1) {
            float scale = static_cast<float>(random_float(15) * static_cast<double>(0.1f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 1.0);
            word_36c = static_cast<short>(selector_random_roll(20) + 10);
            rotation_12c = random_float(360);
        }
        if (sequence_id_13e == 2) {
            byte_194 = 1;
            y_f0 = stage_height();
        }
        if (sequence_id_13e == 3) {
            float scale = static_cast<float>(random_float(15) * static_cast<double>(0.1f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 1.0);
            rotation_12c = random_float(360);
            field_378 = static_cast<float>(random_float(25) * static_cast<double>(0.01f) + 0.25);
        }
        break;
    case 815:
        byte_18c = 1;
        scale_y_120 = scale_x_11c = static_cast<float>(random_float(40) * static_cast<double>(0.01f) + static_cast<double>(0.8f));
        rotation_12c = static_cast<float>(mt19937_next_u32() % 360);
        SELECT();
        word_36c = 0;
        if (sequence_id_13e == 0 || sequence_id_13e == 3) {
            byte_194 = 1;
            MOVE();
        }
        if (sequence_id_13e == 2) {
            MOVE();
            rotation_12c = random_float(360);
            scale_x_11c = 1.25f;
            scale_y_120 = 1.25f;
        }
        break;
    case 817:
        byte_18c = 5;
        SELECT();
        if (sequence_id_13e == 0) {
            double scale = static_cast<float>(random_float(50) * static_cast<double>(0.01f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale + params_35c[0]);
            rotation_12c = random_float(360);
            field_124 = static_cast<float>(random_float(30) - 15.0);
            field_128 = static_cast<float>(random_float(20) + 50.0);
        }
        if (sequence_id_13e == 2) {
            rotation_12c = params_35c[0];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        break;
    case 820: {
        float payload[3];
        byte_18c = 2;
        SELECT();
        if (sequence_id_13e == 0)
            alpha_113 = 0;
        if (sequence_id_13e == 1) {
            for (int n = 12; n != 0; --n) {
                payload[0] = random_float(360);
                payload[1] = static_cast<float>(random_float(30) + 10.0);
                payload[2] = 3;
                SPAWN(820);
            }
        }
        if (sequence_id_13e == 3)
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 0.5);
        if (sequence_id_13e == 4)
            byte_194 = 1;
        if (sequence_id_13e == 5)
            velocity_y_f8 = 4;
        break;
    }
    case 821:
        byte_18c = 6;
        SELECT();
        if (sequence_id_13e == 1) {
            byte_194 = 1;
            field_378 = 1;
        }
        if (sequence_id_13e == 4)
            field_378 = 0.35f;
        if (sequence_id_13e == 2 || sequence_id_13e == 3)
            scale_x_11c = params_35c[0];
        break;
    case 822:
        byte_18c = 10;
        SELECT();
        if (sequence_id_13e == 0) {
            field_378 = static_cast<float>(10.0 - random_float(20));
            rotation_12c = random_float(360);
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 0.5);
            alpha_113 = 0;
        }
        break;
    case 825:
        byte_194 = 1;
        byte_18c = 3;
        SELECT();
        if (sequence_id_13e == 0) {
            replace_secondary(994, 20, 30, 2, 2);
            field_378 = x_ec;
            field_37c = y_f0;
            MOVE();
        }
        word_36c = 0;
        if (sequence_id_13e == 1) {
            MOVE();
            rotation_12c = random_float(360);
            scale_x_11c = 1.25f;
            scale_y_120 = 1.25f;
        }
        if (sequence_id_13e == 3)
            rotation_12c = params_35c[0];
        break;
    case 826:
        byte_194 = 1;
        SELECT();
        if (sequence_id_13e == 1) {
            MOVE();
            rotation_12c = random_float(360);
        }
        if (sequence_id_13e == 3)
            rotation_12c = params_35c[0];
        break;
    case 827:
        byte_18c = 7;
        SELECT();
        if (sequence_id_13e == 0) {
            replace_secondary(993, 20, 30, 2, 2);
            MOVE();
        }
        if (sequence_id_13e == 1) {
            MOVE();
            rotation_12c = random_float(360);
            scale_x_11c = 1.25f;
            scale_y_120 = 1.25f;
        }
        if (sequence_id_13e == 2 || sequence_id_13e == 3)
            byte_194 = 1;
        break;
    case 830: {
        float payload[3];
        byte_18c = 11;
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 4 || sequence_id_13e == 5)
            byte_194 = 1;
        if (sequence_id_13e == 1) {
            MOVE();
            scale_x_11c = 1.55f;
            scale_y_120 = 1.55f;
        }
        if (sequence_id_13e == 2) {
            int count;
            if (params_35c[1] == 0.0f)
                count = (owner_398->skill_level_6af + 1) * 3;
            if (params_35c[1] == 1.0f)
                count = owner_398->skill_level_6af + 1;
            for (int i = 0; i < count; ++i) {
                payload[0] = random_float(360);
                payload[1] = static_cast<float>(random_float(8) + 6.0);
                payload[2] = 1.0f;
                SPAWN(830);
            }
        }
        if (sequence_id_13e == 3) {
            MOVE();
            scale_x_11c = 1.5f;
            scale_y_120 = 1.5f;
        }
        if (sequence_id_13e == 6)
            byte_194 = 1;
        break;
    }
    case 850:
        SELECT();
        if (sequence_id_13e == 1) {
            rotation_12c = random_float(360);
            field_378 = 0.5f;
            MOVE();
            float scale = static_cast<float>(random_float(10) * static_cast<double>(0.1f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 1.0);
        }
        break;
    case 851:
        SELECT();
        if (sequence_id_13e == 1) {
            alpha_113 = 0;
            scale_x_11c = 0.25f;
            scale_y_120 = 0.25f;
        }
        if (sequence_id_13e == 3) {
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 0.5);
            rotation_12c = random_float(360);
            MOVE();
        }
        break;
    case 852:
        byte_194 = 1;
        SELECT();
        if (sequence_id_13e == 0) {
            replace_secondary(991, 20, 30, 2, 2);
            field_378 = x_ec;
            field_37c = y_f0;
            MOVE();
        }
        if (sequence_id_13e == 1) {
            MOVE();
            rotation_12c = random_float(360);
            scale_x_11c = 1.25f;
            scale_y_120 = 1.25f;
        }
        break;
    case 853:
        SELECT();
        if (sequence_id_13e == 0) {
            velocity_x_f4 = params_35c[0];
            byte_194 = 1;
            time_counter_144 = static_cast<short>(selector_random_roll(360));
            float scale = static_cast<float>(random_float(50) * static_cast<double>(0.01f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 1.0);
        }
        if (sequence_id_13e == 3) {
            rotation_12c = random_float(360);
            field_378 = 0.5f;
            MOVE();
            float scale = static_cast<float>(random_float(10) * static_cast<double>(0.1f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 1.0);
        }
        break;
    case 854:
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 1) {
            field_37c = 10;
            velocity_y_f8 = 10;
        }
        if (sequence_id_13e == 2 || sequence_id_13e == 3) {
            rotation_12c = random_float(360);
            field_378 = 0.5f;
            MOVE();
            float scale = static_cast<float>(random_float(10) * static_cast<double>(0.1f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 1.0);
        }
        if (sequence_id_13e == 4) {
            float scale = static_cast<float>(random_float(15) * static_cast<double>(0.1f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 0.5);
        }
        break;
    case 855:
        SELECT();
        if (sequence_id_13e == 0) {
            replace_secondary(993, 20, 30, 2, 2);
            MOVE();
        }
        if (sequence_id_13e == 1) {
            MOVE();
            rotation_12c = random_float(360);
            scale_x_11c = 1.25f;
            scale_y_120 = 1.25f;
        }
        if (sequence_id_13e == 2) {
            byte_194 = 1;
            rotation_12c = params_35c[0];
        }
        break;
    case 856:
        SELECT();
        if (sequence_id_13e == 0) {
            byte_194 = 1;
            velocity_y_f8 = params_35c[1];
        }
        if (sequence_id_13e == 1) {
            float scale = static_cast<float>(random_float(25) * static_cast<double>(0.1f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 1.0);
            word_36c = static_cast<short>(selector_random_roll(20) + 10);
            rotation_12c = random_float(360);
        }
        if (sequence_id_13e == 2)
            field_378 = 1;
        if (sequence_id_13e == 3) {
            float scale = static_cast<float>(random_float(15) * static_cast<double>(0.1f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 1.0);
            word_36c = static_cast<short>(selector_random_roll(20) + 10);
            rotation_12c = random_float(360);
            field_37c = static_cast<float>(random_float(8) - 4.0);
        }
        if (sequence_id_13e == 4)
            field_378 = 0.6f;
        break;
    case 857: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            byte_194 = 1;
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(30) * static_cast<double>(0.01f) + static_cast<double>(0.9f));
        }
        if (sequence_id_13e == 1) {
            MOVE();
            scale_x_11c = 1.5f;
            scale_y_120 = 1.5f;
            field_378 = static_cast<float>(random_float(75) * static_cast<double>(0.01f) + 0.25);
        }
        if (sequence_id_13e == 2) {
            for (int i = 0; i < 7; ++i) {
                payload[0] = random_float(360);
                payload[1] = static_cast<float>(random_float(8) + 6.0);
                payload[2] = 1.0f;
                SPAWN(857);
            }
        }
        if (sequence_id_13e == 3) {
            MOVE();
            scale_x_11c = 1.5f;
            scale_y_120 = 1.5f;
        }
        break;
    }
    case 861:
        SELECT();
        if (sequence_id_13e == 1) {
            byte_194 = 4;
            field_378 = 1;
        }
        if (sequence_id_13e == 4)
            field_378 = 0.5f;
        break;
    case 900:
        SELECT();
        if (sequence_id_13e == 0) {
            alpha_113 = 0;
            field_378 = static_cast<float>(random_float(20) * static_cast<double>(0.1f) + 2.0);
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                field_378 = -field_378;
        }
        if (sequence_id_13e == 1)
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 0.5);
        if (sequence_id_13e == 2)
            byte_194 = 1;
        if (sequence_id_13e == 3)
            rotation_12c = params_35c[0];
        if (sequence_id_13e == 4) {
            byte_194 = 1;
            field_378 = 1;
        }
        if (sequence_id_13e == 5)
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 0.5);
        break;
    case 901:
        SELECT();
        if (sequence_id_13e == 1)
            field_378 = 1;
        if (sequence_id_13e == 2 || sequence_id_13e == 3)
            scale_x_11c = 2;
        if (sequence_id_13e == 4)
            field_378 = 0.6f;
        if (sequence_id_13e == 6) {
            float scale = static_cast<float>(random_float(15) * static_cast<double>(0.1f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 1.0);
            word_36c = static_cast<short>(selector_random_roll(20) + 10);
            rotation_12c = random_float(360);
            field_37c = static_cast<float>(random_float(8) - 4.0);
        }
        if (sequence_id_13e == 7) {
            float scale = static_cast<float>(random_float(25) * static_cast<double>(0.1f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 1.0);
            word_36c = static_cast<short>(selector_random_roll(20) + 10);
            rotation_12c = random_float(360);
        }
        if (sequence_id_13e >= 10 && sequence_id_13e <= 13) {
            byte_194 = 1;
            velocity_y_f8 = params_35c[1];
        }
        break;
    case 902: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            byte_194 = 1;
            rotation_12c = params_35c[0];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            SPAWN(902);
            payload[2] = 3;
            SPAWN(902);
            switch (g_match_identifier) {
            case 2: case 3: word_36c = 480; break;
            case 1: word_36c = 300; break;
            case 0: word_36c = 240; break;
            }
        }
        if (sequence_id_13e == 1) {
            float scale = static_cast<float>(random_float(15) * static_cast<double>(0.1f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale + 1.0);
            word_36c = static_cast<short>(selector_random_roll(20) + 10);
            rotation_12c = random_float(360);
        }
        break;
    }
    case 930: {
        float payload[3];
        byte_18c = 2;
        SELECT();
        if (sequence_id_13e == 0)
            alpha_113 = 0;
        if (sequence_id_13e == 1) {
            for (int n = 12; n != 0; --n) {
                payload[0] = random_float(360);
                payload[1] = static_cast<float>(random_float(30) + 10.0);
                payload[2] = 3;
                SPAWN(930);
            }
        }
        if (sequence_id_13e == 3)
            scale_y_120 = scale_x_11c = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 0.5);
        break;
    }
    case 980:
        continue_action_980();
        break;
    case 999:
        SELECT();
        if (sequence_id_13e == 2) {
            velocity_x_f4 = params_35c[0];
            velocity_y_f8 = params_35c[1];
        }
        break;
    default:
        continue_default_action();
        break;
    }
}

#undef SPAWN
#undef MOVE
#undef SELECT

} // namespace th123
