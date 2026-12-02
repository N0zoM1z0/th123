#include <stddef.h>
#include "characters/FighterInputPolicy.hpp"
#include "characters/CpuActionPolicies.hpp"

namespace th123 {

extern int g_match_identifier;

// Pointer-only view of Yukari's primary fighter object and vtable.
class YukariControlModeView : public FighterInputPolicyView {
public:
    virtual void slot54();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();

    void face_opponent_and_flip_horizontal_velocity();
    void dispatch_character_wave_handle(unsigned);
    int spawn_owned_object(int, float, float, unsigned char, int, const void *, int);

    unsigned char unknown_004[0xe8];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x10];
    signed char facing_104;
    unsigned char unknown_105[0x37];
    short action_13c;
    short sequence_13e;
    unsigned char unknown_140[0x28];
    YukariControlModeView *owner_168;
    unsigned char unknown_16c[4];
    YukariControlModeView *other_fighter_170;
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
    unsigned char unknown_7cc[0x4c];
    short policy_counter_818;
    short policy_counter_81a;
    short policy_counter_81c;
    short policy_counter_81e;
    short policy_counter_820;
    short policy_counter_822;
    unsigned char unknown_824[0x30];
    float motion_x_854;
    float motion_y_858;
    float policy_x_85c;
    float policy_y_860;
    float policy_scale_864;
    unsigned char unknown_868[0x42];
    short field_8aa;
    short field_8ac;
    short field_8ae;
    short field_8b0;
    short field_8b2;
    unsigned char unknown_8b4[0x1c];
    short field_8d0;
};

typedef char YukariControl_action_offset[
offsetof(YukariControlModeView, action_13c) == 0x13c ? 1 : -1];
typedef char YukariControl_health_offset[
offsetof(YukariControlModeView, health_184) == 0x184 ? 1 : -1];
typedef char YukariControl_sequence_offset[
offsetof(YukariControlModeView, sequence_controller_5e8) == 0x5e8 ? 1 : -1];
typedef char YukariControl_counter_offset[
offsetof(YukariControlModeView, policy_counter_818) == 0x818 ? 1 : -1];
typedef char YukariControl_policy_offset[
offsetof(YukariControlModeView, policy_x_85c) == 0x85c ? 1 : -1];

