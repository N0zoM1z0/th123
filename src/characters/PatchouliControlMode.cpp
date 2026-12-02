#include <stddef.h>
#include "characters/FighterInputPolicy.hpp"
#include "characters/CpuActionPolicies.hpp"

namespace th123 {

extern int g_match_identifier;

// Pointer-only view of Patchouli's primary fighter object and vtable.
class PatchouliControlModeView : public FighterInputPolicyView {
public:
    virtual void slot54();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();

    unsigned char is_in_hitstun();
    void face_opponent_and_flip_horizontal_velocity();
    int spawn_owned_object(int, float, float, unsigned char, int, const void *, int);

    unsigned char unknown_004[0xe8];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x10];
    signed char facing_104;
    unsigned char unknown_105[0x37];
    short action_13c;
    unsigned char unknown_13e[0x32];
    PatchouliControlModeView *other_fighter_170;
    unsigned char unknown_174[0x10];
    short health_184;
    short max_health_186;
    unsigned char unknown_188[0x45e];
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
    unsigned char unknown_7cc[4];
    short field_7d0;
    short field_7d2;
    unsigned char unknown_7d4[0x44];
    short policy_counter_818;
    short policy_counter_81a;
    short policy_counter_81c;
    short policy_counter_81e;
    short policy_counter_820;
    short policy_counter_822;
    unsigned char unknown_824[0x38];
    float policy_x_85c;
    float policy_y_860;
    float policy_scale_864;
    signed char policy_active_868;
};

typedef char PatchouliControl_action_offset[
offsetof(PatchouliControlModeView, action_13c) == 0x13c ? 1 : -1];
typedef char PatchouliControl_health_offset[
offsetof(PatchouliControlModeView, health_184) == 0x184 ? 1 : -1];
typedef char PatchouliControl_sequence_offset[
offsetof(PatchouliControlModeView, sequence_controller_5e8) == 0x5e8 ? 1 : -1];
typedef char PatchouliControl_counter_offset[
offsetof(PatchouliControlModeView, policy_counter_818) == 0x818 ? 1 : -1];
typedef char PatchouliControl_policy_offset[
offsetof(PatchouliControlModeView, policy_x_85c) == 0x85c ? 1 : -1];
typedef char PatchouliControl_flag_offset[
offsetof(PatchouliControlModeView, policy_active_868) == 0x868 ? 1 : -1];

