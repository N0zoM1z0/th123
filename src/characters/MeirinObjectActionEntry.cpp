#include "MeirinObjectActionEntry.hpp"

namespace th123 {

__forceinline static float random_float(int limit)
{
    return static_cast<float>(static_cast<unsigned int>(selector_random_roll(limit)));
}

// Native owner 0x00738F70. The full dispatch is reconstructed here; instruction
// scheduling, stack homes and relocated switch destinations are not exact yet.
void MeirinObjectEntryView::initialize_action_entry()
{
    velocity_x_f4 = 0;
    velocity_y_f8 = 0;
    field_378 = 0;
    field_37c = 0;
    field_380 = 0;
    field_384 = 0;
    word_394 = 0;
    field_388 = 0;
    word_396 = 0;
    phase_index_194 = 0;
    field_198 = 1.0f;
    word_36c = 0;
    word_36e = 0;
    word_370 = 0;
    word_372 = 0;
    word_374 = 0;
    word_1a2 = 0;
    switch (action_id_13c) {
    case 800:
        phase_index_194 = 1;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 2) {
            scale_x_11c = scale_y_120 = params_35c[1];
            field_378 = static_cast<float>(scale_x_11c * 0.5);
            return;
        }
        break;
    case 801: {
        float scalar;
        select_sequence(static_cast<int>(params_35c[2]));
        short sequence = sequence_id_13e;
        if ((-1 < sequence) && (sequence < 7)) {
            phase_index_194 = 1;
            rotation_12c = params_35c[0];
        }
        if ((6 < sequence) && (sequence < 14)) {
            scalar = random_float(360);
            rotation_12c = scalar;
            motion_004.set_components(params_35c[0], params_35c[1]);
            scalar = random_float(20);
            scalar = scalar * static_cast<double>(0.1f) + 1.0;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            scalar = random_float(20);
            field_378 = (10.0 - scalar);
            return;
        }
        break;
    }
    case 802:
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            phase_index_194 = 1;
        }
        if (sequence_id_13e == 3) {
            field_378 = 0.5f;
            return;
        }
        break;
    case 805:
        phase_index_194 = 3;
        select_sequence(static_cast<int>(params_35c[2]));
        return;
    case 806: {
        float payload[4];
        float scalar;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            payload[0] = 0.0;
            payload[1] = 0.0;
            payload[2] = 2.0f;
            payload[3] = 0;
            phase_index_194 = 3;
            spawn_parented(806, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 4);
            replace_secondary(993, 40.0f, 20, 2, 2);
        }
        if (sequence_id_13e == 3) {
            scalar = random_float(10);
            scalar = scalar * static_cast<double>(0.1f) + 1.0;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            scalar = random_float(360);
            rotation_12c = scalar;
            scalar = random_float(360);
            field_128 = scalar;
            scalar = random_float(360);
            field_124 = scalar;
            return;
        }
        break;
    }
    case 809: {
        const float scale = params_35c[1];
        scale_x_11c = scale;
        alpha_113 = 128;
        scale_y_120 = scale;
        select_sequence(static_cast<int>(params_35c[2]));
        rotation_12c = params_35c[0];
        return;
    }
    case 810: {
        float scalar;
        select_sequence(static_cast<int>(params_35c[2]));
        float value = 0.1f;
        short sequence = sequence_id_13e;
        if (sequence == 0) {
            scale_x_11c = 0.1f;
            scale_y_120 = value;
        }
        if ((0 < sequence) && (sequence < 8)) {
            scalar = random_float(12);
            field_378 = (6.0 - scalar);
            scalar = random_float(360);
            rotation_12c = scalar;
            scalar = random_float(100);
            scalar = scalar * static_cast<double>(0.01f) + 0.75;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
        }
        if (sequence_id_13e == 8) {
            field_128 = 7e+01f;
            scalar = random_float(360);
            rotation_12c = scalar;
            return;
        }
        break;
    }
    case 811: {
        float scalar;
        index_18c = 4;
        select_sequence(static_cast<int>(params_35c[2]));
        short sequence = sequence_id_13e;
        if ((-1 < sequence) && (sequence < 7)) {
            phase_index_194 = 1;
            rotation_12c = params_35c[0];
        }
        if ((6 < sequence) && (sequence < 14)) {
            scalar = random_float(360);
            rotation_12c = scalar;
            motion_004.set_components(params_35c[0], params_35c[1]);
            scalar = random_float(20);
            scalar = scalar * static_cast<double>(0.1f) + 1.0;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            scalar = random_float(20);
            field_378 = (10.0 - scalar);
        }
        if (sequence_id_13e == 14) {
            field_378 = 0.4f;
            return;
        }
        break;
    }
    case 812: {
        float scalar;
        index_18c = 8;
        select_sequence(static_cast<int>(params_35c[2]));
        float value = 0.25f;
        if (sequence_id_13e == 1) {
            scale_x_11c = 0.25f;
            scale_y_120 = value;
        }
        if (sequence_id_13e == 2) {
            set_hue_color(static_cast<int>(params_35c[3]));
            scalar = random_float(50);
            scalar = scalar * static_cast<double>(0.01f) + 0.75;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            return;
        }
        break;
    }
    case 815: {
        index_18c = 1;
        select_sequence(static_cast<int>(params_35c[2]));
        short sequence = sequence_id_13e;
        if ((sequence == 0) || (sequence == 5)) {
            rotation_12c = -45.0f;
            field_37c = 35.0f;
        }
        float other = 0.5f;
        float value = 45.0f;
        if (sequence == 1) {
            field_124 = 45.0f;
            field_128 = static_cast<float>(facing_104 * -45);
            field_378 = other;
        }
        if (sequence == 2) {
            field_124 = value;
            field_128 = static_cast<float>(facing_104 * -45);
            field_378 = 1.0f;
        }
        if (sequence == 3) {
            field_124 = value;
            field_128 = static_cast<float>(facing_104 * -45);
            field_378 = other;
            return;
        }
        break;
    }
    case 816: {
        float scalar;
        index_18c = 5;
        select_sequence(static_cast<int>(params_35c[2]));
        short sequence = sequence_id_13e;
        if (sequence == 1) {
            field_378 = 0.8f;
        }
        if (sequence == 2) {
            field_378 = 1.0f;
        }
        if (sequence == 3) {
            scalar = random_float(13);
            field_378 = (scalar - 6.0);
            scalar = random_float(360);
            rotation_12c = scalar;
            scalar = random_float(10);
            scalar = scalar * static_cast<double>(0.1f) + 1.0;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            return;
        }
        break;
    }
    case 817: {
        index_18c = 9;
        select_sequence(static_cast<int>(params_35c[2]));
        short sequence = sequence_id_13e;
        if (sequence == 0) {
            alpha_113 = 0;
            blue_110 = 0;
            green_111 = 0;
        }
        if (sequence == 1) {
            scale_x_11c = 2.0f;
            scale_y_120 = 0.2f;
            field_378 = 0.25f;
        }
        if (sequence == 2) {
            alpha_113 = 0;
            blue_110 = 0;
            green_111 = 0;
        }
        break;
    }
    case 820: {
        float payload[3];
        float scalar;
        index_18c = 2;
        select_sequence(static_cast<int>(params_35c[2]));
        float value = 0.3f;
        short sequence = sequence_id_13e;
        if ((sequence == 0) || (sequence == 1)) {
            field_378 = 0.3f;
            phase_index_194 = 1;
        }
        if ((sequence == 2) || (sequence == 3)) {
            field_378 = value;
            phase_index_194 = 1;
        }
        if (sequence == 4) {
            scalar = 0.0;
            do {
                payload[0] = (scalar * 360.0) / 7.0;
                payload[1] = 15.0f;
                payload[2] = 6.0f;
                const float sine = lookup_orientation_sine_quantized_abs(-payload[0]);
                const unsigned char layer = 1.0 - (sine + sine) >= 0.0 ? 1 : 0;
                spawn_unparented(820, x_ec, y_f0, facing_104, layer, reinterpret_cast<const unsigned *>(payload), 3);
                scalar = scalar + 1.0;
            } while (scalar < 7.0);
            phase_index_194 = 1;
            field_378 = 0.3f;
        }
        if (sequence_id_13e == 5) {
            scalar = 0.0;
            do {
                payload[0] = (scalar * 360.0) / 7.0;
                payload[1] = 22.5f;
                payload[2] = 6.0f;
                const float sine = lookup_orientation_sine_quantized_abs(-payload[0]);
                const unsigned char layer = 1.0 - (sine + sine) >= 0.0 ? 1 : 0;
                spawn_unparented(820, x_ec, y_f0, facing_104, layer, reinterpret_cast<const unsigned *>(payload), 3);
                scalar = scalar + 1.0;
            } while (scalar < 7.0);
            phase_index_194 = 1;
            field_378 = 0.3f;
            return;
        }
        break;
    }
    case 821: {
        float scalar;
        index_18c = 6;
        select_sequence(static_cast<int>(params_35c[2]));
        float value = 0.25f;
        short sequence = sequence_id_13e;
        if ((sequence == 0) || (1 < sequence)) {
            phase_index_194 = 1;
            scale_x_11c = value;
            scale_y_120 = value;
        }
        if (sequence == 1) {
            y_f0 = (y_f0 - 20.0);
            rotation_12c = -45.0f;
            scalar = random_float(7);
            scale_x_11c = (scalar * static_cast<double>(0.1f) + 0.5);
            scalar = random_float(7);
            scale_y_120 = (scalar * static_cast<double>(0.1f) + 0.5);
            attach_aux_object(995);
            scalar = 10.0f;
            auxiliary_154->field_f8 = 10.0f;
            auxiliary_154->field_fc = scalar;
            auxiliary_154->x_e8 = x_ec;
            auxiliary_154->y_ec = stage_height();
            auxiliary_154->facing_104 = facing_104;
            return;
        }
        break;
    }
    case 822:
        index_18c = 10;
        select_sequence(static_cast<int>(params_35c[2]));
        return;
    case 825: {
        index_18c = 3;
        select_sequence(static_cast<int>(params_35c[2]));
        short sequence = sequence_id_13e;
        if (((sequence == 0) || (sequence == 1)) || (sequence == 2)) {
            phase_index_194 = 1;
            return;
        }
        break;
    }
    case 826: {
        float payload[3];
        float value;
        float offset;
        index_18c = 7;
        select_sequence(static_cast<int>(params_35c[2]));
        short sequence = sequence_id_13e;
        if ((sequence == 0) || (sequence == 1)) {
            scale_x_11c = 0;
            scale_y_120 = 0;
        }
        if (sequence == 2) {
            set_hue_color(static_cast<int>(params_35c[0]));
            value = params_35c[1];
            scale_x_11c = value;
            scale_y_120 = value;
        }
        float scalar = 2.0f;
        if (sequence_id_13e == 3) {
            phase_index_194 = 3;
            if (params_35c[3] >= scalar) {
                phase_index_194 = 4;
            }
            if (params_35c[3] >= 5.0f) {
                ++phase_index_194;
            }
            if (10.0f < params_35c[3] != (10.0f == params_35c[3])) {
                ++phase_index_194;
            }
            payload[0] = 0.0;
            payload[1] = 0.0;
            payload[2] = 4.0f;
            spawn_parented(826, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
        }
        if (sequence_id_13e == 5) {
            set_hue_color(static_cast<int>(params_35c[0]));
        }
        if (sequence_id_13e == 6) {
            phase_index_194 = 1;
        }
        if (sequence_id_13e == 7) {
            alpha_113 = 0;
            scalar = random_float(6);
            scalar = scalar * static_cast<double>(0.1f) + 0.75;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            scalar = random_float(29);
            field_378 = (scalar * static_cast<double>(0.1f) - static_cast<double>(1.4f));
            scalar = random_float(29);
            field_37c = (scalar * static_cast<double>(0.1f) - static_cast<double>(1.4f));
            scalar = random_float(360);
            rotation_12c = scalar;
            scalar = random_float(30);
            field_128 = (15.0 - scalar);
            scalar = random_float(30);
            offset = 15.0;
            field_128 = (field_128 + 40.0);
            field_124 = offset - scalar - static_cast<float>(facing_104 * 25);
            return;
        }
        break;
    }
    case 827: {
        float scalar;
        index_18c = 0xb;
        select_sequence(static_cast<int>(params_35c[2]));
        if ((-1 < sequence_id_13e) && (sequence_id_13e < 7)) {
            float *const params = params_35c;
            phase_index_194 = 1;
            rotation_12c = params[0];
            motion_004.set_components(params[0], params[1]);
            scalar = random_float(40);
            scalar = scalar * static_cast<double>(0.01f) + static_cast<double>(0.8f);
            scale_x_11c = scalar;
            scale_y_120 = scalar;
        }
        if ((6 < sequence_id_13e) && (sequence_id_13e < 14)) {
            scalar = random_float(360);
            rotation_12c = scalar;
            motion_004.set_components(params_35c[0], params_35c[1]);
            scalar = random_float(20);
            scalar = scalar * static_cast<double>(0.1f) + 1.0;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            field_378 = 10.0 - random_float(20);
            return;
        }
        break;
    }
    case 848:
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 2) {
            rotation_12c = params_35c[0];
            const unsigned roll = selector_random_roll(100);
            if (roll >= 50) {
                field_37c = -1.0f;
                return;
            }
            field_37c = 1.0f;
            return;
        }
        break;
    case 849: {
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        float scalar = 2.0f;
        short sequence = sequence_id_13e;
        if (sequence == 2) {
            scale_x_11c = 2.0f;
            scale_y_120 = scalar;
        }
        if (((sequence == 3) || (sequence == 4)) || (sequence == 5)) {
            index_18c = 5;
            phase_index_194 = 5;
            return;
        }
        break;
    }
    case 850: {
        float scalar;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 1) {
            scalar = random_float(360);
            rotation_12c = scalar;
            scalar = random_float(9);
            field_37c = (scalar - 4.0);
            scalar = random_float(5);
            scalar = scalar * static_cast<double>(0.1f) + static_cast<double>(0.8f);
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            return;
        }
        break;
    }
    case 851: {
        float scalar;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 1) {
            scalar = random_float(360);
            rotation_12c = scalar;
            scalar = random_float(11);
            field_37c = (scalar - 5.0);
            scalar = random_float(5);
            scalar = scalar * static_cast<double>(0.1f) + 1.0;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
        }
        if ((1 < sequence_id_13e) && (sequence_id_13e < 9)) {
            motion_004.set_components(params_35c[0], params_35c[1]);
            scalar = random_float(360);
            rotation_12c = scalar;
            motion_004.set_components(params_35c[0], params_35c[1]);
            scalar = random_float(20);
            scalar = scalar * static_cast<double>(0.1f) + 1.0;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            field_378 = 10.0 - random_float(20);
            return;
        }
        break;
    }
    case 852: {
        float payload[3];
        select_sequence(static_cast<int>(params_35c[2]));
        float value = 0.05f;
        if (sequence_id_13e == 0) {
            scale_x_11c = 0.05f;
            scale_y_120 = value;
            payload[0] = 0.0;
            payload[1] = 0.0;
            payload[2] = 2.0f;
            phase_index_194 = 5;
            word_360 = 1;
            spawn_unparented(852, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
            payload[2] = 3.0f;
            spawn_unparented(852, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
        }
        float scalar = 4.0f;
        short sequence = sequence_id_13e;
        if (sequence == 2) {
            alpha_113 = 0;
            scale_x_11c = scalar;
            green_111 = 0;
            scale_y_120 = scalar;
            red_112 = 0;
            word_360 = 1;
        }
        value = 3.0f;
        if (sequence == 3) {
            alpha_113 = 0;
            scale_x_11c = value;
            green_111 = 0;
            scale_y_120 = value;
            red_112 = 0;
            word_360 = 1;
        }
        if (sequence == 4) {
            scalar = random_float(360);
            rotation_12c = scalar;
            scalar = random_float(150);
            field_128 = (75.0 - scalar);
            scalar = random_float(150);
            field_124 = (75.0 - scalar);
            return;
        }
        break;
    }
    case 853: {
        float payload[3];
        select_sequence(static_cast<int>(params_35c[2]));
        float value = 0.05f;
        if (sequence_id_13e == 0) {
            scale_x_11c = 0.05f;
            scale_y_120 = value;
            payload[0] = 0.0;
            payload[1] = 0.0;
            payload[2] = 2.0f;
            word_360 = 1;
            spawn_unparented(853, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
            payload[2] = 3.0f;
            spawn_unparented(853, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
        }
        float scalar = 4.0f;
        short sequence = sequence_id_13e;
        if (sequence == 2) {
            alpha_113 = 0;
            scale_x_11c = scalar;
            word_360 = 1;
            scale_y_120 = scalar;
        }
        value = 3.0f;
        if (sequence == 3) {
            alpha_113 = 0;
            scale_x_11c = value;
            word_360 = 1;
            scale_y_120 = value;
        }
        if (sequence == 4) {
            scalar = random_float(360);
            rotation_12c = scalar;
            scalar = random_float(150);
            field_128 = (75.0 - scalar);
            scalar = random_float(150);
            field_124 = (75.0 - scalar);
        }
        value = 1.75f;
        if (sequence_id_13e == 5) {
            scale_x_11c = 1.75f;
            alpha_113 = 0;
            scale_y_120 = value;
            scalar = random_float(5);
            field_378 = (scalar - 2.0);
            scalar = random_float(5);
            field_37c = (scalar - 2.0);
            scalar = random_float(360);
            rotation_12c = scalar;
            scalar = random_float(40);
            field_128 = (20.0 - scalar);
            scalar = random_float(40);
            field_124 = (20.0 - scalar);
            return;
        }
        break;
    }
    case 854: {
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        short sequence = sequence_id_13e;
        if (sequence == 1) {
            field_378 = 0.3f;
        }
        if (sequence == 2) {
            field_378 = 0.45f;
        }
        if (sequence != 4) {
            return;
        }
        set_hue_color(0);
        setup_ribbon_arc(params_35c[0], params_35c[1], -45.0f, 1.0f, 0.25f);
        params_35c[0] = field_38c;
        params_35c[1] = field_390;
        break;
    }
    case 855: {
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        short sequence = sequence_id_13e;
        if (sequence == 1) {
            field_378 = 0.3f;
        }
        if (sequence == 2) {
            field_378 = 0.45f;
        }
        float scalar = 2.0f;
        if (sequence != 4) {
            return;
        }
        scale_x_11c = 2.0f;
        scale_y_120 = scalar;
        set_hue_color(0);
        float value = -45.0f;
        setup_ribbon_arc(params_35c[0], params_35c[1], value, 1.0f, 0.25f);
        params_35c[0] = field_38c;
        params_35c[1] = field_390;
        return;
    }
    case 856: {
        float scalar;
        select_sequence(static_cast<int>(params_35c[2]));
        short sequence = sequence_id_13e;
        if ((-1 < sequence) && (sequence < 7)) {
            rotation_12c = params_35c[0];
        }
        if ((6 < sequence) && (sequence < 14)) {
            scalar = random_float(360);
            rotation_12c = scalar;
            motion_004.set_components(params_35c[0], params_35c[1]);
            scalar = random_float(20);
            scalar = scalar * static_cast<double>(0.1f) + 1.0;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            scalar = random_float(20);
            field_378 = (10.0 - scalar);
        }
        if (sequence_id_13e == 14) {
            rotation_12c = params_35c[0];
            scalar = random_float(90);
            field_124 = (scalar - 45.0);
            scalar = random_float(50);
            scalar = scalar * static_cast<double>(0.01f) + 0.75;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            set_hue_color(static_cast<int>(params_35c[3]) * 45);
            return;
        }
        break;
    }
    case 857: {
        float payload[3];
        select_sequence(static_cast<int>(params_35c[2]));
        float third = 84.0f;
        float other = 20.0f;
        float value = 0.25f;
        if (sequence_id_13e == 2) {
            field_378 = 20.0f;
            scale_x_11c = value;
            scale_y_120 = value;
            field_124 = third;
        }
        if (sequence_id_13e == 4) {
            int remaining = 26;
            field_378 = other;
            scale_x_11c = value;
            scale_y_120 = value;
            field_124 = third;
            do {
                payload[0] = static_cast<float>(-30.0 - random_float(120));
                payload[1] = static_cast<float>(random_float(20) + 10.0);
                payload[2] = static_cast<float>(random_float(7) + 3.0);
                spawn_unparented(858, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
            } while (--remaining != 0);
        }
        float scalar = 2.0f;
        if (sequence_id_13e != 5) {
            return;
        }
        scale_x_11c = 2.0f;
        scale_y_120 = scalar;
        set_hue_color(0);
        value = -25.0f;
        setup_ribbon_arc(params_35c[0], params_35c[1], value, 1.0f, 0.25f);
        params_35c[0] = field_38c;
        params_35c[1] = field_390;
        break;
    }
    case 858: {
        float payload[3];
        float value;
        float scalar;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            float *const params = params_35c;
            field_378 = x_ec;
            field_37c = y_f0;
            value = 0.05f;
            scale_x_11c = 0.05f;
            scale_y_120 = value;
            x_ec = static_cast<float>(facing_104 * lookup_orientation_cosine_quantized_abs(-params[0]) * params[1] + field_378);
            y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-params[0]) * params_35c[1] + field_378);
        }
        if (sequence_id_13e == 2) {
            int remaining = 26;
            field_378 = 20.0f;
            field_37c = 0.5f;
            value = 0.25f;
            scale_x_11c = 0.25f;
            scale_y_120 = value;
            field_124 = 84.0f;
            do {
                payload[0] = static_cast<float>(-30.0 - random_float(120));
                payload[1] = static_cast<float>(random_float(20) + 10.0);
                payload[2] = static_cast<float>(random_float(7) + 3.0);
                spawn_unparented(858, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
            } while (--remaining != 0);
        }
        if ((2 < sequence_id_13e) && (sequence_id_13e < 10)) {
            scalar = random_float(360);
            rotation_12c = scalar;
            motion_004.set_components(params_35c[0], params_35c[1]);
            scalar = random_float(20);
            scalar = scalar * static_cast<double>(0.1f) + 1.0;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            scalar = random_float(20);
            field_378 = (10.0 - scalar);
        }
        if (sequence_id_13e == 14) {
            rotation_12c = params_35c[0];
            scalar = random_float(90);
            field_124 = (scalar - 45.0);
            scalar = random_float(50);
            scalar = scalar * static_cast<double>(0.01f) + 0.75;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            set_hue_color(static_cast<int>(params_35c[3]) * 45);
        }
        break;
    }
    case 859: {
        float scalar;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            set_hue_color(static_cast<int>(params_35c[3]));
            scalar = random_float(50);
            scalar = scalar * static_cast<double>(0.01f) + 1.75;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
        }
        scalar = 2.0f;
        if (sequence_id_13e == 4) {
            scale_x_11c = 2.0f;
            scale_y_120 = scalar;
            set_hue_color(0);
            setup_ribbon_arc(params_35c[0], params_35c[1], 90.0f, 1.0f, 0.25f);
            params_35c[0] = field_38c;
            params_35c[1] = field_390;
        }
        float value = 0.25f;
        if (sequence_id_13e == 6) {
            alpha_113 = 0;
            scale_x_11c = value;
            scale_y_120 = value;
        }
        if (sequence_id_13e == 7) {
            scalar = random_float(30);
            scalar = scalar * static_cast<double>(0.1f) + 0.5;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            set_hue_color(0);
            return;
        }
        break;
    }
    case 861: {
        select_sequence(static_cast<int>(params_35c[2]));
        short sequence = sequence_id_13e;
        word_360 = 1;
        if (sequence == 0) {
            alpha_113 = 0;
            blue_110 = 0;
            green_111 = 0;
        }
        if (sequence == 1) {
            scale_x_11c = 2.0f;
            scale_y_120 = 0.2f;
            field_378 = 0.25f;
        }
        if (sequence == 2) {
            alpha_113 = 0;
            blue_110 = 0;
            green_111 = 0;
        }
        break;
    }
    case 900: {
        float scalar;
        select_sequence(static_cast<int>(params_35c[2]));
        float value = 0.25f;
        if (sequence_id_13e == 1) {
            scale_x_11c = 0.25f;
            scale_y_120 = value;
        }
        if (sequence_id_13e == 2) {
            set_hue_color(static_cast<int>(params_35c[3]));
            scalar = random_float(50);
            scalar = scalar * static_cast<double>(0.01f) + 0.75;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
        }
        if ((4 < sequence_id_13e) && (sequence_id_13e < 0xc)) {
            phase_index_194 = 1;
            rotation_12c = params_35c[0];
            return;
        }
        break;
    }
    case 901: {
        float scalar;
        select_sequence(static_cast<int>(params_35c[2]));
        float value = 0.1f;
        if (sequence_id_13e == 0) {
            scale_x_11c = 0.1f;
            scale_y_120 = value;
            if (1.0 < params_35c[3]) {
                reinterpret_cast<construction::AttackObject *>(this)->adopt_parent(
                    reinterpret_cast<construction::AttackObject *>(owner_398));
            }
        }
        if ((0 < sequence_id_13e) && (sequence_id_13e < 8)) {
            scalar = random_float(12);
            field_378 = (6.0 - scalar);
            scalar = random_float(360);
            rotation_12c = scalar;
            scalar = random_float(100);
            scalar = scalar * static_cast<double>(0.01f) + 0.75;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
        }
        if (sequence_id_13e == 8) {
            field_128 = 7e+01f;
            scalar = random_float(360);
            rotation_12c = scalar;
        }
        if (sequence_id_13e == 10) {
            scalar = random_float(15);
            scalar = scalar * static_cast<double>(0.1f) + 0.5;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            set_hue_color(static_cast<int>(params_35c[3]));
            return;
        }
        break;
    }
    case 902: {
        float payload[3];
        float scalar;
        index_18c = 2;
        select_sequence(static_cast<int>(params_35c[2]));
        float value = 0.3f;
        short sequence = sequence_id_13e;
        if ((sequence == 0) || (sequence == 1)) {
            phase_index_194 = 1;
            field_378 = value;
        }
        if (sequence == 2) {
            scalar = 0.0;
            do {
                payload[0] = (scalar * 360.0) / 7.0;
                payload[1] = 22.5f;
                payload[2] = 6.0f;
                const float sine = lookup_orientation_sine_quantized_abs(-payload[0]);
                const unsigned char layer = 1.0 - (sine + sine) >= 0.0 ? 1 : 0;
                spawn_unparented(820, x_ec, y_f0, facing_104, layer, reinterpret_cast<const unsigned *>(payload), 3);
                scalar = scalar + 1.0;
            } while (scalar < 7.0);
            phase_index_194 = 1;
            field_378 = 0.3f;
            return;
        }
        break;
    }
    case 910: {
        float scalar;
        select_sequence(static_cast<int>(params_35c[2]));
        if ((-1 < sequence_id_13e) && (sequence_id_13e < 7)) {
            float *const params = params_35c;
            phase_index_194 = 1;
            rotation_12c = params[0];
            motion_004.set_components(params[0], params[1]);
            scalar = random_float(40);
            scalar = scalar * static_cast<double>(0.01f) + static_cast<double>(0.8f);
            scale_x_11c = scalar;
            scale_y_120 = scalar;
        }
        if ((6 < sequence_id_13e) && (sequence_id_13e < 14)) {
            scalar = random_float(360);
            rotation_12c = scalar;
            motion_004.set_components(params_35c[0], params_35c[1]);
            scalar = random_float(20);
            scalar = scalar * static_cast<double>(0.1f) + 1.0;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            field_378 = 10.0 - random_float(20);
            return;
        }
        break;
    }
    case 970: {
        float scalar;
        MeirinEntryOwnerView *owner;
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            scalar = random_float(360);
            rotation_12c = scalar;
            scalar = random_float(12);
            field_378 = (scalar - 6.0);
            scalar = random_float(15);
            scalar = scalar * static_cast<double>(0.1f) + 0.5;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            set_hue_color(selector_random_roll(360));
            owner = owner_398;
            field_37c =
            static_cast<float>(facing_104 * owner->frame_data_158->offset_x_98) + owner->x_ec;
            field_380 =
            owner->y_f0 - static_cast<float>(owner->frame_data_158->offset_y_9c);
        }
        if (sequence_id_13e == 1) {
            scalar = random_float(360);
            rotation_12c = scalar;
            scalar = random_float(12);
            field_378 = (scalar - 6.0);
            scalar = random_float(15);
            owner = owner_398;
            scalar = scalar * static_cast<double>(0.1f) + 0.5;
            scale_x_11c = scalar;
            scale_y_120 = scalar;
            field_37c =
            static_cast<float>(facing_104 * owner->frame_data_158->offset_x_98) + owner->x_ec;
            field_380 =
            owner->y_f0 - static_cast<float>(owner->frame_data_158->offset_y_9c);
            return;
        }
        break;
    }
    case 989: {
        float payload[3];
        phase_index_194 = 1;
        rotation_12c = params_35c[0];
        select_sequence(static_cast<int>(params_35c[2]));
        if (sequence_id_13e == 0) {
            payload[0] = 0.0;
            payload[1] = 0.0;
            payload[2] = 1.0;
            spawn_parented(989, x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(payload), 3);
            red_112 = 0;
            green_111 = 0;
            blue_110 = 0;
        }
        if (sequence_id_13e == 1) {
            alpha_113 = 0;
            return;
        }
        break;
    }
    case 980:
        continue_action_980();
        return;
    case 990:
        flag_134 = 0;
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
        break;
    default:
        continue_default_action();
        break;
    }
}

} // namespace th123
