#include <stddef.h>
#include "characters/FighterInputPolicy.hpp"
#include "characters/CpuActionPolicies.hpp"

namespace th123 {

// Pointer-only view of Aya's primary fighter object and vtable.
class AyaControlModeView : public FighterInputPolicyView {
public:
    virtual void slot54();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();

    void face_opponent_and_flip_horizontal_velocity();

    unsigned char unknown_004[0xe8];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x10];
    signed char facing_104;
    unsigned char unknown_105[0x37];
    short action_13c;
    unsigned char unknown_13e[0x32];
    AyaControlModeView *other_fighter_170;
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

typedef char AyaControl_action_offset[
offsetof(AyaControlModeView, action_13c) == 0x13c ? 1 : -1];
typedef char AyaControl_health_offset[
offsetof(AyaControlModeView, health_184) == 0x184 ? 1 : -1];
typedef char AyaControl_sequence_offset[
offsetof(AyaControlModeView, sequence_controller_5e8) == 0x5e8 ? 1 : -1];
typedef char AyaControl_counter_offset[
offsetof(AyaControlModeView, policy_counter_818) == 0x818 ? 1 : -1];
typedef char AyaControl_policy_offset[
offsetof(AyaControlModeView, policy_x_85c) == 0x85c ? 1 : -1];
typedef char AyaControl_flag_offset[
offsetof(AyaControlModeView, policy_active_868) == 0x868 ? 1 : -1];

void AyaControlModeView::update_control_mode()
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
    if (sequence_state_5e6 < 1) return;
    switch (sequence_controller_5e8.entry_at_checked(0)->record_id_00) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (policy_counter_81e == 0 && (action_13c == 700 || action_13c == 0)) {
            set_action(770);
            policy_counter_81e = 1;
            return;
        }
        if (policy_counter_81e == 1 && other_fighter_170->health_184 > 0 && (action_13c == 700 || action_13c == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x_85c = -static_cast<float>(static_cast<unsigned>(selector_random_roll(20)));
            policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 10.0;
            policy_scale_864 = 0.5f;
            set_action(701);
            policy_counter_81e = 2;
            return;
        }
        if (policy_counter_81e == 2) {
            if (other_fighter_170->health_184 > 0) {
                if ((action_13c == 700 || action_13c == 0)) {
                    set_action(710);
                    policy_counter_81e = 1;
                    return;
                }
            } else policy_counter_81e = 1;
        }
        return;
    case 4:
    case 5:
    case 6:
    case 7:
        if (policy_counter_81e == 0 && (action_13c == 700 || action_13c == 0)) {
            set_action(770);
            policy_counter_81e = 1;
            return;
        }
        if ((policy_counter_81e == 1 || policy_counter_81e == 3) && (action_13c == 700 || action_13c == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            if (static_cast<unsigned>(selector_random_roll(100)) <= 50 && policy_counter_81e == 1) {
                set_action(721);
                policy_counter_81e = 3;
                return;
            } else {
                policy_x_85c = ((other_fighter_170->x_ec-x_ec)/80.0)*static_cast<float>(facing_104);
                policy_y_860 = 16.0f;
                policy_scale_864 = 0.4f;
                set_action(701);
                policy_counter_81e = 2;
                return;
            }
        } else if (policy_counter_81e == 2 && (action_13c == 700 || action_13c == 0)) {
            set_action(720);
            policy_counter_81e = 1;
            return;
        }
        return;
    case 8:
    case 9:
    case 10:
    case 11:
        if (policy_counter_81e == 0 && (action_13c == 700 || action_13c == 0)) {
            set_action(770);
            policy_counter_81e = 1;
            return;
        }
        if (policy_counter_81e == 1 && (action_13c == 700 || action_13c == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            policy_counter_81e = 2;
            set_action(730);
            return;
        }
        if (policy_counter_81e == 2 && (action_13c == 700 || action_13c == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            policy_counter_820 = static_cast<short>(selector_random_roll(3));
            if (policy_counter_820 == 0) {
                if ((x_ec >= 640.0f && facing_104 == 1) || (x_ec <= 640.0f && facing_104 == -1)) {
                    policy_x_85c = -static_cast<float>(static_cast<unsigned>(selector_random_roll(8))) - 10.0;
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                    policy_scale_864 = 0.5f;
                    set_action(703);
                    policy_counter_81e = 1;
                    return;
                }
                policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                policy_scale_864 = 0.5f;
                policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(8))) + 10.0;
                set_action(702);
                policy_counter_81e = 1;
                return;
            }
            if (policy_counter_820 == 1) {
                policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                policy_scale_864 = 0.5f;
                policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(8))) + 10.0;
                set_action(702);
                policy_counter_81e = 1;
                return;
            }
            if (policy_counter_820 == 2) {
                if (x_ec <= 640.0f) {
                    facing_104 = 1;
                    policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(12))) + 8.0;
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                    policy_scale_864 = 0.5f;
                    set_action(702);
                } else {
                    facing_104 = -1;
                    policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(12))) + 8.0;
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                    policy_scale_864 = 0.5f;
                    set_action(702);
                }
                policy_counter_81e = 1;
                return;
            }
        }
        return;
    case 12:
    case 13:
    case 14:
    case 15:
        if (policy_counter_81e == 0 && (action_13c == 700 || action_13c == 0)) {
            set_action(770);
            policy_counter_81e = 1;
            return;
        }
        if (policy_counter_81e == 1 && (action_13c == 700 || action_13c == 0)) {
            policy_counter_81e = 2;
            set_action(740);
            return;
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
        if (action_13c == 700) set_action(0);
        update_cpu_action_policy();
        return;
    case 16:
    case 17:
    case 18:
    case 19:
        if (action_13c != 750) command_flags_7c8 = 750;
        return;
    }
}

} // namespace th123
