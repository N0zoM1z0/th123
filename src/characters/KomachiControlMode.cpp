#include <stddef.h>
#include "characters/FighterInputPolicy.hpp"
#include "characters/CpuActionPolicies.hpp"

namespace th123 {

struct KomachiControlPeerView {
    unsigned char unknown_000[0x184];
    short health_184;
};

// Pointer-only view of Komachi's primary fighter object and vtable.
class KomachiControlModeView : public FighterInputPolicyView {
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
    KomachiControlPeerView *other_fighter_170;
    unsigned char unknown_174[0x472];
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
};

typedef char KomachiControl_action_offset[
    offsetof(KomachiControlModeView, action_13c) == 0x13c ? 1 : -1];
typedef char KomachiControl_sequence_offset[
    offsetof(KomachiControlModeView, sequence_controller_5e8) == 0x5e8 ? 1 : -1];
typedef char KomachiControl_counter_offset[
    offsetof(KomachiControlModeView, policy_counter_818) == 0x818 ? 1 : -1];
typedef char KomachiControl_policy_offset[
    offsetof(KomachiControlModeView, policy_x_85c) == 0x85c ? 1 : -1];

void KomachiControlModeView::update_control_mode()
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
        const short record_id = sequence_controller_5e8.entry_at_checked(0)->record_id_00;
        switch (record_id) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (policy_counter_81e == 0) {
                if (action_13c == 700 || action_13c == 0) {
                    set_action(770);
                    policy_counter_81e = 1;
                    return;
                }
            }
            if (policy_counter_81e == 1 && other_fighter_170->health_184 > 0) {
                if (action_13c == 700 || action_13c == 0) {
                    set_action(710);
                    policy_counter_81e = 2;
                    return;
                }
            }
            if (policy_counter_81e == 2 && other_fighter_170->health_184 > 0) {
                if (action_13c == 700 || action_13c == 0) {
                    set_action(711);
                    policy_counter_81e = 3;
                    return;
                }
            }
            if (policy_counter_81e == 3) {
                if (other_fighter_170->health_184 > 0 &&
                    (action_13c == 700 || action_13c == 0)) {
                    face_opponent_and_flip_horizontal_velocity();
                if (facing_104 == 1) {
                    if (x_ec < 180.0f) {
                        set_action(705);
                        motion_x_854 = 5.0f;
                        policy_counter_81c = static_cast<short>(selector_random_roll(30) + 60);
                        return;
                    }
                    if (static_cast<unsigned int>(selector_random_roll(100)) > 50) {
                        set_action(705);
                        motion_x_854 = 4.0f;
                        policy_counter_81c = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    } else {
                        set_action(706);
                        motion_y_858 = -4.0f;
                        policy_counter_81c = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    }
                } else {
                    if (x_ec > 1100.0f) {
                        set_action(705);
                        motion_x_854 = 5.0f;
                        policy_counter_81c = static_cast<short>(selector_random_roll(30) + 60);
                        return;
                    }
                    if (static_cast<unsigned int>(selector_random_roll(100)) > 50) {
                        set_action(705);
                        motion_x_854 = 4.0f;
                        policy_counter_81c = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    } else {
                        set_action(706);
                        motion_y_858 = -4.0f;
                        policy_counter_81c = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    }
                }
                }
                if ((action_13c == 705 || action_13c == 706) && policy_counter_81c <= 0) {
                    policy_counter_81e = 1;
                    set_action(700);
                }
            }
            return;

        case 4:
        case 5:
        case 6:
        case 7:
            if (policy_counter_81e == 0) {
                if (action_13c == 700 || action_13c == 0) {
                    set_action(770);
                    policy_counter_81e = 1;
                    return;
                }
            }
            if (policy_counter_81e == 1 && other_fighter_170->health_184 > 0) {
                if (action_13c == 700 || action_13c == 0) {
                    face_opponent_and_flip_horizontal_velocity();
                    policy_x_85c = static_cast<float>(
                        10.0 - static_cast<float>(
                            static_cast<unsigned int>(selector_random_roll(20))));
                    policy_y_860 = static_cast<float>(
                        static_cast<unsigned int>(selector_random_roll(4))) + 10.0f;
                    policy_scale_864 = 0.5f;
                    set_action(701);
                    policy_counter_81e = 2;
                    return;
                }
            }
            if (policy_counter_81e == 2 && other_fighter_170->health_184 > 0) {
                if (action_13c == 700 || action_13c == 0) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(720);
                    policy_counter_81e = 1;
                }
            }
            return;

        case 8:
        case 9:
        case 10:
        case 11:
            if (policy_counter_81e == 0) {
                if (action_13c == 700 || action_13c == 0) {
                    set_action(770);
                    policy_counter_81e = 1;
                    return;
                }
            }
            if (policy_counter_81e == 1 && other_fighter_170->health_184 > 0) {
                if (action_13c == 700 || action_13c == 0) {
                    set_action(730);
                    policy_counter_81e = 2;
                    return;
                }
            }
            if (policy_counter_81e == 2) {
                if (other_fighter_170->health_184 > 0 &&
                    (action_13c == 700 || action_13c == 0)) {
                    face_opponent_and_flip_horizontal_velocity();
                if (static_cast<unsigned int>(selector_random_roll(100)) < 50) {
                    policy_counter_81e = 1;
                    set_action(732);
                } else if (facing_104 == 1) {
                    if (x_ec < 180.0f) {
                        set_action(705);
                        motion_x_854 = 5.0f;
                        policy_counter_81c = static_cast<short>(selector_random_roll(30) + 60);
                        return;
                    }
                    if (static_cast<unsigned int>(selector_random_roll(100)) > 50) {
                        set_action(705);
                        motion_x_854 = 4.0f;
                        policy_counter_81c = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    } else {
                        set_action(706);
                        motion_y_858 = -4.0f;
                        policy_counter_81c = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    }
                } else if (x_ec > 1100.0f) {
                    set_action(705);
                    motion_x_854 = 5.0f;
                    policy_counter_81c = static_cast<short>(selector_random_roll(30) + 60);
                    return;
                } else {
                    if (static_cast<unsigned int>(selector_random_roll(100)) > 50) {
                        set_action(705);
                        motion_x_854 = 4.0f;
                        policy_counter_81c = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    } else {
                        set_action(706);
                        motion_y_858 = -4.0f;
                        policy_counter_81c = static_cast<short>(selector_random_roll(60) + 30);
                        return;
                    }
                }
                }
                if ((action_13c == 705 || action_13c == 706) && policy_counter_81c <= 0) {
                    policy_counter_81e = 1;
                    set_action(700);
                }
            }
            return;

        case 12:
        case 13:
        case 14:
        case 15:
            if (policy_counter_81e == 0) {
                if (action_13c == 700 || action_13c == 0) {
                    set_action(770);
                    policy_counter_81e = 1;
                    return;
                }
            }
            if (policy_counter_81e == 1 && (action_13c == 700 || action_13c == 0)) {
                policy_counter_81e = 2;
                set_action(740);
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
            if (action_13c != 750)
                command_flags_7c8 = 750;
            return;
        }
    }
}

} // namespace th123
