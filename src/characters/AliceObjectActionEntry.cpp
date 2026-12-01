// JP1.10a 0x0053CE80: AliceObject primary slot +0x3C action entry initializer.
#include "characters/AliceObjectActionEntry.hpp"
#include <math.h>

namespace th123 {

#define SELECT() select_sequence(static_cast<int>(parameters_35c[2]))
#define MOVE() motion_004.set_components(parameters_35c[0], parameters_35c[1])
#define SPAWN(a, l, c) spawn_parented(a, x_ec, y_f0, facing_104, l, reinterpret_cast<const unsigned *>(payload), c)
#define UNSPAWN(a, l, c) spawn_unparented(a, x_ec, y_f0, facing_104, l, reinterpret_cast<const unsigned *>(payload), c)
#define AIM() { \
    field_12c = -atan2_degrees(static_cast<float>(peer_170->y_f0 + 100.0 - y_f0), static_cast<float>(peer_170->x_ec - x_ec)); \
    field_378 = (linked_object_39c->x_ec - x_ec) * (linked_object_39c->x_ec - x_ec); \
    field_37c = (linked_object_39c->y_f0 - y_f0) * (linked_object_39c->y_f0 - y_f0); \
    float const distance = static_cast<float>(sqrt(field_37c + field_378)); \
    field_380 = distance; \
    field_11c = field_380 * 0.00390625; \
}

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