typedef char YukariControl_owner_168_offset[offsetof(YukariControlModeView, owner_168) == 0x168 ? 1 : -1];
typedef char YukariControl_max_health_186_offset[offsetof(YukariControlModeView, max_health_186) == 0x186 ? 1 : -1];
typedef char YukariControl_policy_counter_822_offset[offsetof(YukariControlModeView, policy_counter_822) == 0x822 ? 1 : -1];
typedef char YukariControl_motion_x_854_offset[offsetof(YukariControlModeView, motion_x_854) == 0x854 ? 1 : -1];
typedef char YukariControl_field_8aa_offset[offsetof(YukariControlModeView, field_8aa) == 0x8aa ? 1 : -1];
typedef char YukariControl_field_8d0_offset[offsetof(YukariControlModeView, field_8d0) == 0x8d0 ? 1 : -1];
void YukariControlModeView::update_control_mode()
{
    float params[3];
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
    if (sequence_state_5e6 < 1)
    return;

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
        if (policy_counter_81e == 1) {
            if (other_fighter_170->health_184 > 0) {
                if ((action_13c == 700 || action_13c == 0)) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(710);
                    policy_counter_81e = 1;
                    return;
                }
            } else {
                policy_counter_81e = 1;
            }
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
        if (policy_counter_81e == 1 && (action_13c == 700 || action_13c == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(720);
            policy_counter_81e = 2;
            return;
        }
        if (policy_counter_81e == 2 && (action_13c == 700 || action_13c == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(721);
            policy_counter_81e = 1;
            return;
        }
        return;

    case 8:
    case 9:
    case 10:
    case 11:
        if (policy_counter_81e >= 1) {
            --field_8ac;
            if (field_8ac <= 0 &&
            (action_13c == 700 || action_13c == 705 || action_13c == 706 ||
            (action_13c >= 701 && action_13c <= 703 && sequence_13e > 0) ||
            action_13c == 704)) {
                face_opponent_and_flip_horizontal_velocity();
                set_action(730);
                return;
            }
        }
        if (field_8aa > 0) {
            if (owner_168->health_184 <= 0)
            field_8aa = 0;
            int period;
            switch (g_match_identifier) {
            case 3:
                period = 6;
                break;
            case 2:
                period = 8;
                break;
            case 1:
                period = 9;
                break;
            case 0:
                period = 10;
                break;
            }
            if (field_8aa % period == 0) {
                params[0] = 0.0f;
                params[1] = 0.0f;
                params[2] = 0.0f;
                spawn_owned_object(
                920,
                static_cast<float>(x_ec + (100.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(300)))) * static_cast<float>(facing_104)),
                static_cast<float>((y_f0 + 300.0) - static_cast<float>(static_cast<unsigned>(selector_random_roll(400)))),
                static_cast<unsigned char>(facing_104),
                -1,
                params,
                3);
            }
            --field_8aa;
        }
        if (policy_counter_81e == 0 && (action_13c == 700 || action_13c == 0)) {
            set_action(770);
            policy_counter_81e = 1;
            return;
        }
        if (policy_counter_81e == 1) {
            if (other_fighter_170->health_184 > 0 && (action_13c == 700 || action_13c == 0)) {
                face_opponent_and_flip_horizontal_velocity();
                if (facing_104 == 1) {
                    if (x_ec < 180.0f) {
                        set_action(705);
                        motion_x_854 = 5.0f;
                        policy_counter_81c = static_cast<short>(selector_random_roll(30) + 30);
                        return;
                    } else {
                        if (static_cast<unsigned>(selector_random_roll(100)) > 50) {
                            set_action(705);
                            motion_x_854 = 4.0f;
                            policy_counter_81c = static_cast<short>(selector_random_roll(30) + 30);
                            return;
                        } else {
                            set_action(706);
                            motion_y_858 = -4.0f;
                            policy_counter_81c = static_cast<short>(selector_random_roll(30) + 30);
                            return;
                        }
                    }
                } else {
                    if (x_ec > 1100.0f) {
                        set_action(705);
                        motion_x_854 = 5.0f;
                        policy_counter_81c = static_cast<short>(selector_random_roll(30) + 30);
                        return;
                    } else {
                        if (static_cast<unsigned>(selector_random_roll(100)) > 50) {
                            set_action(705);
                            motion_x_854 = 4.0f;
                            policy_counter_81c = static_cast<short>(selector_random_roll(30) + 30);
                            return;
                        } else {
                            set_action(706);
                            motion_y_858 = -4.0f;
                            policy_counter_81c = static_cast<short>(selector_random_roll(30) + 30);
                            return;
                        }
                    }
                }
            } else {
                if ((action_13c == 705 || action_13c == 706) && policy_counter_81c <= 0) {
                    policy_counter_81e = 2;
                    set_action(700);
                    return;
                }
            }
        }
        if (policy_counter_81e == 2 && (action_13c == 700 || action_13c == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            policy_counter_820 = static_cast<short>(selector_random_roll(3));
            if (policy_counter_820 == 0) {
                if ((x_ec >= 640.0f && facing_104 == 1) || (x_ec <= 640.0f && facing_104 == -1)) {
                    policy_x_85c = -static_cast<float>(static_cast<unsigned>(selector_random_roll(3))) - 6.0;
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                    policy_scale_864 = 0.2f;
                    set_action(703);
                    policy_counter_81e = 1;
                    return;
                } else {
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                    policy_scale_864 = 0.2f;
                    policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(3))) + 6.0;
                    set_action(702);
                    policy_counter_81e = 1;
                    return;
                }
            }
            if (policy_counter_820 == 1) {
                policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                policy_scale_864 = 0.2f;
                policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(3))) + 6.0;
                set_action(702);
                policy_counter_81e = 1;
                return;
            }
            if (policy_counter_820 == 2) {
                if (x_ec <= 640.0f) {
                    facing_104 = 1;
                    policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(3))) + 6.0;
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                    policy_scale_864 = 0.2f;
                    policy_counter_81e = 1;
                    set_action(702);
                } else {
                    facing_104 = -1;
                    policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(3))) + 6.0;
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                    policy_scale_864 = 0.2f;
                    policy_counter_81e = 1;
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
        if (health_184 <= max_health_186 * static_cast<double>(0.33f)) {
            if (field_8ae <= 0) {
                switch (g_match_identifier) {
                case 3:
                    field_8ae = 60;
                    break;
                case 2:
                    field_8ae = 65;
                    break;
                case 1:
                case 0:
                    field_8ae = 70;
                    break;
                }
                params[0] = 0.0f;
                params[1] = 0.0f;
                params[2] = 0.0f;
                spawn_owned_object(
                930,
                other_fighter_170->x_ec,
                static_cast<float>(other_fighter_170->y_f0 + 100.0),
                static_cast<unsigned char>(facing_104),
                1,
                params,
                3);
            }
            --field_8ae;
        }
        if (field_8b0 > 0) {
            if (field_8b0 % 10 == 0) {
                dispatch_character_wave_handle(22);
                float burst[3];
                burst[0] = 0.0f;
                burst[1] = 40.0f;
                burst[2] = 1.0f;
                if (field_8b2 == 0) {
                    spawn_owned_object(
                    930,
                    static_cast<float>((facing_104 == -1) * 1280.0),
                    static_cast<float>(y_f0 + 100.0),
                    static_cast<unsigned char>(facing_104),
                    1,
                    burst,
                    3);
                } else {
                    double off = field_8b2 * 75.0;
                    spawn_owned_object(
                    930,
                    static_cast<float>((facing_104 == -1) * 1280.0),
                    static_cast<float>(off + (y_f0 + 100.0)),
                    static_cast<unsigned char>(facing_104),
                    1,
                    burst,
                    3);
                    spawn_owned_object(
                    930,
                    static_cast<float>((facing_104 == -1) * 1280.0),
                    static_cast<float>((y_f0 + 100.0) - field_8b2 * 75.0),
                    static_cast<unsigned char>(facing_104),
                    1,
                    burst,
                    3);
                }
                ++field_8b2;
            }
            --field_8b0;
        }
        if (policy_counter_81e == 0 && (action_13c == 700 || action_13c == 0)) {
            set_action(770);
            policy_counter_81e = 1;
            return;
        }
        if (policy_counter_81e == 1 && (action_13c == 700 || action_13c == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            if (health_184 <= max_health_186 * static_cast<double>(0.33f)) {
                ++policy_counter_822;
                policy_counter_81e = 2;
                set_action(741);
                return;
            }
            if (policy_counter_822 % 2 == 0) {
                policy_counter_81e = 2;
                ++policy_counter_822;
                set_action(740);
                return;
            }
            policy_counter_81e = 2;
            ++policy_counter_822;
            set_action(741);
            return;
        }
        if (policy_counter_81e == 2 && (action_13c == 700 || action_13c == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            policy_counter_820 = static_cast<short>(selector_random_roll(3));
            if (policy_counter_820 == 0) {
                if ((x_ec >= 640.0f && facing_104 == 1) || (x_ec <= 640.0f && facing_104 == -1)) {
                    policy_x_85c = -static_cast<float>(static_cast<unsigned>(selector_random_roll(3))) - 6.0;
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                    policy_scale_864 = 0.3f;
                    set_action(703);
                    policy_counter_81e = 1;
                    return;
                } else {
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                    policy_scale_864 = 0.3f;
                    policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(3))) + 6.0;
                    set_action(702);
                    policy_counter_81e = 1;
                    return;
                }
            }
            if (policy_counter_820 == 1) {
                policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                policy_scale_864 = 0.3f;
                policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(3))) + 6.0;
                set_action(702);
                policy_counter_81e = 1;
                return;
            }
            if (policy_counter_820 == 2) {
                if (x_ec <= 640.0f) {
                    facing_104 = 1;
                    policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(3))) + 6.0;
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                } else {
                    facing_104 = -1;
                    policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(3))) + 6.0;
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                }
                policy_counter_81e = 1;
                policy_scale_864 = 0.3f;
                set_action(702);
                policy_counter_81e = 1;
                return;
            }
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
        if (action_13c == 750 && sequence_13e == 2) {
            if (field_8d0 % 300 == 0) {
                float count;
                switch (g_match_identifier) {
                case 3:
                    count = 10.0f;
                    break;
                case 2:
                    count = 8.0f;
                    break;
                case 1:
                    count = 6.0f;
                    break;
                case 0:
                    count = 6.0f;
                    break;
                }
                float const phase = static_cast<float>(static_cast<unsigned>(selector_random_roll(360)));
                for (float n = 0.0f; n < count; n += 1.0) {
                    params[0] = static_cast<float>(n * (360.0 / count) + phase);
                    params[1] = static_cast<float>(360.0 / count);
                    params[2] = 1.0f;
                    spawn_owned_object(
                    940,
                    x_ec,
                    static_cast<float>(y_f0 + 100.0),
                    static_cast<unsigned char>(facing_104),
                    1,
                    params,
                    3);
                }
                params[2] = 5.0f;
                spawn_owned_object(
                940,
                x_ec,
                static_cast<float>(y_f0 + 100.0),
                static_cast<unsigned char>(facing_104),
                1,
                params,
                3);
                dispatch_character_wave_handle(53);
            }
            ++field_8d0;
        }
        if (policy_counter_81e == 0 && (action_13c == 700 || action_13c == 0)) {
            set_action(771);
            policy_counter_81e = 1;
            return;
        }
        return;
    }
}


} // namespace th123