void PatchouliControlModeView::update_control_mode()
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
            policy_counter_81e = static_cast<short>(
            static_cast<unsigned>(selector_random_roll(100)) > 50) + 1;
            policy_counter_81c = 300;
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
            policy_counter_81e = 2;
            set_action(710);
            return;
        }
        if (policy_counter_81e == 2 && (action_13c == 0 || action_13c == 700) &&
        other_fighter_170->health_184 > 0) {
            face_opponent_and_flip_horizontal_velocity();
            if (x_ec < 640.0f) {
                if (facing_104 == 1) {
                    policy_x_85c = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(6))) + 6.0);
                    policy_y_860 = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(50))) *
                    static_cast<double>(0.1f) + 7.0);
                } else {
                    policy_x_85c = static_cast<float>(
                    -6.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(6))));
                    policy_y_860 = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(50))) *
                    static_cast<double>(0.1f) + 7.0);
                }
            } else {
                if (facing_104 == -1) {
                    policy_x_85c = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(6))) + 6.0);
                    policy_y_860 = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(50))) *
                    static_cast<double>(0.1f) + 7.0);
                } else {
                    policy_x_85c = static_cast<float>(
                    -6.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(6))));
                    policy_y_860 = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(50))) *
                    static_cast<double>(0.1f) + 7.0);
                }
            }
            policy_scale_864 = 0.3f;
            policy_counter_81e = 1;
            set_action(701);
        }
        return;

    case 4:
    case 5:
    case 6:
    case 7:
        if (policy_active_868 && is_in_hitstun()) {
            policy_counter_81e = 1;
            policy_counter_81c = 300;
        }
        if (policy_counter_81e == 0 && !policy_active_868 &&
        (action_13c == 700 || action_13c == 0)) {
            policy_counter_81c = 600;
            set_action(770);
            policy_counter_81e = 1;
            return;
        }
        if (policy_counter_81e == 1 && (action_13c == 0 || action_13c == 700) &&
        other_fighter_170->health_184 > 0) {
            policy_counter_81e = 1;
            set_action(720);
        }
        return;

    case 8:
    case 9:
    case 10:
    case 11:
        if (policy_active_868 && is_in_hitstun()) {
            policy_counter_81e = 1;
            policy_counter_81c = 180;
        }
        if (policy_counter_81e == 0 && !policy_active_868 &&
        (action_13c == 700 || action_13c == 0)) {
            policy_counter_81c = 0;
            set_action(770);
            policy_counter_81e = 1;
            return;
        }
        if (policy_counter_81e == 1 && other_fighter_170->health_184 > 0 &&
        (action_13c == 700 || action_13c == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(730);
            policy_counter_81e = 1;
            policy_counter_81c = 60;
        }
        return;

    case 12:
    case 13:
    case 14:
    case 15:
        if (policy_active_868 && is_in_hitstun()) {
            policy_counter_81e = 1;
            policy_counter_81c = 60;
        }
        if (policy_counter_81e == 0 && !policy_active_868 &&
        (action_13c == 700 || action_13c == 0)) {
            policy_counter_81c = 600;
            set_action(770);
            field_7d0 = 0;
            field_7d2 = 0;
            policy_counter_81e = static_cast<short>(
            static_cast<unsigned>(selector_random_roll(100)) > 50) + 1;
            return;
        }
        if (policy_counter_81e == 1 && (action_13c == 0 || action_13c == 700)) {
            policy_counter_81e = 2;
            set_action(740);
            return;
        }
        --policy_counter_822;
        --policy_counter_820;
        if (policy_counter_822 <= 0) {
            if (field_7d2 == 0) {
                field_7d0 = 1;
                field_7d2 = 1;
            } else if (field_7d2 == 1) {
                field_7d0 = 2;
                field_7d2 = 2;
            } else if (field_7d2 == 2) {
                field_7d0 = 1;
                field_7d2 = 1;
            }
            policy_counter_820 = 60;
            switch (g_match_identifier) {
            case 3:
                policy_counter_822 = 300;
                break;
            case 2:
                policy_counter_822 = 340;
                break;
            case 1:
                policy_counter_822 = 380;
                break;
            case 0:
                policy_counter_822 = 420;
                break;
            }
        }
        if (policy_counter_820 <= 0)
        field_7d0 = 0;
        if (policy_counter_81e == 2 && (action_13c == 0 || action_13c == 700) &&
        other_fighter_170->health_184 > 0 && policy_counter_81c <= 0) {
            face_opponent_and_flip_horizontal_velocity();
            policy_counter_81c = static_cast<short>(selector_random_roll(120)) + 60;
            if (x_ec < 640.0f) {
                if (facing_104 == 1) {
                    policy_x_85c = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(3))) + 6.0);
                    policy_y_860 = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(50))) *
                    static_cast<double>(0.1f) + 10.0);
                } else {
                    policy_x_85c = static_cast<float>(
                    -6.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(3))));
                    policy_y_860 = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(50))) *
                    static_cast<double>(0.1f) + 10.0);
                }
            } else {
                if (facing_104 == -1) {
                    policy_x_85c = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(3))) + 6.0);
                    policy_y_860 = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(50))) *
                    static_cast<double>(0.1f) + 10.0);
                } else {
                    policy_x_85c = static_cast<float>(
                    -6.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(3))));
                    policy_y_860 = static_cast<float>(
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(50))) *
                    static_cast<double>(0.1f) + 10.0);
                }
            }
            policy_scale_864 = 0.3f;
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

    case 16:
    case 17:
    case 18:
    case 19:
        if (policy_active_868 && is_in_hitstun()) {
            policy_counter_81e = static_cast<short>(selector_random_roll(2)) + 1;
            policy_counter_81c = 180;
        }
        if (policy_counter_81e == 0 && !policy_active_868 &&
        (action_13c == 700 || action_13c == 0)) {
            set_action(773);
            policy_counter_81e = 1;
            return;
        }
        if ((action_13c == 751 || action_13c == 759) &&
        other_fighter_170->health_184 > 0 &&
        static_cast<double>(health_184) / static_cast<double>(max_health_186) <= 0.75 &&
        policy_counter_81c <= 0) {
            float params[3];
            params[0] = 0.0f;
            params[1] = 0.0f;
            params[2] = 3.0f;
            spawn_owned_object(941, other_fighter_170->x_ec, -200.0f,
            static_cast<unsigned char>(facing_104), 1, params, 3);
            switch (g_match_identifier) {
            case 3:
                policy_counter_81c = 180;
                break;
            case 2:
                policy_counter_81c = 270;
                break;
            case 1:
                policy_counter_81c = 360;
                break;
            case 0:
                policy_counter_81c = 600;
                break;
            }
            const double ratio = static_cast<double>(health_184) / static_cast<double>(max_health_186);
            if (ratio <= 0.25)
            policy_counter_81c = static_cast<short>(policy_counter_81c * static_cast<double>(0.33f));
            else if (ratio <= 0.5)
            policy_counter_81c = static_cast<short>(policy_counter_81c * static_cast<double>(0.66f));
        }
        if (policy_counter_81e == 1 && (action_13c == 700 || action_13c == 0))
        set_action(759);
        return;
    }
}

} // namespace th123
