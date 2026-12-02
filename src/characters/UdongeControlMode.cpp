#include <stddef.h>
#include "characters/FighterInputPolicy.hpp"
#include "characters/CpuActionPolicies.hpp"

namespace th123 {

float __cdecl lookup_orientation_sine_quantized_abs(float);
float __cdecl lookup_orientation_cosine_quantized_abs(float);

// Pointer-only view of Udonge's primary fighter object and vtable.
class UdongeControlModeView : public FighterInputPolicyView {
public:
    virtual void slot54();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();

    void face_opponent_and_flip_horizontal_velocity();
    int spawn_owned_object(int, float, float, unsigned char, int, const void *, int);
    void dispatch_character_wave_handle(unsigned);

    unsigned char unknown_004[0xe8];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x10];
    signed char facing_104;
    unsigned char unknown_105[0x37];
    short action_13c;
    unsigned char unknown_13e[0x32];
    UdongeControlModeView *other_fighter_170;
    unsigned char unknown_174[0x10];
    short health_184;
    unsigned char unknown_186[0x460];
    signed char sequence_state_5e6;
    signed char sequence_state_5e7;
    FighterSequenceController sequence_controller_5e8;
    unsigned char unknown_5fc[0x158];
    int control_754;
    int control_758;
    int control_75c;
    int control_760;
    int control_764;
    int control_768;
    int control_76c;
    int control_770;
    unsigned char unknown_774[0x50];
    int command_flags_7c4;
    int command_flags_7c8;
    unsigned char unknown_7cc[0x4c];
    short policy_counter_818;
    short policy_counter_81a;
    short policy_counter_81c;
    short policy_counter_81e;
    short policy_counter_820;
    unsigned char unknown_822[0x32];
    float motion_x_854;
    float motion_y_858;
    float policy_x_85c;
    float policy_y_860;
    float policy_scale_864;
    signed char policy_active_868;
};

typedef char UdongeControl_action_offset[
offsetof(UdongeControlModeView, action_13c) == 0x13c ? 1 : -1];
typedef char UdongeControl_health_offset[
offsetof(UdongeControlModeView, health_184) == 0x184 ? 1 : -1];
typedef char UdongeControl_sequence_offset[
offsetof(UdongeControlModeView, sequence_controller_5e8) == 0x5e8 ? 1 : -1];
typedef char UdongeControl_counter_offset[
offsetof(UdongeControlModeView, policy_counter_818) == 0x818 ? 1 : -1];
typedef char UdongeControl_policy_offset[
offsetof(UdongeControlModeView, policy_x_85c) == 0x85c ? 1 : -1];
typedef char UdongeControl_flag_offset[
offsetof(UdongeControlModeView, policy_active_868) == 0x868 ? 1 : -1];

