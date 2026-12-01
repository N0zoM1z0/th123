// JP1.10a 0x0050CF20: SakuyaObject primary slot +0x3C action entry initializer.
#include "characters/SakuyaObjectActionEntry.hpp"

namespace th123 {

#define MOTION reinterpret_cast<SakuyaEntryMotionView *>(reinterpret_cast<unsigned char *>(this) + 4)

__forceinline static void select_requested_sequence(SakuyaObjectEntryView *entry) {
    if (entry->parameters_35c[2] > 0.0f)
        entry->select_sequence(static_cast<int>(entry->parameters_35c[2]));
}

__forceinline static void spawn_entry_child(SakuyaObjectEntryView *entry, int action,
                                            const float *payload, int count) {
    entry->spawn_parented(action, entry->x_ec, entry->y_f0, entry->facing_104, -1,
                          reinterpret_cast<const unsigned *>(payload), count);
}

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

void SakuyaObjectEntryView::initialize_action_entry() {
    velocity_x_f4 = 0.0f;
    velocity_y_f8 = 0.0f;
    field_378 = 0.0f;
    field_37c = 0.0f;
    field_380 = 0.0f;
    field_384 = 0.0f;
    field_394 = 0;
    field_388 = 0.0f;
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
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        if (sequence_id_13e <= 2) {
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            spawn_entry_child(this, 800, payload, 3);
        }
        if (sequence_id_13e >= 4 && sequence_id_13e <= 6) {
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 7.0f;
            spawn_entry_child(this, 800, payload, 3);
        }
        break;
    }
    case 801: {
        float payload[3];
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        if (sequence_id_13e <= 2) {
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            spawn_entry_child(this, 801, payload, 3);
        }
        break;
    }
    case 802:
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        if (sequence_id_13e <= 2)
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
        break;
    case 803: {
        float payload[3];
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        field_37c = 255.0f;
        select_requested_sequence(this);
        if (sequence_id_13e == 0 || sequence_id_13e == 3) {
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            payload[0] = field_12c;
            payload[1] = 0.0f;
            payload[2] = 2.0f;
            spawn_entry_child(this, 803, payload, 3);
        }
        break;
    }
    case 804:
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        break;
    case 805:
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        break;
    case 810:
        field_124 = 0.0f;
        field_18c = 0;
        field_128 = 0.0f;
        field_360 = 1;
        select_requested_sequence(this);
        break;
    case 811: {
        float payload[3];
        field_18c = 1;
        phase_index_194 = 3;
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            field_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
            payload[0] = field_12c;
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            spawn_entry_child(this, 811, payload, 3);
        }
        break;
    }
    case 812: {
        float payload[3];
        field_18c = 2;
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 1.0f;
            spawn_entry_child(this, 812, payload, 3);
        }
        break;
    }
    case 813:
        field_378 = 1.0f;
        field_18c = 3;
        field_360 = 1;
        select_requested_sequence(this);
        if (sequence_id_13e <= 5) {
            field_12c = random_float(90) - 45.0;
            field_36c = static_cast<short>(selector_random_roll(11));
            field_36e = static_cast<short>(selector_random_roll(11));
            field_370 = static_cast<short>(selector_random_roll(11));
            field_372 = static_cast<short>(selector_random_roll(5));
            field_374 = static_cast<short>(selector_random_roll(5));
            velocity_x_f4 = random_float(9) - 4.0;
            velocity_y_f8 = -random_float(10) * static_cast<double>(0.1f);
        }
        if (sequence_id_13e == 6 || sequence_id_13e == 7 || sequence_id_13e == 9 || sequence_id_13e == 10) {
            velocity_y_f8 = parameters_35c[1];
            velocity_x_f4 = parameters_35c[0];
        }
        break;
    case 815: {
        float payload[4];
        field_124 = 0.0f;
        field_18c = 4;
        field_128 = 0.0f;
        field_36c = static_cast<short>(static_cast<int>(x_ec));
        field_36e = static_cast<short>(static_cast<int>(y_f0));
        phase_index_194 = 4;
        if (owner_398->skill_6a8 >= 2)
            phase_index_194 = 5;
        if (owner_398->skill_6a8 >= 4)
            phase_index_194 = 6;
        phase_state_190 = 0;
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            if (parameters_35c[0] == 0.0f) {
                float const count = owner_398->skill_6a8 + 8.0;
                if (facing_104 == 1) {
                    for (float n = 0.0f; n < count - 1.0; n += 1.0) {
                        payload[0] = (n + 1.0) * (360.0 / count);
                        payload[1] = parameters_35c[1];
                        payload[2] = 0.0f;
                        payload[3] = parameters_35c[3];
                        spawn_parented(815, x_ec, y_f0, facing_104, 1,
                                       reinterpret_cast<const unsigned *>(payload), 4);
                    }
                    for (float n = 0.0f; n < count; n += 1.0) {
                        payload[0] = n * (360.0 / count);
                        payload[1] = parameters_35c[1];
                        payload[2] = 0.0f;
                        payload[3] = parameters_35c[3];
                        spawn_parented(815, x_ec, y_f0, static_cast<unsigned char>(-static_cast<signed char>(facing_104)), 1,
                                       reinterpret_cast<const unsigned *>(payload), 4);
                    }
                }
            }
            if (parent_39c)
                attach_parent_link(parent_39c);
        }
        if (sequence_id_13e == 2)
            field_378 = 0.5f;
        if (sequence_id_13e == 3)
            field_378 = 0.5f;
        if (sequence_id_13e == 4)
            field_378 = 0.6f;
        if (sequence_id_13e == 5)
            field_12c = parameters_35c[0];
        break;
    }
    case 816: {
        float payload[3];
        field_37c = 255.0f;
        field_18c = 5;
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            if (owner_398->skill_6a9 == 4) {
                phase_index_194 = 6;
                if (parameters_35c[3] == 1.0f)
                    phase_index_194 = 7;
            } else {
                phase_index_194 = 5;
                if (parameters_35c[3] == 1.0f)
                    phase_index_194 = 6;
            }
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            field_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
            payload[0] = field_12c;
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            spawn_entry_child(this, 816, payload, 3);
        }
        if (sequence_id_13e == 4) {
            if (owner_398->skill_6a9 == 4) {
                phase_index_194 = 5;
                if (parameters_35c[3] == 1.0f)
                    phase_index_194 = 7;
            } else if (owner_398->skill_6a9 == 3) {
                phase_index_194 = 4;
                if (parameters_35c[3] == 1.0f)
                    phase_index_194 = 6;
            } else {
                phase_index_194 = 3;
                if (parameters_35c[3] == 1.0f)
                    phase_index_194 = 5;
            }
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            field_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
            payload[0] = field_12c;
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            spawn_entry_child(this, 816, payload, 3);
        }
        if (sequence_id_13e == 8)
            field_12c = parameters_35c[0];
        break;
    }
    case 817:
        field_18c = 6;
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        if (sequence_id_13e <= 2)
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
        break;
    case 818:
        field_18c = 7;
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        phase_state_190 = 0;
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            field_360 = 1;
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
        }
        if (sequence_id_13e == 2) {
            field_360 = 1;
            field_11c = 1.5f;
            field_120 = 1.5f;
        }
        break;
    case 820: {
        field_18c = 8;
        phase_index_194 = 1;
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            float payload[3];
            field_378 = 7.0f;
            field_360 = 1;
            x_ec = lookup_orientation_cosine_quantized_abs(-parameters_35c[0]) * parameters_35c[1] * static_cast<signed char>(facing_104) + owner_398->opponent_168->x_ec;
            y_f0 = owner_398->opponent_168->y_f0 - lookup_orientation_sine_quantized_abs(-parameters_35c[0]) * parameters_35c[1] + 100.0;
            payload[0] = field_12c;
            payload[1] = 0.0f;
            payload[2] = 4.0f;
            spawn_entry_child(this, 820, payload, 3);
        }
        if (sequence_id_13e == 1) {
            float payload[3];
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            replace_secondary(994, 6.0f, 10, 2, 2);
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 2.0f;
            spawn_entry_child(this, 821, payload, 3);
        }
        if (sequence_id_13e == 2) {
            field_12c = parameters_35c[0];
            owner_398->dispatch_character_wave_handle(11);
        }
        if (sequence_id_13e == 4)
            field_360 = 1;
        break;
    }
    case 821: {
        float payload[3];
        field_18c = 9;
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            spawn_entry_child(this, 821, payload, 3);
        }
        if (sequence_id_13e == 1) {
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            replace_secondary(994, 6.0f, 10, 2, 2);
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 2.0f;
            spawn_entry_child(this, 821, payload, 3);
        }
        break;
    }
    case 822: {
        float payload[3];
        field_18c = 10;
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 4.0f;
            spawn_entry_child(this, 822, payload, 3);
        }
        if (sequence_id_13e == 2) {
            alpha_113 = 128;
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            spawn_entry_child(this, 822, payload, 3);
            field_114 = 1;
        }
        if (sequence_id_13e == 3)
            alpha_113 = 0;
        break;
    }
    case 823:
        field_18c = 11;
        field_12c = parameters_35c[0];
        field_360 = 1;
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            phase_index_194 = 1;
            field_114 = 1;
        }
        if (sequence_id_13e == 6) {
            phase_index_194 = 1;
            field_114 = 1;
        }
        break;
    case 849:
        field_360 = 1;
        select_requested_sequence(this);
        break;
    case 850:
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        break;
    case 851:
        field_360 = 1;
        alpha_113 = 0;
        select_requested_sequence(this);
        break;
    case 852: {
        field_120 = field_11c = static_cast<float>(random_float(7) * static_cast<double>(0.1f) + 1.0);
        field_124 = static_cast<unsigned>(selector_random_roll(50)) + 30.0f + (static_cast<unsigned>(selector_random_roll(100)) < 50) * 180;
        field_12c = random_float(60);
        field_128 = random_float(90) - 25.0;
        select_requested_sequence(this);
        if (sequence_id_13e == 0)
            velocity_x_f4 = random_float(12);
        if (sequence_id_13e == 1) {
            phase_index_194 = 1;
            MOTION->set_components(static_cast<float>(random_float(90) - 45.0), 20.0f);
        }
        break;
    }
    case 853: {
        float payload[4];
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        if (sequence_id_13e == 1) {
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 4.0f;
            payload[3] = 0.0f;
            spawn_entry_child(this, 853, payload, 4);
            payload[2] = 5.0f;
            spawn_entry_child(this, 853, payload, 4);
        }
        break;
    }
    case 854:
        field_360 = 1;
        alpha_113 = 0;
        select_requested_sequence(this);
        break;
    case 855:
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            velocity_x_f4 = random_float(12);
            field_120 = field_11c = static_cast<float>(random_float(9) * static_cast<double>(0.1f) + static_cast<double>(1.7f));
            field_124 = static_cast<unsigned>(selector_random_roll(50)) + 30.0f + (static_cast<unsigned>(selector_random_roll(100)) < 50) * 180;
            field_12c = random_float(60);
            field_128 = random_float(90) - 25.0;
        }
        if (sequence_id_13e == 1) {
            field_120 = 2.0f;
            parameters_35c[1] = 60.0f;
            parameters_35c[0] = static_cast<unsigned>(selector_random_roll(40)) - 20.0f;
            field_12c = parameters_35c[0];
        }
        if (sequence_id_13e == 2) {
            phase_index_194 = 1;
            MOTION->set_components(static_cast<float>(random_float(80) - 40.0), 60.0f);
        }
        break;
    case 856: {
        float payload[3];
        phase_index_194 = 1;
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            field_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
            payload[0] = field_12c;
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            spawn_entry_child(this, 856, payload, 3);
        }
        break;
    }
    case 857: {
        float payload[3];
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        if (sequence_id_13e == 0 || sequence_id_13e == 1) {
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            if (sequence_id_13e == 0) {
                payload[0] = parameters_35c[0];
                payload[1] = 0.0f;
                payload[2] = 2.0f;
                spawn_entry_child(this, 857, payload, 3);
            }
            if (sequence_id_13e == 1) {
                payload[0] = parameters_35c[0];
                payload[1] = 0.0f;
                payload[2] = 3.0f;
                spawn_entry_child(this, 857, payload, 3);
            }
        }
        break;
    }
    case 858: {
        float payload[4];
        phase_index_194 = 1;
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 1.0f;
            payload[3] = 0.0f;
            spawn_entry_child(this, 858, payload, 3);
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
        }
        if (sequence_id_13e == 2) {
            payload[0] = 0.0f;
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            payload[3] = 0.0f;
            spawn_unparented(858, x_ec, y_f0, facing_104, 1,
                             reinterpret_cast<const unsigned *>(payload), 4);
        }
        break;
    }
    case 859: {
        float payload[4];
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            field_11c = 0.0f;
            field_120 = 0.0f;
            alpha_113 = 128;
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 1.0f;
            spawn_parented(859, x_ec, y_f0, 1, -1, reinterpret_cast<const unsigned *>(payload), 3);
            payload[2] = 2.0f;
            spawn_parented(859, x_ec, y_f0, 1, -1, reinterpret_cast<const unsigned *>(payload), 3);
            payload[2] = 3.0f;
            spawn_parented(859, x_ec, y_f0, 1, -1, reinterpret_cast<const unsigned *>(payload), 3);
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
        }
        if (sequence_id_13e == 1) {
            field_11c = 0.0f;
            field_120 = 0.0f;
        }
        if (sequence_id_13e == 2) {
            field_12c = random_float(360);
            field_11c = 0.0f;
            field_120 = 0.0f;
        }
        if (sequence_id_13e == 3) {
            field_12c = random_float(360);
            field_11c = 0.0f;
            field_120 = 0.0f;
        }
        if (sequence_id_13e == 4)
            field_378 = 0.75f;
        if (sequence_id_13e == 5)
            field_378 = 0.75f;
        if (sequence_id_13e == 6)
            field_378 = 0.9f;
        break;
    }
    case 860: {
        float payload[3];
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            replace_secondary(990, 4.0f, 10, 1, 2);
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            field_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
        }
        if (sequence_id_13e == 2) {
            payload[0] = 0.0f;
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            spawn_unparented(860, x_ec, y_f0, facing_104, 1,
                             reinterpret_cast<const unsigned *>(payload), 3);
        }
        if (sequence_id_13e == 3)
            field_378 = 0.4f;
        if (sequence_id_13e == 4) {
            phase_index_194 = 10;
            replace_secondary(990, 15.0f, 20, 1, 2);
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 1.0f;
            spawn_entry_child(this, 860, payload, 3);
            payload[2] = 5.0f;
            spawn_entry_child(this, 860, payload, 3);
            payload[2] = 6.0f;
            spawn_entry_child(this, 860, payload, 3);
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            field_12c = parameters_35c[0];
        }
        if (sequence_id_13e == 8) {
            phase_index_194 = 8;
            replace_secondary(990, 15.0f, 20, 1, 2);
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 1.0f;
            spawn_entry_child(this, 860, payload, 3);
            payload[2] = 5.0f;
            spawn_entry_child(this, 860, payload, 3);
            payload[2] = 6.0f;
            spawn_entry_child(this, 860, payload, 3);
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            field_12c = parameters_35c[0];
        }
        if (sequence_id_13e == 5) {
            field_11c = 2.0f;
            field_120 = 2.0f;
        }
        if (sequence_id_13e == 6) {
            field_11c = 2.0f;
            field_120 = 2.0f;
            field_378 = 0.4f;
        }
        if (sequence_id_13e == 7)
            field_378 = 0.4f;
        break;
    }
    case 861: {
        float payload[3];
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            field_360 = 1;
            alpha_113 = 0;
        }
        if (sequence_id_13e == 1) {
            field_114 = 1;
            alpha_113 = 128;
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 2.0f;
            spawn_entry_child(this, 861, payload, 3);
        }
        if (sequence_id_13e == 2)
            alpha_113 = 0;
        if (sequence_id_13e == 3) {
            field_360 = 1;
            alpha_113 = 128;
        }
        break;
    }
    case 862: {
        float payload[3];
        field_360 = 1;
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            float sub_payload[4];
            field_11c = 0.0f;
            field_120 = 0.0f;
            alpha_113 = 128;
            sub_payload[0] = parameters_35c[0];
            sub_payload[1] = 0.0f;
            sub_payload[2] = 1.0f;
            spawn_parented(859, x_ec, y_f0, 1, -1, reinterpret_cast<const unsigned *>(sub_payload), 3);
            sub_payload[2] = 2.0f;
            spawn_parented(859, x_ec, y_f0, 1, -1, reinterpret_cast<const unsigned *>(sub_payload), 3);
            sub_payload[2] = 3.0f;
            spawn_parented(859, x_ec, y_f0, 1, -1, reinterpret_cast<const unsigned *>(sub_payload), 3);
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
        }
        if (sequence_id_13e == 1) {
            field_11c = 0.0f;
            field_120 = 0.0f;
            payload[0] = 0.0f;
            payload[1] = 0.0f;
            payload[2] = 2.0f;
            spawn_parented(862, x_ec, y_f0, 1, 1, reinterpret_cast<const unsigned *>(payload), 3);
            payload[2] = 3.0f;
            spawn_parented(862, x_ec, y_f0, 1, 1, reinterpret_cast<const unsigned *>(payload), 3);
            payload[0] = random_float(360);
            payload[1] = 15.0f;
            payload[2] = 4.0f;
            spawn_unparented(862, x_ec, y_f0, 1, 1, reinterpret_cast<const unsigned *>(payload), 3);
            payload[0] = random_float(360);
            payload[1] = 15.0f;
            payload[2] = 5.0f;
            spawn_unparented(862, x_ec, y_f0, 1, 1, reinterpret_cast<const unsigned *>(payload), 3);
            payload[0] = random_float(360);
            payload[1] = -15.0f;
            payload[2] = 6.0f;
            spawn_unparented(862, x_ec, y_f0, 1, 1, reinterpret_cast<const unsigned *>(payload), 3);
        }
        if (sequence_id_13e == 2) {
            field_12c = 0.0f;
            field_11c = 0.0f;
            field_120 = 0.0f;
        }
        if (sequence_id_13e == 3) {
            field_12c = 0.0f;
            field_11c = 0.0f;
            field_120 = 0.0f;
        }
        if (sequence_id_13e == 4)
            field_378 = 0.75f;
        if (sequence_id_13e == 5)
            field_378 = 0.75f;
        if (sequence_id_13e == 6)
            field_378 = 0.9f;
        if (sequence_id_13e == 7) {
            field_12c = parameters_35c[0];
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            phase_index_194 = 1;
        }
        if (sequence_id_13e == 8)
            field_360 = 1;
        if (sequence_id_13e == 9) {
            field_360 = 1;
            field_378 += 3.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(7)));
            field_37c += 5.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(11)));
            field_380 += 5.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(11)));
            field_124 = random_float(360);
            field_128 = random_float(360);
            field_12c = random_float(360);
        }
        if (sequence_id_13e == 10)
            field_360 = 1;
        break;
    }
    case 900: {
        float payload[3];
        phase_index_194 = 1;
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            field_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
            payload[0] = field_12c;
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            spawn_entry_child(this, 856, payload, 3);
        }
        break;
    }
    case 901: {
        select_requested_sequence(this);
        if (sequence_id_13e == 0) {
            float payload[4];
            field_11c = 0.0f;
            field_120 = 0.0f;
            alpha_113 = 128;
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 1.0f;
            spawn_parented(901, x_ec, y_f0, 1, -1, reinterpret_cast<const unsigned *>(payload), 3);
            payload[2] = 2.0f;
            spawn_parented(901, x_ec, y_f0, 1, -1, reinterpret_cast<const unsigned *>(payload), 3);
            payload[2] = 3.0f;
            spawn_parented(901, x_ec, y_f0, 1, -1, reinterpret_cast<const unsigned *>(payload), 3);
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
        }
        if (sequence_id_13e == 1) {
            field_11c = 0.0f;
            field_120 = 0.0f;
        }
        if (sequence_id_13e == 2) {
            field_12c = random_float(360);
            field_11c = 0.0f;
            field_120 = 0.0f;
        }
        if (sequence_id_13e == 3) {
            field_12c = random_float(360);
            field_11c = 0.0f;
            field_120 = 0.0f;
        }
        if (sequence_id_13e == 4)
            field_378 = 0.75f;
        if (sequence_id_13e == 5)
            field_378 = 0.75f;
        if (sequence_id_13e == 6)
            field_378 = 0.9f;
        if (sequence_id_13e == 7) {
            float payload[3];
            double const heading = parameters_35c[0];
            phase_index_194 = 1;
            field_12c = heading;
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 8.0f;
            spawn_entry_child(this, 901, payload, 3);
        }
        if (sequence_id_13e == 8)
            field_12c = parameters_35c[0];
        break;
    }
    case 920: {
        float payload[3];
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        if (sequence_id_13e <= 1) {
            field_37c = 10.0f;
            field_378 = random_float(10) + 20.0;
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                field_378 *= -1.0;
            phase_index_194 = 1;
            field_360 = 1;
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            spawn_entry_child(this, 920, payload, 3);
        }
        if (sequence_id_13e == 2) {
            phase_index_194 = 1;
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            spawn_entry_child(this, 920, payload, 3);
        }
        if (sequence_id_13e == 3) {
            field_360 = 1;
            field_12c = parameters_35c[0];
        }
        break;
    }
    case 930: {
        float payload[3];
        field_12c = parameters_35c[0];
        select_requested_sequence(this);
        if (sequence_id_13e <= 1) {
            field_37c = 10.0f;
            field_378 = random_float(10) + 20.0;
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                field_378 *= -1.0;
            phase_index_194 = 1;
            field_360 = 1;
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            spawn_entry_child(this, 930, payload, 3);
        }
        if (sequence_id_13e == 2) {
            phase_index_194 = 1;
            MOTION->set_components(parameters_35c[0], parameters_35c[1]);
            payload[0] = parameters_35c[0];
            payload[1] = 0.0f;
            payload[2] = 3.0f;
            spawn_entry_child(this, 930, payload, 3);
        }
        if (sequence_id_13e == 3) {
            field_360 = 1;
            field_12c = parameters_35c[0];
        }
        break;
    }
    case 980:
        continue_action_980();
        break;
    case 998:
        break;
    case 999:
        select_sequence(static_cast<int>(parameters_35c[2]));
        if (sequence_id_13e == 4) {
            velocity_x_f4 = parameters_35c[0];
            velocity_y_f8 = parameters_35c[1];
        }
        break;
    default:
        continue_default_action();
        break;
    }
}

#undef MOTION

} // namespace th123
