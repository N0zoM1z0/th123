#include <stddef.h>
#include <stdlib.h>
#include "characters/FighterInputPolicy.hpp"
#include "characters/CpuActionPolicies.hpp"

namespace th123 {

// Pointer-only view of Meirin's primary fighter object and vtable.
class MeirinControlModeView : public FighterInputPolicyView {
public:
    virtual void slot54();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();

    unsigned char is_in_hitstun();
    void face_opponent_and_flip_horizontal_velocity();

    unsigned char unknown_004[0xe8];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x10];
    signed char facing_104;
    unsigned char unknown_105[0x37];
    short action_13c;
    unsigned char unknown_13e[0x32];
    MeirinControlModeView *other_fighter_170;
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
    short policy_counter_822;
    unsigned char unknown_824[0x30];
    float motion_x_854;
    unsigned char unknown_858[4];
    float policy_x_85c;
    float policy_y_860;
    float policy_scale_864;
    signed char policy_active_868;
};

typedef char MeirinControl_action_offset[
offsetof(MeirinControlModeView, action_13c) == 0x13c ? 1 : -1];
typedef char MeirinControl_health_offset[
offsetof(MeirinControlModeView, health_184) == 0x184 ? 1 : -1];
typedef char MeirinControl_sequence_offset[
offsetof(MeirinControlModeView, sequence_controller_5e8) == 0x5e8 ? 1 : -1];
typedef char MeirinControl_counter_offset[
offsetof(MeirinControlModeView, policy_counter_818) == 0x818 ? 1 : -1];
typedef char MeirinControl_policy_offset[
offsetof(MeirinControlModeView, policy_x_85c) == 0x85c ? 1 : -1];
typedef char MeirinControl_flag_offset[
offsetof(MeirinControlModeView, policy_active_868) == 0x868 ? 1 : -1];