void UdongeControlModeView::update_control_mode()
{
    --policy_counter_81c;
    command_flags_7c4 = 0;
    command_flags_7c8 = 0;
    control_754 = 0;
    control_758 = 0;
    control_75c = 0;
    control_760 = 0;
    control_764 = 0;
    control_768 = 0;
    control_76c = 0;
    control_770 = 0;

    if (action_13c > 49 && action_13c < 150) {
        policy_counter_820 = 0;
        policy_counter_81e = 0;
        policy_counter_81a = 0;
        policy_counter_81c = 0;
        policy_counter_818 = 0;
    }
    if (action_13c <= 199) {
        policy_counter_820 = 0;
        policy_counter_818 = 0;
    }

    if (sequence_state_5e6 >= 1) {
        int record_id = sequence_controller_5e8.entry_at_checked(0)->record_id_00;
        if (record_id <= 11) {
            if (record_id < 8) {
                switch (record_id) {
                case 0:
                case 1:
                case 2:
                case 3:
                    if (policy_counter_81e == 0 &&
                    (action_13c == 700 || action_13c == 0)) {
                        set_action(770);
                        policy_counter_81e = 1;
                        return;
                    }
                    if (policy_counter_81e == 1) {
                        if (other_fighter_170->health_184 > 0) {
                            if (action_13c == 700 || action_13c == 0) {
                                face_opponent_and_flip_horizontal_velocity();
                                set_action(710);
                                policy_counter_81e = 2;
                                return;
                            }
                        } else {
                            policy_counter_81e = 1;
                        }
                    }
                    if (policy_counter_81e == 2 && other_fighter_170->health_184 > 0 &&
                    (action_13c == 700 || action_13c == 0)) {
                        face_opponent_and_flip_horizontal_velocity();
                        policy_x_85c = static_cast<float>(
                        static_cast<unsigned int>(selector_random_roll(15)));
                        policy_y_860 = static_cast<float>(
                        static_cast<float>(static_cast<unsigned int>(selector_random_roll(4))) + 8.0);
                        policy_scale_864 = 0.30000001192092896f;
                        set_action(701);
                        policy_counter_81e = 1;
                    }
                    return;

                case 4:
                case 5:
                case 6:
                case 7:
                    {
                        if (policy_counter_81e == 0) {
                            if (action_13c == 700 || action_13c == 0) {
                                set_action(770);
                                policy_counter_81e = 1;
                                policy_counter_820 = 0;
                                return;
                            }
                        }

                        if (policy_counter_81e >= 1 && action_13c != 770) {
                            ++policy_counter_820;
                            if ((policy_counter_820 % 3) == 0) {
                                const float phase = static_cast<float>(
                                static_cast<unsigned int>(selector_random_roll(360)));
                                const float radius = static_cast<float>(
                                static_cast<float>(static_cast<unsigned int>(selector_random_roll(200))) + 100.0);
                                float params[3];
                                params[0] = static_cast<float>(
                                static_cast<unsigned int>(selector_random_roll(360)));
                                params[1] = static_cast<float>(
                                static_cast<float>(static_cast<unsigned int>(selector_random_roll(8))) + 5.0);
                                params[2] = 4.0f;
                                spawn_owned_object(
                                910,
                                static_cast<float>(
                                lookup_orientation_cosine_quantized_abs(phase) * radius +
                                other_fighter_170->x_ec),
                                static_cast<float>(
                                lookup_orientation_sine_quantized_abs(phase) * radius +
                                other_fighter_170->y_f0 + 100.0f),
                                static_cast<unsigned char>(facing_104), 1,
                                params, 3);
                                dispatch_character_wave_handle(2);
                            }
                        }

                        if (policy_counter_81e == 1) {
                            if (action_13c == 700 || action_13c == 0) {
                                if (static_cast<unsigned int>(selector_random_roll(100)) < 50u) {
                                    face_opponent_and_flip_horizontal_velocity();
                                    policy_x_85c = static_cast<float>(
                                    static_cast<float>(static_cast<unsigned int>(selector_random_roll(5))) + 5.0);
                                    policy_y_860 = static_cast<float>(
                                    static_cast<float>(static_cast<unsigned int>(selector_random_roll(4))) + 12.0);
                                    policy_scale_864 = 0.30000001192092896f;
                                    set_action(701);
                                    policy_counter_81e = 3;
                                    return;
                                }
                                if (facing_104 == 1) {
                                    if (x_ec < 180.0f) {
                                        set_action(705);
                                        motion_x_854 = 6.0f;
                                        policy_counter_81c = static_cast<short>(selector_random_roll(30) + 60);
                                        return;
                                    }
                                    if (static_cast<unsigned int>(selector_random_roll(100)) > 50u) {
                                        set_action(705);
                                        motion_x_854 = 5.0f;
                                        policy_counter_81c = static_cast<short>(selector_random_roll(30) + 60);
                                        return;
                                    }
                                    set_action(706);
                                    motion_y_858 = -5.0f;
                                    policy_counter_81c = static_cast<short>(selector_random_roll(30) + 60);
                                    return;
                                }
                                if (x_ec > 1100.0f) {
                                    set_action(705);
                                    motion_x_854 = 5.0f;
                                    policy_counter_81c = static_cast<short>(selector_random_roll(30) + 60);
                                    return;
                                }
                                if (static_cast<unsigned int>(selector_random_roll(100)) <= 50u) {
                                    set_action(706);
                                    motion_y_858 = -6.0f;
                                } else {
                                    set_action(705);
                                    motion_x_854 = 6.0f;
                                }
                                policy_counter_81c = static_cast<short>(selector_random_roll(30) + 60);
                                return;
                            }
                            if ((action_13c == 705 || action_13c == 706) &&
                            policy_counter_81c <= 0) {
                                set_action(700);
                                policy_counter_81e = 3;
                                return;
                            }
                        }

                        if (policy_counter_81e == 3) {
                            if (other_fighter_170->health_184 <= 0) {
                                policy_counter_81e = 1;
                                return;
                            }
                            if (action_13c == 700 || action_13c == 0) {
                                face_opponent_and_flip_horizontal_velocity();
                                if (static_cast<unsigned int>(selector_random_roll(100)) <= 60u)
                                set_action(725);
                                else
                                set_action(726);
                                policy_counter_81e = 1;
                            }
                        }
                        return;
                    }

                default:
                    return;
                }
            } else {
                if (policy_counter_81e == 0 &&
                (action_13c == 700 || action_13c == 0)) {
                    set_action(770);
                    policy_counter_81e = 1;
                    return;
                }
                if (policy_counter_81e == 1) {
                    if (other_fighter_170->health_184 > 0) {
                        if (action_13c == 700 || action_13c == 0) {
                            face_opponent_and_flip_horizontal_velocity();
                            set_action(730);
                            policy_counter_81e = 2;
                            return;
                        }
                    } else {
                        policy_counter_81e = 1;
                    }
                }
                if (policy_counter_81e == 2 && other_fighter_170->health_184 > 0 &&
                policy_counter_81c <= 0 &&
                (action_13c == 700 || action_13c == 0)) {
                    face_opponent_and_flip_horizontal_velocity();
                    policy_x_85c = static_cast<float>(
                    static_cast<float>(static_cast<unsigned int>(selector_random_roll(5))) + 10.0);
                    policy_y_860 = static_cast<float>(
                    static_cast<float>(static_cast<unsigned int>(selector_random_roll(4))) + 8.0);
                    policy_scale_864 = 0.5f;
                    set_action(702);
                    policy_counter_81e = 1;
                }
                return;
            }
        } else {
            record_id -= 248;
            if (static_cast<unsigned int>(record_id) <= 7u) {
                if (action_13c == 700)
                set_action(0);
                update_cpu_action_policy();
            }
            return;
        }
    }
}

} // namespace th123
