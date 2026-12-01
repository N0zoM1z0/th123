// JP1.10a 0x00641310: UdongeObject primary slot +0x3C action entry initializer.
#include "characters/UdongeObjectActionEntry.hpp"

namespace th123 {

#define MOTION reinterpret_cast<UdongeEntryMotionView *>(reinterpret_cast<unsigned char *>(this) + 4)
#define SELECT() select_sequence(static_cast<int>(parameters_35c[2]))
#define MOVE() MOTION->set_components(parameters_35c[0], parameters_35c[1])
#define SPAWN(a, l, c) spawn_parented(a, x_ec, y_f0, facing_104, l, reinterpret_cast<const unsigned *>(payload), c)
#define UNSPAWN(a, l, c) spawn_unparented(a, x_ec, y_f0, facing_104, l, reinterpret_cast<const unsigned *>(payload), c)
#define SCALE(n, factor, base) field_120 = field_11c = static_cast<float>(random_float(n) * static_cast<double>(factor) + static_cast<double>(base))
#define ROUND_SCALE(n, factor, base) { float const product = random_float(n) * static_cast<double>(factor); field_120 = field_11c = static_cast<float>(product + static_cast<double>(base)); }

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

void UdongeObjectEntryView::initialize_action_entry() {
    float input_scale;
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
    case 800: {
        float payload[3];
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 4) {
            payload[0] = field_12c;
            payload[1] = 0;
            payload[2] = 3;
            phase_index_194 = 1;
            SPAWN(800, -1, 3);
            replace_secondary(991, 10.0f, 5, 1, 2);
        }
        if (sequence_id_13e == 1) {
            owner_398->dispatch_character_wave_handle(2);
            field_12c = random_float(360);
            SCALE(20, 0.1f, 0.8f);
            for (int n = 0; n < 5; ++n) {
                payload[0] = random_float(360);
                payload[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(15) + 10));
                payload[2] = 2;
                UNSPAWN(800, 1, 3);
            }
        }
        if (sequence_id_13e == 2) {
            SCALE(50, 0.01f, 0.5);
        }
        if (sequence_id_13e == 3)
            field_11c = 2;
        break;
    }

    case 801:
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 7 || sequence_id_13e == 8 || sequence_id_13e == 9)
            phase_index_194 = 1;
        if (sequence_id_13e == 1 || sequence_id_13e == 10 || sequence_id_13e == 12)
            field_120 = field_11c = 0.2f;
        if (sequence_id_13e == 2)
            field_378 = 0.4f;
        if (sequence_id_13e == 3) {
            ROUND_SCALE(100, 0.01f, 1.0);
        }
        if (sequence_id_13e == 5 || sequence_id_13e == 6) {
            field_12c = random_float(360);
            field_124 = 30.0 - random_float(60);
            field_128 = 30.0 - random_float(60);
            field_378 = random_float(8) + 4.0;
            float const product = random_float(8) * static_cast<double>(0.01f);
            field_37c = product + static_cast<double>(0.04f);
            ROUND_SCALE(100, 0.01f, 1.0);
        }
        break;

    case 802:
        SELECT();
        phase_index_194 = 1;
        break;

    case 810:
        field_18c = 0;
        SELECT();
        if (sequence_id_13e == 0) {
            phase_index_194 = 1;
            field_12c = parameters_35c[0];
        }
        if (sequence_id_13e == 1 || sequence_id_13e == 8)
            field_120 = field_11c = 0.2f;
        if (sequence_id_13e == 2) {
            ROUND_SCALE(100, 0.01f, 1.0);
        }
        if (sequence_id_13e == 3) {
            SCALE(40, 0.01f, 0.8f);
            field_12c = random_float(360);
        }
        if (sequence_id_13e == 4) {
            SCALE(40, 0.01f, 0.8f);
            field_124 = parameters_35c[0];
            field_128 = static_cast<float>(static_cast<unsigned>(selector_random_roll(30) + 45));
            field_12c = random_float(360);
        }
        if (sequence_id_13e == 5)
            field_12c = random_float(360);
        if (sequence_id_13e == 7 || sequence_id_13e == 6) {
            field_12c = random_float(360);
            field_124 = 30.0 - random_float(60);
            field_128 = 30.0 - random_float(60);
            field_378 = random_float(8) + 4.0;
            float const product = random_float(15) * static_cast<double>(0.01f);
            field_37c = product + static_cast<double>(0.1f);
            ROUND_SCALE(100, 0.01f, 1.0);
        }
        break;

    case 811:
        field_18c = 4;
        SELECT();
        if (sequence_id_13e == 0) {
            phase_index_194 = 1;
            field_12c = parameters_35c[0];
        }
        if (sequence_id_13e == 1 || sequence_id_13e == 6)
            phase_index_194 = 1;
        if (sequence_id_13e == 3) {
            SCALE(40, 0.01f, 0.8f);
            field_124 = parameters_35c[0];
            field_128 = static_cast<float>(static_cast<unsigned>(selector_random_roll(30) + 45));
            field_12c = random_float(360);
        }
        if (sequence_id_13e == 4)
            field_12c = random_float(360);
        if (sequence_id_13e == 8 || sequence_id_13e == 10 || sequence_id_13e == 11) {
            phase_index_194 = 1;
            field_120 = field_11c = 0.2f;
        }
        if (sequence_id_13e == 9) {
            ROUND_SCALE(100, 0.01f, 1.0);
        }
        break;

    case 812:
        field_18c = 8;
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            MOVE();
        }
        if (sequence_id_13e == 1) {
            phase_index_194 = 1;
            MOVE();
            velocity_x_f4 = velocity_x_f4 * 0.75;
            velocity_y_f8 = velocity_y_f8 - 7.5;
        }
        if (sequence_id_13e == 3)
            phase_index_194 = 1;
        if (sequence_id_13e == 4) {
            SCALE(40, 0.01f, 0.8f);
            field_124 = parameters_35c[0];
            field_128 = static_cast<float>(static_cast<unsigned>(selector_random_roll(30) + 45));
            field_12c = random_float(360);
        }
        if (sequence_id_13e == 5)
            field_12c = random_float(360);
        if (sequence_id_13e == 7) {
            SCALE(40, 0.01f, 0.8f);
            field_12c = random_float(360);
        }
        break;

    case 815: {
        float payload[3];
        field_18c = 1;
        phase_index_194 = 10;
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 4) {
            field_11c = 4;
            field_120 = 3;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            SPAWN(815, 1, 3);
        }
        break;
    }

    case 816:
        field_18c = 5;
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 4) {
            field_11c = 35;
            phase_index_194 = 1;
        }
        if (sequence_id_13e == 1)
            phase_index_194 = 7;
        break;

    case 817:
        field_128 = 60;
        field_18c = 9;
        field_124 = static_cast<signed char>(facing_104) * parameters_35c[0];
        field_18c = 9;
        SELECT();
        if (sequence_id_13e == 0)
            phase_index_194 = 1;
        if (sequence_id_13e == 1)
            phase_index_194 = 3;
        if (sequence_id_13e == 2) {
            field_11c = parameters_35c[3];
            field_120 = parameters_35c[3];
        }
        if (sequence_id_13e == 3) {
            phase_index_194 = 1;
            field_11c = parameters_35c[3];
            field_120 = parameters_35c[3];
        }
        break;

    case 820:
        field_18c = 2;
        SELECT();
        if (sequence_id_13e == 3) {
            field_120 = field_11c = parameters_35c[0] - static_cast<double>(0.3f);
            alpha_113 = 0;
        }
        break;

    case 821:
        field_18c = 6;
        SELECT();
        if (sequence_id_13e == 3) {
            field_120 = field_11c = parameters_35c[0] - static_cast<double>(0.3f);
            alpha_113 = 0;
        }
        break;

    case 822:
        field_18c = 10;
        field_12c = random_float(360);
        SELECT();
        if (sequence_id_13e == 0)
            phase_index_194 = 10;
        if (sequence_id_13e == 1) {
            if (static_cast<unsigned>(selector_random_roll(100)) >= 50)
                field_128 = 180;
            SCALE(60, 0.01f, 0.7f);
        }
        if (sequence_id_13e == 3) {
            float const product1 = random_float(100) * static_cast<double>(0.01f);
            field_11c = product1 + 0.5;
            float const product2 = random_float(50) * static_cast<double>(0.01f);
            field_120 = product2 + 0.5;
        }
        break;

    case 825: {
        float payload[3];
        field_18c = 3;
        field_12c = parameters_35c[0];
        acceleration_y_100 = 0;
        field_374 = (*reinterpret_cast<signed char *>(reinterpret_cast<unsigned char *>(owner_398) + 0x6a7));
        SELECT();
        if (sequence_id_13e == 2) {
            velocity_x_f4 = -4;
            velocity_y_f8 = 13.5f;
            acceleration_y_100 = 0.45f;
        }
        if (sequence_id_13e == 8) {
            payload[0] = field_12c;
            payload[1] = 0;
            payload[2] = 3;
            phase_index_194 = 1;
            SPAWN(800, -1, 3);
        }
        if (sequence_id_13e == 9)
            phase_index_194 = 1;
        if (sequence_id_13e == 10)
            field_120 = field_11c = 0.2f;
        break;
    }

    case 826: {
        float payload[4];
        acceleration_y_100 = 0;
        field_18c = 7;
        SELECT();
        if (sequence_id_13e == 1) {
            phase_index_194 = 1;
            if (parameters_35c[3] == 1.0f) {
                payload[0] = 0;
                payload[1] = 0;
                payload[2] = 1;
                payload[3] = 0;
                spawn_parented(826, x_ec, y_f0, -1, 1,
                               reinterpret_cast<const unsigned *>(payload), 4);
            }
            if (parameters_35c[3] == 2.0f) {
                payload[0] = 45;
                payload[1] = 0;
                payload[2] = 1;
                payload[3] = 0;
                spawn_parented(826, x_ec, y_f0, -1, 1,
                               reinterpret_cast<const unsigned *>(payload), 4);
                payload[0] = -45;
                spawn_parented(826, x_ec, y_f0, 1, 1,
                               reinterpret_cast<const unsigned *>(payload), 4);
                spawn_parented(826, x_ec, y_f0, -1, 1,
                               reinterpret_cast<const unsigned *>(payload), 4);
            }
            if (parameters_35c[3] == 3.0f) {
                payload[0] = 0;
                payload[1] = 0;
                payload[2] = 1;
                payload[3] = 0;
                spawn_parented(826, x_ec, y_f0, -1, 1,
                               reinterpret_cast<const unsigned *>(payload), 4);
                payload[0] = -45;
                spawn_parented(826, x_ec, y_f0, 1, 1,
                               reinterpret_cast<const unsigned *>(payload), 4);
                spawn_parented(826, x_ec, y_f0, -1, 1,
                               reinterpret_cast<const unsigned *>(payload), 4);
                payload[0] = 45;
                spawn_parented(826, x_ec, y_f0, 1, 1,
                               reinterpret_cast<const unsigned *>(payload), 4);
                spawn_parented(826, x_ec, y_f0, -1, 1,
                               reinterpret_cast<const unsigned *>(payload), 4);
            }
            if (parent_39c)
                attach_parent_link(parent_39c);
        }
        if (sequence_id_13e <= 4) {
            field_108 = 0;
            field_10c = 80;
        }
        if (sequence_id_13e == 5)
            field_378 = 0.71f;
        field_12c = -parameters_35c[0] * static_cast<signed char>(facing_104);
        break;
    }

    case 827:
        field_18c = 11;
        SELECT();
        break;

    case 847:
        field_150 = field_158 = owner_398->field_158;
        alpha_113 = 0;
        refresh_frame_state();
        field_360 = 1;
        byte_1ac = 0;
        facing_104 = owner_398->facing_104;
        x_ec = parameters_35c[1] * static_cast<signed char>(facing_104) + owner_398->x_ec;
        y_f0 = owner_398->y_f0;
        attach_parent_link(owner_398);
        break;

    case 848:
        SELECT();
        if (sequence_id_13e <= 2)
            set_sequence_frame(static_cast<short>(parameters_35c[1]));
        if (sequence_id_13e == 3) {
            velocity_x_f4 = 12;
            velocity_y_f8 = 7;
        }
        if (sequence_id_13e == 5) {
            velocity_x_f4 = parameters_35c[0];
            velocity_y_f8 = parameters_35c[1];
        }
        break;

    case 849:
        SELECT();
        break;

    case 850: {
        float payload[3];
        field_128 = 60;
        SELECT();
        if (sequence_id_13e == 0) {
            phase_index_194 = 5;
            payload[1] = 0;
            payload[2] = 1;
            for (float n = 0; n < 4; n += 1.0) {
                payload[0] = n * 90.0;
                SPAWN(850, 1, 3);
            }
        }
        if (sequence_id_13e == 2) {
            field_11c = parameters_35c[3];
            field_120 = parameters_35c[3];
        }
        break;
    }

    case 852:
        SELECT();
        if (sequence_id_13e == 0) {
            phase_index_194 = 1;
            field_12c = parameters_35c[0];
        }
        if (sequence_id_13e == 1)
            field_120 = field_11c = 0.2f;
        if (sequence_id_13e == 2) {
            ROUND_SCALE(100, 0.01f, 1.0);
        }
        if (sequence_id_13e == 3) {
            SCALE(40, 0.01f, 0.8f);
            field_12c = random_float(360);
        }
        if (sequence_id_13e == 4) {
            SCALE(40, 0.01f, 0.8f);
            field_124 = parameters_35c[0];
            field_128 = static_cast<float>(static_cast<unsigned>(selector_random_roll(30) + 45));
            field_12c = random_float(360);
        }
        if (sequence_id_13e == 5)
            field_12c = random_float(360);
        break;

    case 853: {
        float payload[3];
        field_128 = 60;
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 3) {
            payload[1] = 0;
            payload[2] = 1;
            payload[0] = 0;
            phase_index_194 = 1;
            SPAWN(853, 1, 3);
        }
        if (sequence_id_13e == 2) {
            field_11c = parameters_35c[3];
            field_120 = parameters_35c[3];
        }
        break;
    }

    case 854: {
        float payload[3];
        phase_index_194 = 99;
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            SPAWN(854, 1, 3);
            payload[0] = parameters_35c[0];
            payload[1] = 0.2f;
            payload[2] = 4;
            SPAWN(854, 1, 3);
        }
        if (sequence_id_13e == 3)
            field_120 = field_11c = 2;
        if (sequence_id_13e == 4)
            field_120 = field_11c = 0.5f;
        break;
    }

    case 855:
        phase_index_194 = 1;
        SELECT();
        break;

    case 856: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            phase_index_194 = 1;
            UNSPAWN(856, 1, 3);
        }
        if (sequence_id_13e == 2)
            field_378 = 0.3f;
        if (sequence_id_13e >= 3 && sequence_id_13e <= 6) {
            field_12c = random_float(360);
            field_378 = 3.0 - random_float(6);
            ROUND_SCALE(10, 0.1f, 0.5);
            MOVE();
        }
        if (sequence_id_13e == 7) {
            ROUND_SCALE(10, 0.1f, 0.5);
        }
        if (sequence_id_13e == 8) {
            ROUND_SCALE(4, 0.1f, 0.8f);
            field_12c = random_float(360);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        break;
    }

    case 857: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            phase_index_194 = 1;
            UNSPAWN(857, 1, 3);
            for (int n = 0; n < 6; ++n) {
                payload[0] = random_float(360);
                payload[1] = 0;
                payload[2] = 12;
                UNSPAWN(857, 1, 3);
            }
        }
        if (sequence_id_13e == 2)
            field_378 = 0.4f;
        if (sequence_id_13e >= 3 && sequence_id_13e <= 6) {
            field_12c = random_float(360);
            field_378 = 3.0 - random_float(6);
            ROUND_SCALE(10, 0.1f, 0.5);
            MOVE();
        }
        if (sequence_id_13e == 7) {
            ROUND_SCALE(10, 0.1f, 0.5);
        }
        if (sequence_id_13e == 8) {
            ROUND_SCALE(4, 0.1f, 0.8f);
            field_12c = random_float(360);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                field_37c = 1;
            else
                field_37c = -1;
        }
        if (sequence_id_13e == 9)
            phase_index_194 = 1;
        if (sequence_id_13e == 10) {
            field_12c = parameters_35c[0];
            field_128 = 75;
        }
        if (sequence_id_13e == 11)
            field_12c = random_float(360);
        if (sequence_id_13e == 12) {
            field_12c = parameters_35c[0];
            float const product1 = random_float(5) * static_cast<double>(0.1f);
            field_11c = product1 + 1.0;
            float const product2 = random_float(10) * static_cast<double>(0.1f);
            field_120 = product2 + 1.0;
        }
        break;
    }

    case 858:
        SELECT();
        switch (sequence_id_13e) {
        case 0:
            MOVE();
            return;
        case 1:
            return;
        case 2:
            field_12c = random_float(360);
            SCALE(50, 0.01f, 1.0);
            field_378 = random_float(20) * static_cast<double>(0.1f) - 1.0;
            return;
        case 3:
            field_11c = 3;
            alpha_113 = 0;
            field_120 = 3;
            return;
        }
        break;

    case 859: {
        float payload[3];
        SELECT();
        switch (sequence_id_13e) {
        case 0:
            field_12c = random_float(360);
            break;
        case 1:
            field_12c = random_float(360);
            SCALE(50, 0.01f, 1.0);
            field_128 = random_float(60) - 30.0;
            field_124 = random_float(60) - 30.0;
            if (static_cast<unsigned>(selector_random_roll(100)) >= 50)
                field_128 = field_128 + 180.0;
            break;
        case 3:
            SCALE(100, 0.01f, 1.0);
            field_12c = random_float(360);
            break;
        case 4:
            alpha_113 = (*reinterpret_cast<signed char *>(reinterpret_cast<unsigned char *>(owner_398) + 0x8a0)) * 60;
            break;
        case 5:
            field_11c = 0.05f;
            break;
        case 6:
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            phase_index_194 = 1;
            UNSPAWN(859, 1, 3);
            UNSPAWN(859, 1, 3);
            UNSPAWN(859, 1, 3);
            for (float n = 0; n < 4; ++n) {
                float const angle = random_float(40) - n * 60.0 - 20.0;
                for (input_scale = 0; input_scale < 8; ++input_scale) {
                    payload[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) + static_cast<double>(angle) - 15.0;
                    payload[1] = random_float(6) + input_scale * 7.0 + 12.0;
                    payload[2] = 10;
                    UNSPAWN(859, 1, 3);
                }
            }
            break;
        case 7:
            field_12c = random_float(360);
            SCALE(50, 0.01f, 1.0);
            field_128 = random_float(60) - 30.0;
            field_124 = random_float(60) - 30.0;
            if (static_cast<unsigned>(selector_random_roll(100)) >= 50)
                field_128 = field_128 + 180.0;
            break;
        case 10:
            SCALE(10, 0.1f, 1.0);
            field_12c = random_float(360);
            field_378 = 20.0 - random_float(10);
            break;
        }
        break;
    }

    case 860: {
        float payload[3];
        field_12c = random_float(360);
        SELECT();
        if (sequence_id_13e == 0) {
            phase_index_194 = 7;
            payload[0] = 0;
            payload[1] = 0.4f;
            payload[2] = 2;
            UNSPAWN(860, 1, 3);
        }
        if (sequence_id_13e == 1) {
            replace_secondary_ext(991, 1, 5.0f, 120, 1, 2);
            field_36c = 255;
        }
        if (sequence_id_13e == 3) {
            float const product1 = random_float(100) * static_cast<double>(0.01f);
            field_11c = product1 + 0.5;
            float const product2 = random_float(50) * static_cast<double>(0.01f);
            field_120 = product2 + 0.5;
        }
        break;
    }

    case 861:
        SELECT();
        if (sequence_id_13e == 3) {
            field_120 = field_11c = parameters_35c[0] - 1.0;
            alpha_113 = 0;
        }
        break;

    case 900: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            phase_index_194 = 1;
            field_12c = parameters_35c[0];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            UNSPAWN(900, 1, 3);
        }
        if (sequence_id_13e == 1)
            field_120 = field_11c = 0.2f;
        if (sequence_id_13e == 2) {
            ROUND_SCALE(100, 0.01f, 1.0);
        }
        if (sequence_id_13e == 3) {
            SCALE(40, 0.01f, 0.8f);
            field_12c = random_float(360);
        }
        if (sequence_id_13e == 4) {
            SCALE(40, 0.01f, 0.8f);
            field_124 = parameters_35c[0];
            field_128 = static_cast<float>(static_cast<unsigned>(selector_random_roll(30) + 45));
            field_12c = random_float(360);
        }
        if (sequence_id_13e == 5)
            field_12c = random_float(360);
        if (sequence_id_13e == 7 || sequence_id_13e == 6) {
            field_12c = random_float(360);
            field_124 = 30.0 - random_float(60);
            field_128 = 30.0 - random_float(60);
            field_378 = random_float(8) + 4.0;
            float const product = random_float(15) * static_cast<double>(0.01f);
            field_37c = product + static_cast<double>(0.1f);
            ROUND_SCALE(100, 0.01f, 1.0);
        }
        if (sequence_id_13e == 8) {
            field_12c = random_float(360);
            field_378 = random_float(10) - 5.0;
        }
        break;
    }

    case 910: {
        float payload[3];
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 1) {
            owner_398->dispatch_character_wave_handle(2);
            field_12c = random_float(360);
            SCALE(20, 0.1f, 0.8f);
            for (int n = 0; n < 5; ++n) {
                payload[0] = random_float(360);
                payload[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(15) + 10));
                payload[2] = 2;
                UNSPAWN(800, 1, 3);
            }
        }
        if (sequence_id_13e == 2) {
            SCALE(50, 0.01f, 0.5);
        }
        if (sequence_id_13e == 3)
            field_11c = 2;
        if (sequence_id_13e == 4) {
            payload[0] = field_12c;
            payload[1] = 0;
            payload[2] = 3;
            phase_index_194 = 0;
            SPAWN(910, -1, 3);
            payload[2] = 1;
            UNSPAWN(910, -1, 3);
            alpha_113 = 128;
        }
        break;
    }

    case 911:
        SELECT();
        if (sequence_id_13e == 0) {
            field_37c = -atan2_degrees(static_cast<float>(peer_170->y_f0 + 100.0 - y_f0), static_cast<float>((peer_170->x_ec - x_ec) * static_cast<signed char>(facing_104)));
        }
        if (sequence_id_13e == 3) {
            field_12c = random_float(360);
            field_120 = field_11c = parameters_35c[0] - static_cast<double>(0.3f);
            alpha_113 = 0;
        }
        break;

    case 912:
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 4)
            field_11c = 35;
        break;

    case 920: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 1) {
            MOVE();
            alpha_113 = 192;
        }
        if (sequence_id_13e == 14) {
            owner_398->dispatch_character_wave_handle(2);
            field_12c = parameters_35c[0];
            MOVE();
            payload[0] = field_12c;
            payload[1] = 0;
            payload[2] = 15;
            phase_index_194 = 1;
            UNSPAWN(920, 1, 3);
            payload[0] = field_12c;
            payload[1] = 0;
            payload[2] = 17;
            SPAWN(920, -1, 3);
        }
        if (sequence_id_13e == 15) {
            field_12c = random_float(360);
            SCALE(20, 0.1f, 0.8f);
            for (int n = 0; n < 2; ++n) {
                payload[0] = random_float(360);
                payload[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(15) + 10));
                payload[2] = 16;
                UNSPAWN(920, 1, 3);
            }
        }
        if (sequence_id_13e == 16) {
            SCALE(50, 0.01f, 0.5);
        }
        if (sequence_id_13e == 17)
            field_11c = 2;
        break;
    }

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

#undef ROUND_SCALE
#undef SCALE
#undef UNSPAWN
#undef SPAWN
#undef MOVE
#undef SELECT
#undef MOTION

} // namespace th123