void AliceObjectEntryView::initialize_action_entry() {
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
        if (sequence_id_13e >= 7) {
            field_124 = static_cast<float>(random_float(90) - 45.0);
            field_128 = static_cast<float>(random_float(90) - 45.0);
        }
        return;

    case 801: {
        float payload[3];
        if (parameters_35c[2] >= 2)
            SELECT();
        if (sequence_id_13e == 0) {
            velocity_x_f4 = 40;
            velocity_y_f8 = 10;
        }
        if (sequence_id_13e == 7) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(803, 1, 3);
        }
        if (sequence_id_13e == 10) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 12;
            phase_index_194 = 8;
            SPAWN(801, 1, 3);
            for (float n = 0; n <= 3; n += 1.0) {
                payload[0] = 0;
                payload[1] = n * 90.0;
                payload[2] = 11;
                SPAWN(801, 1, 3);
            }
        }
        if (sequence_id_13e == 11) {
            field_12c = parameters_35c[1];
            field_11c = 1;
            field_120 = 0;
        }
        if (sequence_id_13e == 12) {
            field_11c = 0;
            field_120 = 0;
        }
        return;
    }

    case 802:
        velocity_x_f4 = 40;
        velocity_y_f8 = 10;
        return;

    case 803: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 7) {
            velocity_x_f4 = parameters_35c[1];
            velocity_y_f8 = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(803, 1, 3);
        }
        if (sequence_id_13e == 6 && linked_object_39c)
            AIM();
        return;
    }

    case 804:
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e >= 7) {
            field_36c = selector_random_roll(15) + 5;
            float product = random_float(15) * static_cast<double>(0.1f);
            field_120 = field_11c = static_cast<float>(product + 0.5);
        }
        return;

    case 805: {
        float payload[3];
        if (parameters_35c[2] >= 2)
            SELECT();
        if (sequence_id_13e == 0) {
            velocity_x_f4 = 40;
            velocity_y_f8 = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            SPAWN(805, 1, 3);
        }
        if (sequence_id_13e == 7 && linked_object_39c)
            AIM();
        return;
    }

    case 806:
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e >= 7) {
            field_124 = static_cast<float>(random_float(90) - 45.0);
            field_128 = static_cast<float>(random_float(90) - 45.0);
        }
        return;

    case 807:
        field_11c = 4;
        field_120 = 0.1f;
        field_12c = parameters_35c[0];
        SELECT();
        field_36c = 0;
        return;

    case 810: {
        float payload[3];
        field_18c = 0;
        SELECT();
        if (sequence_id_13e == 0) {
            phase_index_194 = 4;
            if (owner_398->skill_6a4 >= 2)
                phase_index_194 = 5;
            if (owner_398->skill_6a4 >= 4)
                ++phase_index_194;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            SPAWN(810, 1, 3);
        }
        if (sequence_id_13e == 4 && linked_object_39c)
            AIM();
        if (sequence_id_13e == 5) {
            field_120 = field_11c = 2.5f;
            field_124 = random_float(5) + 70.0;
            field_12c = random_float(360);
            alpha_113 = 0;
        }
        return;
    }

    case 811: {
        float payload[3];
        phase_index_194 = 1;
        field_18c = 4;
        SELECT();
        if (sequence_id_13e == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            SPAWN(811, 1, 3);
        }
        if (sequence_id_13e == 2 && linked_object_39c)
            AIM();
        if (sequence_id_13e == 3) {
            field_120 = field_11c = 2;
            field_124 = random_float(5) + 70.0;
            field_12c = random_float(360);
            alpha_113 = 0;
        }
        return;
    }

    case 812: {
        float payload[3];
        field_18c = 8;
        phase_index_194 = 1;
        SELECT();
        if (sequence_id_13e == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            SPAWN(812, 1, 3);
            field_378 = x_ec;
            field_37c = y_f0;
            field_388 = 125;
        }
        if (sequence_id_13e == 7 && linked_object_39c)
            AIM();
        if (sequence_id_13e == 9)
            field_12c = parameters_35c[0];
        return;
    }

    case 815: {
        float payload[3];
        field_18c = 1;
        SELECT();
        if (sequence_id_13e == 0) {
            MOVE();
            if (owner_398->skill_6a5 >= 2)
                phase_index_194 = 1;
        }
        if (sequence_id_13e == 2 || sequence_id_13e == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(815, 1, 3);
            payload[2] = 4;
            UNSPAWN(815, 1, 3);
            phase_index_194 = 1;
        }
        if (sequence_id_13e == 4)
            field_12c = random_float(360);
        return;
    }

    case 816: {
        float payload[3];
        field_18c = 5;
        phase_index_194 = 1;
        SELECT();
        if (sequence_id_13e == 0) {
            velocity_x_f4 = parameters_35c[0];
            velocity_y_f8 = parameters_35c[1];
            phase_index_194 = owner_398->skill_6a9 >= 4;
        }
        if (sequence_id_13e == 2) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(816, 1, 3);
            payload[2] = 4;
            UNSPAWN(816, 1, 3);
        }
        if (sequence_id_13e == 4)
            field_12c = random_float(360);
        return;
    }

    case 817: {
        float payload[3];
        field_18c = 9;
        phase_index_194 = 1;
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 9) {
            field_138 = -6.0f;
            field_135 = 1;
            velocity_x_f4 = parameters_35c[0];
            velocity_y_f8 = parameters_35c[1];
        }
        if (sequence_id_13e == 2) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(817, 1, 3);
            payload[2] = 4;
            UNSPAWN(817, 1, 3);
        }
        if (sequence_id_13e == 4)
            field_12c = random_float(360);
        return;
    }

    case 820: {
        float payload[4];
        field_18c = 2;
        SELECT();
        if (sequence_id_13e == 0) {
            phase_index_194 = 1;
            velocity_x_f4 = parameters_35c[0];
            velocity_y_f8 = parameters_35c[1];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            payload[3] = 0;
            SPAWN(820, 1, 4);
        }
        if (sequence_id_13e == 6 && linked_object_39c)
            AIM();
        return;
    }

    case 821: {
        float payload[3];
        field_18c = 6;
        phase_index_194 = 1;
        SELECT();
        if (sequence_id_13e == 0) {
            velocity_x_f4 = -2;
            velocity_y_f8 = 0;
        }
        if (sequence_id_13e == 4) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            spawn_unparented(821, static_cast<float>(x_ec - facing_104 * 140), y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
        }
        return;
    }

    case 822: {
        float payload[4];
        field_18c = 10;
        SELECT();
        if (sequence_id_13e == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            payload[3] = 0;
            SPAWN(822, 1, 4);
        }
        if (sequence_id_13e == 6) {
            phase_index_194 = 1;
            field_12c = parameters_35c[0];
            replace_secondary(991, 3, 15, 1, 2);
            MOVE();
        }
        if (sequence_id_13e == 7 && linked_object_39c)
            AIM();
        return;
    }

    case 825: {
        float payload[3];
        field_18c = 3;
        SELECT();
        if (sequence_id_13e == 0) {
            phase_index_194 = 4;
            if (owner_398->skill_6a7 >= 2)
                phase_index_194 = 5;
            if (owner_398->skill_6a7 >= 4)
                ++phase_index_194;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            SPAWN(810, 1, 3);
        }
        if (sequence_id_13e == 4 && linked_object_39c)
            AIM();
        if (sequence_id_13e == 5) {
            field_120 = field_11c = 2.5f;
            field_124 = random_float(5) + 70.0;
            field_12c = random_float(360);
            alpha_113 = 0;
        }
        return;
    }

    case 827:
        field_18c = 11;
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 3 || sequence_id_13e == 5 || sequence_id_13e == 6)
            phase_index_194 = 1;
        if (sequence_id_13e == 2 || sequence_id_13e == 4)
            field_378 = 0.4f;
        return;

    case 830:
        field_37c = 20;
        phase_index_194 = 1;
        return;

    case 831: {
        float payload[3];
        field_18c = 7;
        phase_index_194 = 1;
        phase_state_190 = 0;
        SELECT();
        if (sequence_id_13e == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(831, 1, 3);
        }
        if (sequence_id_13e == 6) {
            phase_index_194 = 0;
            field_11c = 50;
            field_120 = 0.1f;
        }
        return;
    }

    case 834: {
        float payload[3];
        phase_index_194 = 1;
        field_18c = 7;
        SELECT();
        if (sequence_id_13e == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(834, 1, 3);
        }
        if (sequence_id_13e == 6) {
            phase_index_194 = 0;
            field_11c = 50;
            field_120 = 0.1f;
        }
        return;
    }

    case 849: {
        float payload[4];
        SELECT();
        if (sequence_id_13e == 1) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(849, 1, 3);
        }
        if (sequence_id_13e == 5 || sequence_id_13e == 13)
            field_12c = parameters_35c[0];
        if (sequence_id_13e == 6) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(849, 1, 3);
        }
        if (sequence_id_13e == 8) {
            for (int n = 0; n < 6; ++n) {
                payload[0] = n * 60.0 + 30.0;
                payload[1] = 0;
                payload[2] = 6;
                payload[3] = 1;
                if (!(payload[0] <= 90.0) && !(payload[0] >= 270.0))
                    SPAWN(849, 1, 4);
                else
                    SPAWN(849, -1, 4);
            }
        }
        if (sequence_id_13e == 26) {
            velocity_x_f4 = 30;
            phase_index_194 = 1;
            phase_state_190 = 0;
            velocity_y_f8 = 0;
            for (int n = 0; n < 8; ++n) {
                payload[0] = n * 45.0 + 30.0;
                payload[1] = 0;
                payload[2] = 6;
                payload[3] = 1.25f;
                if (!(payload[0] <= 90.0) && !(payload[0] >= 270.0))
                    SPAWN(849, 1, 4);
                else
                    SPAWN(849, -1, 4);
            }
        }
        if (sequence_id_13e == 10 && linked_object_39c)
            AIM();
        if (sequence_id_13e == 11) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(849, 1, 3);
            phase_index_194 = 1;
            phase_state_190 = 0;
            field_12c = parameters_35c[0];
        }
        if (sequence_id_13e == 14) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(849, 1, 3);
        }
        if (sequence_id_13e == 16) {
            for (int n = 0; n < 6; ++n) {
                payload[0] = n * 60.0 + 30.0;
                payload[1] = 0;
                payload[2] = 14;
                if (!(payload[0] <= 90.0) && !(payload[0] >= 270.0))
                    SPAWN(849, 1, 3);
                else
                    SPAWN(849, -1, 3);
            }
        }
        if (sequence_id_13e == 19) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(849, 1, 3);
        }
        if (sequence_id_13e == 22) {
            field_120 = field_11c = 2;
            field_124 = random_float(5) + 70.0;
            field_12c = random_float(360);
            alpha_113 = 0;
        }
        return;
    }

    case 850: {
        float payload[3];
        phase_index_194 = 1;
        SELECT();
        if (sequence_id_13e == 0) {
            word_360 = 1;
            float const dx = peer_170->x_ec - x_ec;
            float const magnitude = static_cast<float>(fabs(static_cast<double>(dx)));
            velocity_x_f4 = magnitude / 42.0;
            if (velocity_x_f4 < 2)
                velocity_x_f4 = 2;
            velocity_y_f8 = 20;
        }
        if (sequence_id_13e == 2) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(850, -1, 3);
            payload[2] = 4;
            UNSPAWN(850, 1, 3);
            for (int angle = 0; angle < 360; angle += 45) {
                payload[0] = angle;
                payload[1] = 30;
                payload[2] = 5;
                UNSPAWN(850, 1, 3);
            }
        }
        if (sequence_id_13e == 5)
            field_12c = random_float(360);
        return;
    }

    case 851: {
        float payload[4];
        field_380 = 30;
        SELECT();
        if (sequence_id_13e == 0) {
            field_378 = x_ec;
            field_37c = y_f0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            payload[3] = 0;
            SPAWN(851, 1, 4);
            phase_index_194 = 0;
            if (parameters_35c[3] == 0.0f)
                phase_index_194 = 1;
        }
        if (sequence_id_13e == 4 && linked_object_39c)
            AIM();
        if (sequence_id_13e == 5) {
            field_120 = field_11c = 2;
            field_124 = 70;
        }
        return;
    }

    case 852: {
        float payload[3];
        phase_index_194 = 1;
        SELECT();
        if (sequence_id_13e == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(852, 1, 3);
        }
        if (sequence_id_13e == 6) {
            owner_398->dispatch_character_wave_handle(23);
            field_11c = 50;
            phase_index_194 = 0;
            field_120 = 0.1f;
        }
        if (sequence_id_13e == 7)
            field_128 = 70;
        return;
    }

    case 853: {
        float payload[3];
        phase_index_194 = 1;
        SELECT();
        if (sequence_id_13e == 0) {
            float const dx = peer_170->x_ec - x_ec;
            float const magnitude = static_cast<float>(fabs(static_cast<double>(dx)));
            velocity_x_f4 = magnitude / 22.0;
            if (velocity_x_f4 < 2)
                velocity_x_f4 = 2;
            velocity_y_f8 = 20;
        }
        if (sequence_id_13e == 2) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(853, -1, 3);
            payload[2] = 4;
            UNSPAWN(853, 1, 3);
            for (int angle = 0; angle < 360; angle += 30) {
                payload[0] = angle;
                payload[1] = 40;
                payload[2] = 5;
                UNSPAWN(853, 1, 3);
            }
        }
        if (sequence_id_13e == 5)
            field_12c = random_float(360);
        return;
    }

    case 854: {
        float payload[4];
        field_380 = 30;
        SELECT();
        if (sequence_id_13e == 0) {
            field_378 = x_ec;
            field_37c = y_f0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            payload[3] = 0;
            SPAWN(851, 1, 4);
        }
        if (sequence_id_13e == 4 && linked_object_39c)
            AIM();
        if (sequence_id_13e == 5) {
            field_120 = field_11c = 2;
            field_124 = 70;
            field_12c = 0;
        }
        if (sequence_id_13e == 6) {
            field_120 = field_11c = 2.5f;
            field_124 = 70;
            field_12c = 0;
        }
        return;
    }

    case 855: {
        float payload[3];
        phase_index_194 = 1;
        SELECT();
        if (sequence_id_13e == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(855, 1, 3);
        }
        if (sequence_id_13e == 6) {
            owner_398->dispatch_character_wave_handle(27);
            field_11c = 50;
            field_120 = 0.1f;
        }
        return;
    }

    case 856: {
        float payload[4];
        SELECT();
        if (sequence_id_13e == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            SPAWN(856, 1, 3);
        }
        if (sequence_id_13e == 7 && linked_object_39c)
            AIM();
        if (sequence_id_13e == 8) {
            field_378 = (static_cast<int>(parameters_35c[3]) % 2) * 4 - 2.0;
            phase_state_190 = 0;
            phase_index_194 = 0;
            field_11c = 4;
            field_120 = 0.1f;
            field_12c = parameters_35c[0];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 9;
            payload[3] = 0;
            SPAWN(856, 1, 4);
        }
        return;
    }

    case 857: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            SPAWN(857, -1, 3);
        }
        if (sequence_id_13e == 3) {
            field_378 = 1;
            field_120 = field_11c = 0.25f;
        }
        if (sequence_id_13e == 2) {
            field_12c = parameters_35c[0];
            field_120 = 0;
            field_11c = 1.5f;
        }
        return;
    }

    case 858: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 1) {
            velocity_x_f4 = 10;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 20;
            SPAWN(858, -1, 3);
            payload[2] = 24;
            SPAWN(858, -1, 3);
        }
        if (sequence_id_13e == 3) {
            velocity_x_f4 = 10;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 20;
            SPAWN(858, -1, 3);
            payload[2] = 24;
            SPAWN(858, -1, 3);
        }
        if (sequence_id_13e == 21 || sequence_id_13e == 22) {
            field_12c = parameters_35c[0];
            MOVE();
        }
        if (sequence_id_13e == 23) {
            field_120 = field_11c = 2.5f;
            field_124 = random_float(5) + 70.0;
            field_12c = random_float(360);
            alpha_113 = 0;
        }
        if (sequence_id_13e >= 26 && sequence_id_13e <= 32) {
            phase_index_194 = 1;
            field_12c = parameters_35c[0];
        }
        if (sequence_id_13e == 33) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 34;
            SPAWN(858, 1, 3);
        }
        if (sequence_id_13e == 34) {
            owner_398->dispatch_character_wave_handle(23);
            field_11c = 50;
            phase_index_194 = 0;
            field_120 = 0.1f;
        }
        if (sequence_id_13e == 37) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 36;
            UNSPAWN(858, 1, 3);
            payload[2] = 35;
            UNSPAWN(858, 1, 3);
            phase_index_194 = 1;
        }
        return;
    }

    case 859:
        SELECT();
        if (sequence_id_13e == 6)
            field_120 = field_11c = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 0.5);
        return;

    case 860: {
        float payload[3];
        phase_index_194 = 1;
        SELECT();
        if (sequence_id_13e == 0) {
            velocity_x_f4 = -2;
            velocity_y_f8 = 0;
        }
        if (sequence_id_13e == 4) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            spawn_unparented(860, static_cast<float>(x_ec - facing_104 * 140), y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
        }
        return;
    }

    case 861: {
        float payload[3];
        phase_index_194 = 1;
        SELECT();
        if (sequence_id_13e == 0 || sequence_id_13e == 9) {
            field_135 = 1;
            velocity_x_f4 = parameters_35c[0];
            velocity_y_f8 = parameters_35c[1];
            field_378 = static_cast<float>(random_float(120) * static_cast<double>(0.1f) + 6.0);
            field_36e = selector_random_roll(10);
            if (sequence_id_13e == 9)
                field_380 = static_cast<float>(random_float(20) - 10.0);
            field_135 = 1;
            field_138 = static_cast<float>(field_380 - 6.0);
        }
        if (sequence_id_13e == 2) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(861, 1, 3);
            payload[2] = 4;
            UNSPAWN(861, 1, 3);
        }
        if (sequence_id_13e == 4)
            field_12c = random_float(360);
        return;
    }

    case 900: {
        float payload[3];
        field_18c = 1;
        phase_index_194 = 1;
        SELECT();
        if (sequence_id_13e == 0)
            MOVE();
        if (sequence_id_13e == 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            UNSPAWN(900, 1, 3);
            payload[2] = 5;
            UNSPAWN(900, 1, 3);
        }
        if (sequence_id_13e == 5)
            field_12c = random_float(360);
        return;
    }

    case 901: {
        float payload[3];
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        SELECT();
        if (sequence_id_13e <= 6) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = static_cast<float>(sequence_id_13e + 7.0);
            UNSPAWN(901, 1, 3);
            field_120 = 0.5f;
            field_11c = 3;
        }
        return;
    }

    case 902: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            MOVE();
            if (owner_398->skill_6a5 >= 2)
                phase_index_194 = 1;
        }
        if (sequence_id_13e == 2) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(902, 1, 3);
            payload[2] = 4;
            UNSPAWN(902, 1, 3);
            phase_index_194 = 1;
        }
        if (sequence_id_13e == 4)
            field_12c = random_float(360);
        return;
    }

    case 910: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            switch (g_match_identifier) {
            case 3: field_37c = 15; field_378 = 22.5f; break;
            case 2: field_37c = 15; field_378 = 20; break;
            case 1: field_37c = 15; field_378 = 17.5f; break;
            case 0: field_37c = 15; field_378 = 15; break;
            }
        }
        if (sequence_id_13e == 7)
            field_12c = parameters_35c[0];
        if (sequence_id_13e == 9) {
            switch (g_match_identifier) {
            case 3: field_378 = 18; break;
            case 2: field_378 = 15; break;
            case 1: field_378 = 12; break;
            case 0: field_378 = 8; break;
            }
            for (float n = 0; n < field_378; n += 1.0) {
                payload[0] = static_cast<float>(n * 360.0 / field_378);
                payload[1] = 0;
                payload[2] = 0;
                SPAWN(910, -1, 3);
                owner_398->word_89a += 1;
            }
        }
        return;
    }

    case 920: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            field_37c = x_ec;
            field_380 = y_f0;
        }
        if (sequence_id_13e == 4) {
            phase_index_194 = 1;
            switch (g_match_identifier) {
            case 3: field_36e = 60; break;
            case 2: field_36e = 45; break;
            case 1: field_36e = 30; break;
            case 0: field_36e = 15; break;
            }
            payload[0] = 0;
            payload[1] = 0.2f;
            payload[2] = 5;
            UNSPAWN(920, -1, 3);
        }
        if (sequence_id_13e == 6)
            field_378 = static_cast<float>(random_float(100) * static_cast<double>(0.1f) - 5.0);
        return;
    }

    case 930:
        SELECT();
        if (sequence_id_13e == 0)
            velocity_x_f4 = 14.5f;
        if (sequence_id_13e == 16)
            MOVE();
        return;

    case 931: {
        float payload[3];
        phase_index_194 = 1;
        SELECT();
        if (sequence_id_13e <= 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            SPAWN(931, 1, 3);
        }
        if (sequence_id_13e == 5)
            field_120 = field_11c = 2;
        if (sequence_id_13e <= 3) {
            owner_398->dispatch_character_wave_handle(23);
            phase_index_194 = 0;
            field_11c = 50;
            field_120 = 0.1f;
        }
        if (sequence_id_13e == 7)
            field_128 = 70;
        return;
    }

    case 932:
        SELECT();
        if (sequence_id_13e == 0)
            phase_index_194 = 4;
        if (sequence_id_13e == 5) {
            field_120 = field_11c = 2.5f;
            field_124 = static_cast<float>(random_float(5) + 70.0);
            field_12c = random_float(360);
            alpha_113 = 0;
        }
        return;

    case 933:
        SELECT();
        if (sequence_id_13e <= 6) {
            field_12c = random_float(360);
            field_378 = static_cast<float>(random_float(12) - 6.0);
            field_120 = field_11c = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 0.5);
            if (linked_object_39c) {
                field_37c = linked_object_39c->x_ec;
                field_380 = linked_object_39c->y_f0;
            }
        }
        return;

    case 940:
        SELECT();
        if (sequence_id_13e == 5) {
            field_138 = -6.0f;
            field_135 = 1;
            field_114 = 3;
            field_120 = field_11c = 0.1f;
            byte_11a = 254;
            byte_119 = 254;
            byte_118 = 254;
            field_374 = 40;
        }
        return;

    case 941:
        SELECT();
        if (sequence_id_13e == 0) {
            field_378 = static_cast<float>(5.0 - random_float(11));
            field_120 = field_11c = static_cast<float>(random_float(75) * static_cast<double>(0.01f) + 0.75);
            field_12c = random_float(360);
        }
        if (sequence_id_13e == 1)
            field_12c = parameters_35c[0];
        if (sequence_id_13e >= 2 && sequence_id_13e <= 4) {
            field_12c = parameters_35c[0];
            phase_index_194 = 1;
        }
        if (sequence_id_13e == 5) {
            field_12c = parameters_35c[0];
            phase_index_194 = 1;
            MOVE();
        }
        return;

    case 942: {
        float payload[3];
        SELECT();
        if (sequence_id_13e == 0) {
            owner_398->dispatch_character_wave_handle(25);
            payload[0] = field_120 = field_11c = static_cast<float>(random_float(75) * static_cast<double>(0.01f) + 0.75);
            payload[1] = 0.15f;
            payload[2] = 1;
            UNSPAWN(942, 1, 3);
            for (int n = 0; n < 6; ++n) {
                payload[0] = random_float(360);
                payload[1] = static_cast<float>(random_float(6) + 10.0);
                payload[2] = 2;
                UNSPAWN(942, 1, 3);
            }
        }
        if (sequence_id_13e == 1) {
            float const s = parameters_35c[0];
            field_120 = field_11c = s;
        }
        if (sequence_id_13e == 2) {
            field_378 = static_cast<float>(5.0 - random_float(11));
            field_120 = field_11c = static_cast<float>(random_float(75) * static_cast<double>(0.01f) + 0.75);
            field_12c = random_float(360);
        }
        return;
    }

    case 970:
        SELECT();
        if (sequence_id_13e <= 6) {
            field_12c = random_float(360);
            field_378 = static_cast<float>(random_float(12) - 6.0);
            field_120 = field_11c = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 0.5);
            field_37c = facing_104 * owner_398->frame_data_158->offset_x_98 + owner_398->x_ec;
            field_380 = owner_398->y_f0 - owner_398->frame_data_158->offset_y_9c;
        }
        return;

    case 980:
        continue_action_980();
        return;

    case 998:
        return;

    case 999:
        SELECT();
        if (sequence_id_13e == 0) {
            velocity_x_f4 = parameters_35c[0];
            velocity_y_f8 = parameters_35c[1];
        }
        return;

    default:
        continue_default_action();
        return;
    }
}

#undef AIM
#undef UNSPAWN
#undef SPAWN
#undef MOVE
#undef SELECT

} // namespace th123
