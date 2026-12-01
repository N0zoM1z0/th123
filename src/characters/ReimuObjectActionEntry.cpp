// JP1.10a 0x004BAD30: ReimuObject primary slot +0x3C action entry initializer.
#include "characters/ReimuObjectActionEntry.hpp"

namespace th123 {

__forceinline static float unsigned_random_as_float(int limit) {
    return static_cast<float>(static_cast<unsigned int>(selector_random_roll(limit)));
}

void ReimuObjectEntryView::initialize_action_entry() {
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
        if (params_35c[2] > 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        return;
    case 801:
        byte_194 = 3;
        if (params_35c[3] != 0.0f)
            byte_194 = 6;
        scale_x_11c = 0.0f;
        scale_y_120 = 0.0f;
        rotation_12c = params_35c[0];
        if (params_35c[2] > 0.0f) {
            select_sequence(static_cast<int>(params_35c[2]));
            scale_x_11c = 1.0f;
            scale_y_120 = 1.0f;
        }
        return;
    case 804:
        byte_194 = 5;
        rotation_12c = params_35c[0];
        if (params_35c[2] > 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        return;
    case 807:
        velocity_x_f4 = 20.0f;
        byte_194 = 1;
        scale_x_11c = 1.5f;
        scale_y_120 = 1.5f;
        rotation_12c = 0.0f;
        field_124 = 75.0f;
        if (params_35c[2] > 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        return;
    case 808:
        scale_x_11c = 2.5f;
        byte_194 = 1;
        scale_y_120 = 2.5f;
        rotation_12c = 0.0f;
        field_124 = 75.0f;
        if (params_35c[2] > 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        return;
    case 810:
        byte_18c = 0;
        byte_194 = 2;
        scale_x_11c = 0.0f;
        scale_y_120 = 0.0f;
        rotation_12c = params_35c[0];
        if (params_35c[2] > 0.0f) {
            select_sequence(static_cast<int>(params_35c[2]));
            scale_x_11c = 1.0f;
            scale_y_120 = 1.0f;
        }
        return;
    case 811:
        byte_18c = 4;
        rotation_12c = params_35c[0];
        if (params_35c[2] > 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            byte_194 = 6;
            if (owner_398->skill_6a8 >= 3)
                byte_194 = 7;
            if (owner_398->skill_6a8 >= 4)
                byte_194 = 8;
            float payload[3] = {rotation_12c, 0.0f, 1.0f};
            spawn_parented(811, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
            field_378 = 1.0f;
        }
        if (sequence_id_13e == 4) {
            scale_x_11c = unsigned_random_as_float(20) * 0.01f + 1.0f;
            scale_y_120 = unsigned_random_as_float(20) * 0.01f + 1.0f;
        }
        return;
    case 812:
        byte_18c = 8;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            byte_194 = 1;
            scale_x_11c = 0.0f;
            scale_y_120 = 0.0f;
        }
        if (sequence_id_13e == 2) {
            byte_194 = 1;
            field_378 = 13.0f;
        }
        return;
    case 815:
        byte_18c = 1;
        rotation_12c = -params_35c[0];
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 3) {
            byte_194 = 2;
            if (owner_398->skill_6a5 >= 1)
                byte_194 = 3;
            if (owner_398->skill_6a5 >= 4)
                byte_194 = 4;
        }
        return;
    case 816:
        byte_18c = 5;
        rotation_12c = params_35c[0];
        if (params_35c[2] > 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            alpha_113 = 0;
            velocity_x_f4 = -30.0f;
        }
        if (sequence_id_13e == 4) {
            alpha_113 = 0;
            motion_004.set_components(params_35c[0], params_35c[1]);
        }
        if (sequence_id_13e == 8) {
            field_124 = 80.0f;
            alpha_113 = 0;
        }
        return;
    case 817:
        byte_18c = 9;
        if (params_35c[2] > 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            float payload[3] = {0.0f, 0.0f, 2.0f};
            spawn_parented(817, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
        }
        if (sequence_id_13e == 3)
            field_378 = 255.0f;
        if (sequence_id_13e == 4) {
            int_190 = 0;
            field_378 = 1.0f;
            byte_194 = 5;
        }
        if (sequence_id_13e == 8) {
            float const scale = unsigned_random_as_float(5) * 0.1f + 0.5f;
            scale_x_11c = scale;
            scale_y_120 = scale;
            field_378 = unsigned_random_as_float(10) + 5.0f;
            field_37c = unsigned_random_as_float(5) + 4.0f;
            if (static_cast<unsigned int>(selector_random_roll(100)) <= 50)
                field_37c = -field_37c;
            rotation_12c = unsigned_random_as_float(360);
        }
        if (sequence_id_13e == 9) {
            velocity_x_f4 = params_35c[1];
            float payload[3] = {0.0f, 0.0f, 2.0f};
            spawn_parented(817, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
        }
        return;
    case 820:
        rotation_12c = params_35c[0];
        if (params_35c[2] > 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        return;
    case 821:
        byte_194 = 1;
        rotation_12c = params_35c[0];
        if (params_35c[2] > 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        return;
    case 822:
        byte_18c = 10;
        rotation_12c = params_35c[0];
        if (params_35c[2] > 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0)
            byte_194 = owner_398->skill_6ae >= 4;
        if (sequence_id_13e == 1)
            alpha_113 = 0;
        if (sequence_id_13e == 4) {
            rotation_12c = unsigned_random_as_float(360);
            float const scale = unsigned_random_as_float(100) * 0.01f + 0.5f;
            scale_x_11c = scale;
            scale_y_120 = scale;
            field_378 = unsigned_random_as_float(20) - 10.0f;
        }
        if (sequence_id_13e == 5 || sequence_id_13e == 6) {
            float const scaled_y = unsigned_random_as_float(40) * 0.1f;
            velocity_y_f8 = scaled_y + 2.0f;
            scale_y_120 = scale_x_11c = unsigned_random_as_float(50) * 0.01f + 0.5f;
        }
        return;
    case 825:
        byte_194 = 1;
        rotation_12c = -params_35c[0];
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        return;
    case 826:
        byte_194 = 1;
        rotation_12c = -params_35c[0];
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        return;
    case 827:
        byte_18c = 11;
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0 || sequence_id_13e == 2) {
            float const s = params_35c[1];
            byte_194 = 4;
            scale_y_120 = scale_x_11c = s;
        }
        return;
    case 848:
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 3 || sequence_id_13e == 4) {
            field_124 = static_cast<float>(35 * facing_104);
            field_128 = 75.0f;
        }
        return;
    case 850:
        word_36c = 1;
        byte_194 = 1;
        scale_x_11c = 0.1f;
        scale_y_120 = 0.1f;
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        return;
    case 851:
        byte_194 = 99;
        if (params_35c[0] != 0.0f)
            select_sequence(static_cast<int>(params_35c[0]));
        return;
    case 852:
        byte_194 = 5;
        scale_x_11c = 2.0f;
        scale_y_120 = 2.0f;
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        return;
    case 853:
        scale_x_11c = 0.1f;
        word_36c = 1;
        scale_y_120 = 0.1f;
        word_36e = 1500;
        byte_194 = 1;
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        return;
    case 854:
        if (params_35c[0] != 0.0f)
            select_sequence(static_cast<int>(params_35c[0]));
        if (sequence_id_13e == 0) {
            scale_x_11c = 0.0f;
            scale_y_120 = 0.0f;
            float payload[1] = {3.0f};
            byte_194 = 5;
            spawn_unparented(854, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 1);
        }
        return;
    case 855:
        scale_x_11c = 0.0f;
        scale_y_120 = 0.0f;
        return;
    case 856:
        if (params_35c[0] != 0.0f)
            select_sequence(static_cast<int>(params_35c[0]));
        if (sequence_id_13e == 0)
            byte_194 = 99;
        if (sequence_id_13e == 2)
            byte_194 = 1;
        return;
    case 857:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            rotation_12c = unsigned_random_as_float(360);
            float payload[3] = {static_cast<float>(params_35c[0] - 135.0), 0.0f, 3.0f};
            spawn_parented(857, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
        }
        if (sequence_id_13e == 3) {
            rotation_12c = params_35c[0];
            scale_y_120 = 0.1f;
            if (related_39c)
                setup_hitbox_bounds(0.0f, 0.0f, lookup_orientation_cosine_int_deg(90) * related_39c->field_378 * 2.0f, 128.0f);
        }
        return;
    case 858:
        byte_194 = 2;
        rotation_12c = params_35c[1];
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0)
            replace_secondary(992, 60.0f, 20, 1, 2);
        return;
    case 859:
        scale_x_11c = 1.5f;
        byte_194 = 99;
        scale_y_120 = 1.5f;
        return;
    case 866:
        word_360 = 1;
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        switch (sequence_id_13e) {
        case 2:
            rotation_12c = unsigned_random_as_float(360);
            break;
        }
        return;
    case 869:
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        word_360 = 1;
        switch (sequence_id_13e) {
        case 0:
            field_378 = 0.2f;
            field_37c = 360.0f;
            field_380 = 10.0f;
            break;
        case 2:
            rotation_12c = unsigned_random_as_float(360);
            break;
        case 3:
            rotation_12c = params_35c[0];
            motion_004.set_components(params_35c[0], params_35c[1]);
            byte_194 = 1;
            break;
        case 5:
            field_378 = 10.0f - unsigned_random_as_float(20);
            scale_y_120 = unsigned_random_as_float(10) * 0.1f + 0.5f;
            scale_y_120 = unsigned_random_as_float(10) * 0.1f + 0.5f;
            break;
        }
        return;
    case 890:
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        return;
    case 891: {
        float const speed = static_cast<float>(static_cast<float>(mt19937_next_u32() % 20) + 40.0);
        params_35c[1] = speed;
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        return;
    }
    case 900:
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        switch (sequence_id_13e) {
        case 0: {
            rotation_12c = params_35c[0];
            field_378 = static_cast<float>(unsigned_random_as_float(225) * static_cast<double>(0.01f) + 0.75);
            float payload[3] = {0.0f, 0.0f, 1.0f};
            spawn_parented(900, x_ec, y_f0, facing_104, -1, reinterpret_cast<const unsigned *>(payload), 3);
            break;
        }
        case 2: case 5: case 6:
            rotation_12c = params_35c[0];
            byte_194 = 8;
            switch (g_match_identifier) {
            case 3: word_36c = 360; break;
            case 2: word_36c = 300; break;
            case 1: word_36c = 240; break;
            case 0: word_36c = 180; break;
            }
            break;
        case 3:
            rotation_12c = params_35c[0];
            break;
        }
        return;
    case 901: {
        scale_x_11c = 2.5f;
        byte_194 = 1;
        scale_y_120 = 2.5f;
        float rate;
        switch (g_match_identifier) {
        case 3: rate = 5.0f; break;
        case 2: rate = 3.5f; break;
        case 1: rate = 2.0f; break;
        case 0: rate = 1.0f; break;
        }
        aim_towards_target(0.0f, rate, 100.0f);
        rotation_12c = 0.0f;
        if (params_35c[2] > 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        return;
    }
    case 902:
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        switch (sequence_id_13e) {
        case 0: case 1:
            field_378 = 1.0f;
            break;
        case 2: {
            rotation_12c = params_35c[0];
            motion_004.set_components(params_35c[0], params_35c[1]);
            float payload[3] = {0.0f, 0.0f, 3.0f};
            byte_194 = 1;
            spawn_unparented(902, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
            break;
        }
        }
        return;
    case 903:
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        switch (sequence_id_13e) {
        case 0: case 1: case 2:
            scale_y_120 = scale_x_11c = unsigned_random_as_float(10) * 0.1f + 1.0f;
            byte_194 = 1;
            break;
        case 3: case 4: case 5:
            scale_y_120 = scale_x_11c = unsigned_random_as_float(15) * 0.1f + 0.5f;
            rotation_12c = unsigned_random_as_float(360);
            break;
        }
        return;
    case 904:
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        switch (sequence_id_13e) {
        case 0: case 1: case 2:
            scale_y_120 = scale_x_11c = unsigned_random_as_float(10) * 0.1f + 1.0f;
            byte_194 = 1;
            break;
        case 3: case 4: case 5:
            scale_y_120 = scale_x_11c = unsigned_random_as_float(15) * 0.1f + 0.5f;
            rotation_12c = unsigned_random_as_float(360);
            break;
        }
        return;
    case 905:
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        switch (sequence_id_13e) {
        case 0:
            field_378 = 1.0f;
            break;
        case 2:
            rotation_12c = params_35c[0];
            break;
        case 3:
            rotation_12c = params_35c[0];
            break;
        case 4:
            rotation_12c = params_35c[0];
            params_35c[0] = -atan2_degrees(
                static_cast<float>((target_170->y_f0 + 100.0) - y_f0),
                static_cast<float>(facing_104) * (target_170->x_ec - x_ec));
            byte_194 = 1;
            break;
        case 5:
            rotation_12c = params_35c[0];
            break;
        }
        return;
    case 906:
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        switch (sequence_id_13e) {
        case 0:
            field_378 = 1.0f;
            break;
        case 2:
            rotation_12c = params_35c[0];
            break;
        case 3:
            rotation_12c = params_35c[0];
            break;
        case 4:
            alpha_113 = 0;
            rotation_12c = params_35c[0];
            break;
        case 5:
            rotation_12c = params_35c[0];
            break;
        }
        return;
    case 907:
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        switch (sequence_id_13e) {
        case 0:
            field_378 = 1.0f;
            break;
        case 2:
            rotation_12c = params_35c[0];
            break;
        case 3:
            rotation_12c = params_35c[0];
            break;
        case 4:
            rotation_12c = params_35c[0];
            motion_004.set_components(params_35c[0], params_35c[1]);
            byte_194 = 1;
            break;
        }
        return;
    case 908:
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        switch (sequence_id_13e) {
        case 0:
            field_378 = 1.0f;
            break;
        case 2:
            rotation_12c = params_35c[0];
            break;
        case 3:
            rotation_12c = params_35c[0];
            break;
        case 4:
            byte_194 = 1;
            rotation_12c = params_35c[0];
            break;
        case 5:
            byte_194 = 1;
            rotation_12c = params_35c[0];
            break;
        case 6:
            byte_194 = 1;
            rotation_12c = params_35c[0];
            break;
        case 7:
            byte_194 = 1;
            rotation_12c = params_35c[0];
            break;
        case 8:
            rotation_12c = params_35c[0];
            break;
        case 9:
            rotation_12c = params_35c[0];
            break;
        }
        return;
    case 910:
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e <= 2) {
            word_36c = 1;
            scale_y_120 = scale_x_11c = 0.1f;
            word_36e = 1500;
            byte_194 = 1;
        }
        if (sequence_id_13e >= 3 && sequence_id_13e <= 5) {
            switch (g_match_identifier) {
            case 3: word_370 = 8; word_374 = 400; break;
            case 2: word_370 = 6; word_374 = 500; break;
            case 1: word_370 = 4; word_374 = 500; break;
            case 0: word_370 = 2; word_374 = 600; break;
            }
        }
        if (sequence_id_13e == 15 || sequence_id_13e == 16 || sequence_id_13e == 17) {
            byte_194 = 1;
            rotation_12c = params_35c[0];
            motion_004.set_components(params_35c[0], params_35c[1]);
            scale_y_120 = scale_x_11c = static_cast<float>(unsigned_random_as_float(4) * static_cast<double>(0.1f) + static_cast<double>(0.8f));
        }
        return;
    case 920:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            rotation_12c = unsigned_random_as_float(360);
            float payload[3] = {static_cast<float>(params_35c[0] - 135.0), 0.0f, 3.0f};
            spawn_parented(920, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
            field_384 = x_ec;
            field_388 = y_f0;
        }
        if (sequence_id_13e == 3) {
            rotation_12c = params_35c[0];
            scale_y_120 = 0.1f;
            if (related_39c)
                setup_hitbox_bounds(0.0f, 0.0f, lookup_orientation_cosine_int_deg(90) * related_39c->field_378 * 2.0f, 128.0f);
        }
        return;
    case 922:
        if (params_35c[2] != 0.0f)
            select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e <= 3) {
            rotation_12c = params_35c[0];
            byte_194 = 1;
            scale_y_120 = scale_x_11c = static_cast<float>(unsigned_random_as_float(40) * static_cast<double>(0.01f) + static_cast<double>(0.8f));
            switch (g_match_identifier) {
            case 3: word_36e = selector_random_roll(80) + 80; break;
            case 2: word_36e = selector_random_roll(60) + 60; break;
            case 1: word_36e = selector_random_roll(40) + 40; break;
            case 0: word_36e = selector_random_roll(20) + 20; break;
            }
        }
        if (sequence_id_13e == 15 || sequence_id_13e == 16 || sequence_id_13e == 17) {
            byte_194 = 1;
            rotation_12c = params_35c[0];
            motion_004.set_components(params_35c[0], params_35c[1]);
            scale_y_120 = scale_x_11c = static_cast<float>(unsigned_random_as_float(4) * static_cast<double>(0.1f) + static_cast<double>(0.8f));
        }
        return;
    case 930:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            switch (g_match_identifier) {
            case 3: byte_194 = 7; break;
            case 2: byte_194 = 6; break;
            case 1: byte_194 = 4; break;
            case 0: byte_194 = 3; break;
            }
        }
        if (sequence_id_13e == 3) {
            switch (g_match_identifier) {
            case 3: byte_194 = 7; break;
            case 2: byte_194 = 6; break;
            case 1: byte_194 = 4; break;
            case 0: byte_194 = 3; break;
            }
            motion_004.set_components(params_35c[0], params_35c[1]);
        }
        return;
    case 931:
    case 932:
    case 933:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            switch (g_match_identifier) {
            case 3: byte_194 = 99; break;
            case 2: byte_194 = 99; break;
            case 1: byte_194 = 99; break;
            case 0: byte_194 = 99; break;
            }
        }
        return;
    case 951:
        field_108 = -45.0f;
        field_10c = 45.0f;
        return;
    case 970:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e <= 2) {
            rotation_12c = unsigned_random_as_float(360);
            field_378 = static_cast<float>(unsigned_random_as_float(12) - 6.0);
            scale_y_120 = scale_x_11c = static_cast<float>(unsigned_random_as_float(15) * static_cast<double>(0.1f) + 0.5);
            field_37c = facing_104 * owner_398->frame_data_158->offset_x_98 + owner_398->x_ec;
            field_380 = owner_398->y_f0 - owner_398->frame_data_158->offset_y_9c;
        }
        return;
    case 971:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            scale_y_120 = scale_x_11c = static_cast<float>(unsigned_random_as_float(10) * static_cast<double>(0.1f) + 0.75);
            rotation_12c = unsigned_random_as_float(360);
            motion_004.set_components(params_35c[0], params_35c[1]);
        }
        if (sequence_id_13e == 1) {
            scale_y_120 = scale_x_11c = static_cast<float>(unsigned_random_as_float(10) * static_cast<double>(0.1f) + 0.75);
            rotation_12c = unsigned_random_as_float(360);
        }
        return;
    case 980:
        continue_action_980();
        return;
    case 998:
        rotation_12c = 0.0f;
        field_128 = 60.0f;
        return;
    case 999:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 4) {
            velocity_x_f4 = params_35c[0];
            velocity_y_f8 = params_35c[1];
        }
        return;
    default:
        continue_default_action();
        return;
    }
}

} // namespace th123
