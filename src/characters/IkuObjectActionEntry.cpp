// JP1.10a 0x006A8AA0: IkuObject primary slot +0x3C action entry initializer.
#include "characters/IkuObjectActionEntry.hpp"

namespace th123 {

#define SKILL (*reinterpret_cast<signed char *>(owner_398 + 0x6AF))
#define SKILL_6AD (*reinterpret_cast<signed char *>(owner_398 + 0x6AD))
#define MOTION reinterpret_cast<IkuEntryMotionView *>(reinterpret_cast<unsigned char *>(this) + 4)
#define SELECT() select_sequence(static_cast<int>(parameters_35c[2]))
#define MOVE() MOTION->set_components(parameters_35c[0], parameters_35c[1])
#define SPAWN(a, x, y, layer) spawn_parented(a, x, y, facing_104, layer, reinterpret_cast<const unsigned *>(payload), 3)
#define SPAWN_N(a, x, y, layer, n) spawn_parented(a, x, y, facing_104, layer, reinterpret_cast<const unsigned *>(payload), n)
#define UNSPAWN(a) spawn_unparented(a, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3)
#define UNSPAWN_N(a, n) spawn_unparented(a, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), n)

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

void IkuObjectEntryView::initialize_action_entry() {
    velocity_x_f4 = 0;
    velocity_y_f8 = 0;
    field_378 = 0;
    field_37c = 0;
    field_380 = 0;
    field_384 = 0;
    field_394 = 0;
    field_388 = 0;
    field_396 = 0;
    phase_index_194 = 0;
    field_198 = 1.0f;
    field_36c = 0;
    field_36e = 0;
    field_370 = 0;
    field_372 = 0;
    field_374 = 0;
    word_1a2 = 0;
    switch (action_id_13c) {
    case 800:
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        SELECT();
        break;

    case 801: {
        float payload[3];
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 0)
            phase_index_194 = 3;
        if (sequence_id_13e == 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            phase_index_194 = 1;
            SPAWN(801, x_ec, y_f0, 1);
        }
        if (sequence_id_13e == 4) {
            field_36c = 255;
            replace_secondary(991, 32, 30, 1, 2);
        }
        if (sequence_id_13e == 5) {
            phase_index_194 = 1;
            MOVE();
        }
        if (sequence_id_13e == 6)
            field_120 = 0.5f;
        break;
    }

    case 802: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            payload[0] = -20;
            payload[1] = 0;
            payload[2] = 3;
            phase_index_194 = 3;
            SPAWN(802, x_ec, y_f0, 1);
        }
        if (sequence_id_13e == 2) {
            field_12c = parameters_35c[0];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        if (sequence_id_13e == 3) {
            field_124 = static_cast<signed char>(facing_104) * parameters_35c[0];
            field_128 = 70;
        }
        if (sequence_id_13e == 4) {
            field_128 = 70;
            field_12c = parameters_35c[0];
            field_124 = static_cast<signed char>(facing_104) * -20.0;
        }
        if (sequence_id_13e == 5) {
            field_12c = parameters_35c[0];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        break;
    }

    case 810:
        field_11c = 2;
        field_18c = 0;
        field_120 = 0.75f;
        break;

    case 811:
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 0)
            field_360 = 1;
        break;

    case 812:
        field_12c = parameters_35c[0];
        phase_index_194 = 3;
        field_18c = 2;
        SELECT();
        field_378 = 1000;
        if (sequence_id_13e == 2)
            phase_index_194 = 1;
        break;