void MeirinControlModeView::update_control_mode()
{
    command_flags_7c4 = 0;
    command_flags_7c8 = 0;
    const int signed_distance = static_cast<int>(other_fighter_170->x_ec - x_ec);
    --policy_counter_81c;
    const float distance = static_cast<float>(abs(signed_distance));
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
        if (health_184 <= 0)
        policy_active_868 = 0;
    }
    if (action_13c <= 199) {
        policy_counter_820 = 0;
        policy_counter_818 = 0;
    }
    if (sequence_state_5e6 >= 1) {
        const short record_id = sequence_controller_5e8.entry_at_checked(0)->record_id_00;
        switch (record_id) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (policy_active_868 && is_in_hitstun()) {
                policy_counter_81e = 1;
                policy_counter_81c = 0;
            }
            if (policy_counter_81e == 0 && !policy_active_868 &&
            (action_13c == 700 || action_13c == 0)) {
                policy_counter_81c = 600;
                set_action(770);
                policy_counter_81e = 1;
                return;
            }
            if (policy_counter_81e == 1 && other_fighter_170->health_184 > 0 &&
            (action_13c == 700 || action_13c == 0)) {
                if (distance <= 300.0f) {
                    if (static_cast<unsigned>(selector_random_roll(100)) <= 25) {
                        policy_counter_81e = 20;
                        return;
                    }
                    if (static_cast<float>(static_cast<unsigned>(selector_random_roll(100))) <= 35 - (policy_counter_822 == 10) * 10) {
                        policy_counter_81e = 10;
                        policy_counter_822 = 10;
                        return;
                    }
                    if (static_cast<float>(static_cast<unsigned>(selector_random_roll(100))) <= 35 - (policy_counter_822 == 12) * 10) {
                        policy_counter_81e = 12;
                        policy_counter_822 = 12;
                        return;
                    }
                    policy_counter_81e = 11;
                    policy_counter_822 = 11;
                    return;
                } else if (distance <= 600.0f) {
                    if (static_cast<unsigned>(selector_random_roll(100)) <= 10) {
                        policy_counter_81e = 20;
                        return;
                    }
                    if (static_cast<float>(static_cast<unsigned>(selector_random_roll(100))) <= 20.0f) {
                        policy_counter_81e = 21;
                        motion_x_854 = static_cast<float>(
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(10))) + 20.0);
                        return;
                    }
                    if (static_cast<float>(static_cast<unsigned>(selector_random_roll(100))) <= 25 - (policy_counter_822 == 12) * 10) {
                        policy_counter_81e = 12;
                        policy_counter_822 = 12;
                        return;
                    }
                    if (static_cast<float>(static_cast<unsigned>(selector_random_roll(100))) <= 25 - (policy_counter_822 == 10) * 10) {
                        policy_counter_81e = 10;
                        policy_counter_822 = 10;
                        return;
                    }
                    policy_counter_81e = 11;
                    policy_counter_822 = 11;
                    return;
                } else {
                    if (static_cast<unsigned>(selector_random_roll(100)) <= 40) {
                        policy_counter_81e = 21;
                        motion_x_854 = static_cast<float>(
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(20))) + 40.0);
                        return;
                    }
                    if (static_cast<float>(static_cast<unsigned>(selector_random_roll(100))) <= 25 - (policy_counter_822 == 10) * 10) {
                        policy_counter_81e = 10;
                        policy_counter_822 = 10;
                        return;
                    }
                    if (static_cast<float>(static_cast<unsigned>(selector_random_roll(100))) <= 25 - (policy_counter_822 == 11) * 10) {
                        policy_counter_81e = 11;
                        policy_counter_822 = 11;
                        return;
                    }
                    policy_counter_81e = 12;
                    policy_counter_822 = 12;
                }
            }
            if (policy_counter_81e == 2 && other_fighter_170->health_184 > 0 &&
            (action_13c == 700 || action_13c == 0)) {
                if (distance <= 300.0f) {
                    if (static_cast<float>(static_cast<unsigned>(selector_random_roll(100))) <= (3 - (policy_counter_822 == 10)) * 10) {
                        policy_counter_81e = 10;
                        policy_counter_822 = 10;
                        return;
                    }
                    if (static_cast<float>(static_cast<unsigned>(selector_random_roll(100))) <= (4 - (policy_counter_822 == 12)) * 10) {
                        policy_counter_81e = 12;
                        policy_counter_822 = 12;
                        return;
                    }
                    policy_counter_81e = 11;
                    policy_counter_822 = 11;
                    return;
                }
                if (distance <= 600.0f) {
                    if (static_cast<float>(static_cast<unsigned>(selector_random_roll(100))) <= (3 - (policy_counter_822 == 12)) * 10) {
                        policy_counter_81e = 12;
                        policy_counter_822 = 12;
                        return;
                    }
                    if (static_cast<float>(static_cast<unsigned>(selector_random_roll(100))) <= (3 - (policy_counter_822 == 10)) * 10) {
                        policy_counter_81e = 10;
                        policy_counter_822 = 10;
                        return;
                    }
                    policy_counter_81e = 11;
                    policy_counter_822 = 11;
                    return;
                }
                if (distance >= 600.0f) {
                    if (static_cast<float>(static_cast<unsigned>(selector_random_roll(100))) <= (3 - (policy_counter_822 == 10)) * 10) {
                        policy_counter_81e = 10;
                        policy_counter_822 = 10;
                        return;
                    }
                    if (static_cast<float>(static_cast<unsigned>(selector_random_roll(100))) <= 25 - (policy_counter_822 == 11) * 10) {
                        policy_counter_81e = 11;
                        policy_counter_822 = 11;
                        return;
                    }
                    policy_counter_81e = 12;
                    policy_counter_822 = 12;
                }
            }
            if (policy_counter_81e == 10) {
                if (other_fighter_170->health_184 > 0) {
                    if (action_13c == 700 || action_13c == 0) {
                        face_opponent_and_flip_horizontal_velocity();
                        set_action(710);
                        policy_counter_81e = 1;
                        return;
                    }
                } else {
                    policy_counter_81e = 1;
                }
            }
            if (policy_counter_81e == 11) {
                if (other_fighter_170->health_184 > 0) {
                    if (action_13c == 700 || action_13c == 0) {
                        face_opponent_and_flip_horizontal_velocity();
                        set_action(711);
                        policy_counter_81e = 1;
                        return;
                    }
                } else {
                    policy_counter_81e = 1;
                }
            }
            if (policy_counter_81e == 12) {
                if (other_fighter_170->health_184 > 0) {
                    if (action_13c == 700 || action_13c == 0) {
                        face_opponent_and_flip_horizontal_velocity();
                        set_action(712);
                        policy_counter_81e = 1;
                        return;
                    }
                } else {
                    policy_counter_81e = 1;
                }
            }
            if (policy_counter_81e == 20) {
                if (other_fighter_170->health_184 > 0) {
                    if (action_13c == 700 || action_13c == 0) {
                        face_opponent_and_flip_horizontal_velocity();
                        policy_x_85c = static_cast<float>(-static_cast<float>(static_cast<unsigned>(selector_random_roll(5))) - 10.0);
                        policy_y_860 = static_cast<float>(
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(15))) *
                        static_cast<double>(0.1f) + 5.0);
                        policy_scale_864 = 0.5f;
                        set_action(708);
                        policy_counter_81e = 2;
                        return;
                    }
                } else {
                    policy_counter_81e = 1;
                }
            }
            if (policy_counter_81e == 21) {
                if (other_fighter_170->health_184 > 0) {
                    if (action_13c == 700 || action_13c == 0) {
                        face_opponent_and_flip_horizontal_velocity();
                        policy_x_85c = static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(5))) + 10.0);
                        policy_y_860 = static_cast<float>(
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(15))) *
                        static_cast<double>(0.1f) + 5.0);
                        policy_scale_864 = 0.5f;
                        set_action(707);
                        policy_counter_81e = 2;
                        return;
                    }
                } else {
                    policy_counter_81e = 1;
                    return;
                }
            }
            return;

        case 4:
        case 5:
        case 6:
        case 7:
            if (policy_active_868 && is_in_hitstun()) {
                policy_counter_81e = static_cast<short>(selector_random_roll(2)) + 1;
                policy_counter_81c = 180;
            }
            if (policy_counter_81e == 0 && !policy_active_868 &&
            (action_13c == 700 || action_13c == 0)) {
                policy_counter_81c = 600;
                set_action(770);
                policy_counter_81e = static_cast<short>(selector_random_roll(2)) + 1;
                return;
            }
            if (policy_counter_81e == 1 && other_fighter_170->health_184 > 0 &&
            (action_13c == 700 || action_13c == 0)) {
                face_opponent_and_flip_horizontal_velocity();
                set_action(720);
                policy_counter_81c = 60;
                policy_counter_81e = 2;
                return;
            }
            if (policy_counter_81e == 2 && other_fighter_170->health_184 > 0 &&
            (action_13c == 700 || action_13c == 0)) {
                face_opponent_and_flip_horizontal_velocity();
                set_action(721);
                policy_counter_81e = 1;
                policy_counter_81c = 60;
            }
            return;

        case 248:
        case 249:
        case 250:
        case 251:
        case 252:
        case 253:
        case 254:
        case 255:
            if (action_13c == 700)
            set_action(0);
            update_cpu_action_policy();
            return;
        }
    }
}

} // namespace th123
