#include <stddef.h>
#include "characters/FighterInputPolicy.hpp"
#include "characters/CpuActionPolicies.hpp"

namespace th123 {

extern int g_match_identifier;

// Pointer-only view of Sanae's primary fighter object and vtable.
class SanaeControlModeView : public FighterInputPolicyView {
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
    SanaeControlModeView *other_fighter_170;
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
    unsigned char unknown_822[0x3a];
    float policy_x_85c;
    float policy_y_860;
    float policy_scale_864;
    signed char policy_active_868;
};

typedef char SanaeControl_action_offset[
offsetof(SanaeControlModeView, action_13c) == 0x13c ? 1 : -1];
typedef char SanaeControl_health_offset[
offsetof(SanaeControlModeView, health_184) == 0x184 ? 1 : -1];
typedef char SanaeControl_sequence_offset[
offsetof(SanaeControlModeView, sequence_controller_5e8) == 0x5e8 ? 1 : -1];
typedef char SanaeControl_counter_offset[
offsetof(SanaeControlModeView, policy_counter_818) == 0x818 ? 1 : -1];
typedef char SanaeControl_policy_offset[
offsetof(SanaeControlModeView, policy_x_85c) == 0x85c ? 1 : -1];
typedef char SanaeControl_flag_offset[
offsetof(SanaeControlModeView, policy_active_868) == 0x868 ? 1 : -1];

void SanaeControlModeView::update_control_mode()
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
        if (health_184 <= 0)
        policy_active_868 = 0;
    }
    if (action_13c <= 199) {
        policy_counter_820 = 0;
        policy_counter_818 = 0;
    }
    if (sequence_state_5e6 < 1)
    return;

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
            policy_counter_81c = 0;
            set_action(770);
            policy_counter_81e = 3;
            return;
        }
        if (policy_counter_81e == 1 && (action_13c == 0 || action_13c == 700) &&
        other_fighter_170->health_184 > 0) {
            switch (g_match_identifier) {
            case 3:
                policy_counter_81c = static_cast<short>(selector_random_roll(90)) + 60;
                break;
            case 2:
                policy_counter_81c = static_cast<short>(selector_random_roll(120)) + 60;
                break;
            case 1:
                policy_counter_81c = static_cast<short>(selector_random_roll(180)) + 60;
                break;
            case 0:
                policy_counter_81c = static_cast<short>(selector_random_roll(240)) + 60;
                break;
            }
            policy_counter_81e = 3;
            set_action(710);
            return;
        }
        if (policy_counter_81e == 2) {
            policy_counter_81c = static_cast<short>(selector_random_roll(240)) + 60;
            if ((action_13c == 0 || action_13c == 700) && other_fighter_170->health_184 > 0) {
                switch (g_match_identifier) {
                case 3:
                    policy_counter_81c = static_cast<short>(selector_random_roll(90)) + 60;
                    break;
                case 2:
                    policy_counter_81c = static_cast<short>(selector_random_roll(120)) + 60;
                    break;
                case 1:
                    policy_counter_81c = static_cast<short>(selector_random_roll(180)) + 60;
                    break;
                case 0:
                    policy_counter_81c = static_cast<short>(selector_random_roll(240)) + 60;
                    break;
                }
                policy_counter_81e = 3;
                set_action(711);
                return;
            }
        }
        if (policy_counter_81e == 3 && (action_13c == 0 || action_13c == 700) &&
        other_fighter_170->health_184 > 0 && policy_counter_81c <= 0)
        policy_counter_81e = static_cast<short>(
        static_cast<unsigned>(selector_random_roll(100)) >= 50) + 1;
        return;

    case 4:
    case 5:
    case 6:
    case 7:
        if (policy_active_868 && is_in_hitstun()) {
            policy_counter_81e = static_cast<short>(
            static_cast<unsigned>(selector_random_roll(100)) > 50) + 1;
            policy_counter_81c = 0;
        }
        if (policy_counter_81e == 0 && !policy_active_868 &&
        (action_13c == 700 || action_13c == 0)) {
            policy_counter_81c = 600;
            set_action(770);
            policy_counter_81e = static_cast<short>(
            static_cast<unsigned>(selector_random_roll(100)) > 50) + 1;
            return;
        }
        if (policy_counter_81e == 1 && (action_13c == 0 || action_13c == 700) &&
        other_fighter_170->health_184 > 0) {
            if (policy_counter_81c <= 0) {
                policy_counter_81c = static_cast<short>(selector_random_roll(180)) + 600;
                policy_counter_81e = 2;
                set_action(721);
                return;
            }
            policy_counter_81e = 2;
            set_action(720);
            return;
        }
        if (policy_counter_81e == 2 && (action_13c == 0 || action_13c == 700) &&
        other_fighter_170->health_184 > 0) {
            face_opponent_and_flip_horizontal_velocity();
            if (x_ec < 640.0f) {
                if (facing_104 == 1) {
                    policy_x_85c = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(8))) + 3.0);
                    policy_y_860 = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(80))) *
                    static_cast<double>(0.1f) + 8.0);
                } else {
                    policy_x_85c = static_cast<float>(
                    -3.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(8))));
                    policy_y_860 = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(80))) *
                    static_cast<double>(0.1f) + 8.0);
                }
            } else {
                if (facing_104 == -1) {
                    policy_x_85c = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(8))) + 3.0);
                    policy_y_860 = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(80))) *
                    static_cast<double>(0.1f) + 8.0);
                } else {
                    policy_x_85c = static_cast<float>(
                    -3.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(8))));
                    policy_y_860 = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(80))) *
                    static_cast<double>(0.1f) + 8.0);
                }
            }
            policy_scale_864 = 0.5f;
            policy_counter_81e = 1;
            set_action(701);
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

} // namespace th123