    case 813: {
        float payload[3];
        field_12c = parameters_35c[0];
        phase_index_194 = 1;
        field_18c = 3;
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 6) {
            payload[0] = random_float(360);
            payload[1] = 0;
            payload[2] = 1;
            UNSPAWN(813);
        }
        if (sequence_id_13e == 7) {
            field_12c = random_float(360);
            field_120 = field_11c = static_cast<float>(random_float(5) * static_cast<double>(0.1f) + 1.25);
        }
        break;
    }

    case 815:
        field_18c = 4;
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 3) {
            phase_index_194 = 4;
            if (*reinterpret_cast<signed char *>(owner_398 + 0x6A8) >= 3)
                phase_index_194 = 5;
        }
        if (sequence_id_13e == 1 || sequence_id_13e == 4) {
            phase_index_194 = 5;
            if (*reinterpret_cast<signed char *>(owner_398 + 0x6A8) >= 3)
                phase_index_194 = 6;
        }
        if (sequence_id_13e == 2) {
            field_12c = parameters_35c[0];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        break;

    case 816: {
        float payload[3];
        field_18c = 5;
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 6) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            phase_index_194 = 1;
            SPAWN(816, x_ec, y_f0, 1);
        }
        if (sequence_id_13e == 2) {
            field_12c = parameters_35c[0];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        if (sequence_id_13e == 3)
            field_128 = 70;
        if (sequence_id_13e == 4) {
            field_128 = 70;
            field_12c = parameters_35c[0];
            velocity_x_f4 = -4;
        }
        if (sequence_id_13e == 5) {
            field_12c = parameters_35c[0];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        break;
    }

    case 817: {
        float payload[3];
        field_18c = 6;
        SELECT();
        if (sequence_id_13e == 0)
            field_378 = 0.5f;
        if (sequence_id_13e == 1) {
            phase_index_194 = 1;
            field_120 = 5;
            field_11c = 2;
        }
        if (sequence_id_13e == 2) {
            phase_index_194 = 1;
            field_120 = 4;
        }
        if (sequence_id_13e == 3)
            field_378 = 0.5f;
        if (sequence_id_13e == 6) {
            field_120 = 30;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 9;
            SPAWN(817, x_ec, 0, -1);
        }
        if (sequence_id_13e == 9)
            alpha_113 = 0;
        break;
    }

    case 818: {
        float payload[3];
        field_18c = 7;
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            velocity_x_f4 = parameters_35c[0];
            velocity_y_f8 = parameters_35c[1];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 1;
            SPAWN(818, x_ec, y_f0, 1);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(818);
        }
        if (sequence_id_13e == 1) {
            field_36c = 255;
            replace_secondary(990, 15, 30, 1, 2);
        }
        if (sequence_id_13e == 2) {
            float scale = random_float(5) * static_cast<double>(0.1f);
            field_120 = field_11c = static_cast<float>(scale + 0.75);
        }
        if (sequence_id_13e == 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            UNSPAWN(818);
        }
        if (sequence_id_13e == 4) {
            float scale = random_float(10) * static_cast<double>(0.01f);
            field_378 = scale + 0.25;
            field_124 = random_float(120) - 60.0;
            field_128 = random_float(120) - 60.0;
        }
        break;
    }

    case 820:
        field_18c = 8;
        SELECT();
        break;

    case 821: {
        float payload[4];
        field_18c = 9;
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 1;
            UNSPAWN_N(821, 3);
            payload[3] = random_float(360);
            for (float n = 0; n < 12; n += 1.0) {
                payload[0] = random_float(20) + n * 30.0;
                payload[1] = random_float(10) + 17.5;
                payload[2] = 2;
                UNSPAWN_N(821, 4);
            }
            if (SKILL_6AD >= 4) {
                payload[0] = 0;
                payload[1] = 0;
                payload[2] = 6;
                UNSPAWN_N(821, 3);
            }
        }
        if (sequence_id_13e == 1)
            field_12c = random_float(360);
        if (sequence_id_13e == 2) {
            setup_ribbon_arc(parameters_35c[0], parameters_35c[1], parameters_35c[3], 1.0f, 0.25f);
            parameters_35c[0] = field_38c;
            parameters_35c[1] = field_390;
        }
        if (sequence_id_13e == 4)
            field_120 = field_11c = 2;
        if (sequence_id_13e == 5)
            field_120 = field_11c = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 0.5);
        break;
    }

    case 822: {
        float payload[4];
        field_12c = parameters_35c[0];
        SELECT();
        field_18c = 10;
        if (sequence_id_13e == 1) {
            setup_hitbox_bounds(0, 0, 0, 64);
            field_11c = 1;
            phase_index_194 = 99;
            field_120 = 0;
            if (parent_39c) {
                attach_parent_link(parent_39c);
            } else {
                payload[0] = parameters_35c[0] + 180.0;
                payload[1] = parameters_35c[1];
                payload[2] = 1;
                payload[3] = 180;
                SPAWN_N(822, x_ec, y_f0, 1, 4);
            }
        }
        if (sequence_id_13e == 3) {
            field_11c = random_float(10) * static_cast<double>(0.1f) + 1.0;
            field_120 = random_float(10) * static_cast<double>(0.1f) + 1.0;
        }
        break;
    }

    case 823: {
        float payload[3];
        field_12c = parameters_35c[0];
        field_18c = 11;
        SELECT();
        if (sequence_id_13e == 2) {
            field_11c = 0;
            phase_index_194 = 2;
            if (SKILL >= 2)
                phase_index_194 = 3;
            if (SKILL >= 4)
                phase_index_194 = 4;
            payload[0] = 0;
            payload[1] = 1;
            payload[2] = 0;
            SPAWN(823, x_ec, y_f0, 1);
            payload[0] = 0;
            payload[1] = -1;
            payload[2] = 0;
            SPAWN(823, x_ec, y_f0, 1);
        }
        if (sequence_id_13e == 3) {
            float scale = random_float(5) * static_cast<double>(0.1f);
            field_120 = field_11c = static_cast<float>(scale + 0.75);
        }
        break;
    }

    case 850:
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 0)
            phase_index_194 = 3;
        if (sequence_id_13e == 1) {
            field_378 = x_ec;
            field_37c = y_f0;
            field_380 = 1;
        }
        if (sequence_id_13e == 3) {
            float scale = random_float(10) * static_cast<double>(0.1f);
            field_120 = field_11c = static_cast<float>(scale + 0.5);
        }
        if (sequence_id_13e == 4)
            field_378 = 1;
        if (sequence_id_13e == 5) {
            field_12c = random_float(360);
            field_120 = field_11c = static_cast<float>(random_float(60) * static_cast<double>(0.01f) + 1.0);
        }
        break;

    case 851:
        field_11c = 2;
        field_120 = 0.75f;
        break;

    case 852: {
        float payload[3];
        phase_index_194 = 1;
        SELECT();
        field_378 = 1000;
        if (sequence_id_13e == 2)
            phase_index_194 = 1;
        if (sequence_id_13e == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            UNSPAWN(852);
        }
        break;
    }

    case 853:
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            field_11c = 0;
            field_120 = 0;
        }
        if (sequence_id_13e == 1)
            field_120 = 4;
        if (sequence_id_13e == 2) {
            field_378 = 1;
            phase_index_194 = 26;
        }
        break;

    case 856: {
        float payload[3];
        field_12c = parameters_35c[0];
        phase_index_194 = 1;
        SELECT();
        if (sequence_id_13e == 0) {
            payload[0] = random_float(360);
            payload[1] = 0;
            payload[2] = 1;
            UNSPAWN(856);
        }
        break;
    }

    case 857:
        field_360 = 1;
        SELECT();
        if (sequence_id_13e == 1) {
            field_120 = field_11c = static_cast<float>(random_float(5) * static_cast<double>(0.1f) + 0.5);
            field_12c = random_float(360);
            field_128 = random_float(90) - 45.0;
            field_124 = random_float(90) - 45.0;
        }
        break;

    case 858:
        SELECT();
        if (sequence_id_13e == 1) {
            field_120 = field_11c = static_cast<float>(random_float(5) * static_cast<double>(0.1f) + 0.5);
            field_12c = random_float(360);
            field_128 = random_float(90) - 45.0;
            field_124 = random_float(90) - 45.0;
        }
        break;

    case 859: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 1) {
            phase_index_194 = 1;
            field_120 = 4;
        }
        if (sequence_id_13e == 2) {
            phase_state_190 = 0;
            phase_index_194 = 1;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            SPAWN(859, x_ec, stage_height(), -1);
            payload[2] = 5;
            SPAWN(859, x_ec, y_f0, 1);
            payload[2] = 6;
            SPAWN(859, x_ec, y_f0, 1);
            payload[2] = 9;
            SPAWN(859, x_ec, y_f0, -1);
        }
        if (sequence_id_13e == 3)
            alpha_113 = 0;
        if (sequence_id_13e == 4) {
            float scale = random_float(50) * static_cast<double>(0.01f);
            field_120 = field_11c = static_cast<float>(scale + 0.5);
        }
        if (sequence_id_13e == 7) {
            float scale = random_float(50) * static_cast<double>(0.01f);
            field_120 = field_11c = static_cast<float>(scale + 0.5);
            field_12c = random_float(360);
            phase_index_194 = 1;
        }
        break;
    }

    case 860:
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            field_378 = x_ec;
            field_37c = y_f0;
            field_380 = 45;
            field_384 = parameters_35c[0];
            MOVE();
        }
        if (sequence_id_13e == 2)
            phase_index_194 = 1;
        if (sequence_id_13e == 3) {
            float scale = random_float(10) * static_cast<double>(0.1f);
            field_120 = field_11c = static_cast<float>(scale + 0.5);
        }
        if (sequence_id_13e == 4) {
            field_11c = 0;
            field_120 = 0;
        }
        if (sequence_id_13e == 6)
            phase_index_194 = 1;
        break;

    case 861: {
        float payload[3];
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            payload[0] = parameters_35c[0] + 162.0;
            payload[1] = 0;
            payload[2] = 2;
            SPAWN(861, x_ec, y_f0, 1);
            field_378 = 8;
        }
        if (sequence_id_13e == 2) {
            field_11c = 0;
            phase_index_194 = 99;
        }
        if (sequence_id_13e == 3) {
            float scale = random_float(5) * static_cast<double>(0.1f);
            field_120 = field_11c = static_cast<float>(scale + 0.75);
        }
        if (sequence_id_13e == 4) {
            for (float n = 0; n < 5; n += 1.0) {
                payload[0] = n * 72.0 - 90.0;
                payload[1] = 0;
                payload[2] = 0;
                SPAWN(861, x_ec, y_f0, 1);
            }
            MOVE();
        }
        break;
    }

    case 898:
        SELECT();
        if (sequence_id_13e == 1) {
            field_11c = 2;
            field_120 = 2;
        }
        break;

    case 899:
        field_12c = parameters_35c[0];
        if (parameters_35c[2] > 0.0f)
            SELECT();
        break;

    case 900: {
        float payload[3];
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 2) {
            field_11c = 0;
            payload[0] = 0;
            payload[1] = 1;
            payload[2] = 0;
            phase_index_194 = 4;
            SPAWN(900, x_ec, y_f0, 1);
            payload[0] = 0;
            payload[1] = -1;
            payload[2] = 0;
            SPAWN(900, x_ec, y_f0, 1);
        }
        if (sequence_id_13e == 3) {
            float scale = random_float(5) * static_cast<double>(0.1f);
            field_120 = field_11c = static_cast<float>(scale + 0.75);
        }
        if (sequence_id_13e == 4) {
            field_120 = 4;
            phase_index_194 = 1;
            field_11c = 0.25f;
        }
        if (sequence_id_13e == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            SPAWN(900, x_ec, y_f0, 1);
        }
        if (sequence_id_13e == 7)
            phase_index_194 = 1;
        break;
    }

    case 910: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 1) {
            phase_index_194 = 1;
            field_120 = 4;
        }
        if (sequence_id_13e == 2)
            field_378 = 0.5f;
        if (sequence_id_13e == 4) {
            field_120 = 30;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(910, x_ec, 0, -1);
        }
        if (sequence_id_13e == 6)
            alpha_113 = 0;
        if (sequence_id_13e == 7) {
            float scale = random_float(50) * static_cast<double>(0.01f);
            field_120 = field_11c = static_cast<float>(scale + 0.5);
            field_12c = random_float(360);
            phase_index_194 = 1;
        }
        break;
    }

    case 920: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 1) {
            phase_index_194 = 1;
            field_120 = 4;
        }
        if (sequence_id_13e == 2) {
            phase_index_194 = 1;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            SPAWN(920, x_ec, stage_height(), -1);
            payload[2] = 5;
            SPAWN(920, x_ec, y_f0, 1);
            payload[2] = 6;
            SPAWN(920, x_ec, y_f0, 1);
            payload[2] = 9;
            SPAWN(920, x_ec, y_f0, -1);
        }
        if (sequence_id_13e == 3)
            alpha_113 = 0;
        if (sequence_id_13e == 4) {
            float scale = random_float(50) * static_cast<double>(0.01f);
            field_120 = field_11c = static_cast<float>(scale + 0.5);
        }
        if (sequence_id_13e == 7) {
            float scale = random_float(50) * static_cast<double>(0.01f);
            field_120 = field_11c = static_cast<float>(scale + 0.5);
            field_12c = random_float(360);
            phase_index_194 = 1;
        }
        break;
    }

    case 930:
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 0)
            phase_index_194 = 1;
        if (sequence_id_13e == 2) {
            phase_index_194 = 1;
            field_12c += 90.0;
            field_11c = 15;
            field_120 = 0;
        }
        break;

    case 980:
        continue_action_980();
        break;

    case 995:
        field_134 = 1;
        if (parameters_35c[2] > 0.0f)
            SELECT();
        if (sequence_id_13e == 1) {
            float scale = random_float(10) * static_cast<double>(0.1f);
            field_120 = field_11c = static_cast<float>(scale + 1.0);
        }
        break;

    case 998:
        field_12c = random_float(360);
        field_128 = 60;
        break;

    default:
        continue_default_action();
        break;
    }
}

#undef UNSPAWN_N
#undef UNSPAWN
#undef SPAWN_N
#undef SPAWN
#undef MOVE
#undef SELECT
#undef MOTION
#undef SKILL_6AD
#undef SKILL

} // namespace th123
