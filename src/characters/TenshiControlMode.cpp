#include <stddef.h>
#include "characters/FighterInputPolicy.hpp"
#include "characters/CpuActionPolicies.hpp"

namespace th123 {

extern int g_match_identifier;

// Pointer-only view of Tenshi's primary fighter object and vtable.
class TenshiControlModeView : public FighterInputPolicyView {
public:
    virtual void slot54();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();

    void face_opponent_and_flip_horizontal_velocity();
    int spawn_owned_object(int, float, float, unsigned char, int, const void *, int);

    unsigned char unknown_004[0xe8];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x10];
    signed char facing_104;
    unsigned char unknown_105[0x37];
    short action_13c;
    short sequence_13e;
    unsigned char unknown_140[0x30];
    TenshiControlModeView *other_fighter_170;
    unsigned char unknown_174[0x10];
    short health_184;
    unsigned char unknown_186[0x396];
    short field_51c;
    unsigned char unknown_51e[2];
    short field_520;
    unsigned char unknown_522[0xc4];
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
    unsigned char unknown_7cc[6];
    short field_7d2;
    unsigned char unknown_7d4[2];
    short field_7d6;
    short field_7d8;
    unsigned char unknown_7da[0x12];
    float field_7ec;
    unsigned char unknown_7f0[0x28];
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
    unsigned char unknown_868[0xc0];
    int field_928;
};

typedef char TenshiControl_action_offset[
offsetof(TenshiControlModeView, action_13c) == 0x13c ? 1 : -1];
typedef char TenshiControl_health_offset[
offsetof(TenshiControlModeView, health_184) == 0x184 ? 1 : -1];
typedef char TenshiControl_sequence_offset[
offsetof(TenshiControlModeView, sequence_controller_5e8) == 0x5e8 ? 1 : -1];
typedef char TenshiControl_counter_offset[
offsetof(TenshiControlModeView, policy_counter_818) == 0x818 ? 1 : -1];
typedef char TenshiControl_policy_offset[
offsetof(TenshiControlModeView, policy_x_85c) == 0x85c ? 1 : -1];

typedef char TenshiControl_field_51c_offset[offsetof(TenshiControlModeView, field_51c) == 0x51c ? 1 : -1];
typedef char TenshiControl_field_520_offset[offsetof(TenshiControlModeView, field_520) == 0x520 ? 1 : -1];
typedef char TenshiControl_field_7d2_offset[offsetof(TenshiControlModeView, field_7d2) == 0x7d2 ? 1 : -1];
typedef char TenshiControl_field_7d6_offset[offsetof(TenshiControlModeView, field_7d6) == 0x7d6 ? 1 : -1];
typedef char TenshiControl_field_7d8_offset[offsetof(TenshiControlModeView, field_7d8) == 0x7d8 ? 1 : -1];
typedef char TenshiControl_field_7ec_offset[offsetof(TenshiControlModeView, field_7ec) == 0x7ec ? 1 : -1];
typedef char TenshiControl_field_928_offset[offsetof(TenshiControlModeView, field_928) == 0x928 ? 1 : -1];
void TenshiControlModeView::update_control_mode()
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
    if (other_fighter_170->health_184 <= 0) return;
    if (action_13c >= 50 && action_13c <= 199) {
        policy_counter_81e = 0;
        policy_counter_820 = 0;
    }
    if (sequence_state_5e6 < 1) return;
    switch (sequence_controller_5e8.entry_at_checked(0)->record_id_00) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (policy_counter_81e == 0 && action_13c == 700) {
            set_action(770);
            policy_counter_81e = 1;
            return;
        }
        if (other_fighter_170->health_184 <= 0) return;
        if (policy_counter_81e == 1 && (action_13c == 700 || action_13c == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            policy_counter_81e = 2;
            set_action(710);
            return;
        }
        if (policy_counter_81e == 2 && (action_13c == 700 || action_13c == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            if (x_ec <= 640.0f) {
                policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(12)))*static_cast<float>(facing_104);
                policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 12.0;
            } else {
                policy_x_85c = -static_cast<float>(static_cast<unsigned>(selector_random_roll(12)))*static_cast<float>(facing_104);
                policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 12.0;
            }
            policy_scale_864 = 0.35f;
            set_action(701);
            policy_counter_81e = 1;
            return;
        }
        return;
    case 4:
    case 5:
    case 6:
    case 7:
        if (policy_counter_81e == 0 && action_13c == 700) {
            set_action(770);
            policy_counter_81e = 1;
            return;
        }
        if (other_fighter_170->health_184 <= 0) return;
        if (policy_counter_81e == 1 && (action_13c == 0 || action_13c == 700)) set_action(720);
        return;
    case 8:
    case 9:
    case 10:
    case 11:
        {
            if (policy_counter_81e == 0 && action_13c == 700) {
                set_action(770);
                policy_counter_81e = 1;
                return;
            }
            if (other_fighter_170->health_184 <= 0) return;
            if (policy_counter_81e != 1) return;
            // The native switch leaves the period uninitialized outside 0..3.
            int period;
            switch (g_match_identifier) {
            case 3:
                period = 50;
                break;
            case 2:
                period = 60;
                break;
            case 1:
                period = 80;
                break;
            case 0:
                period = 120;
                break;
            }
            float params[3];
            if (field_928%period == 0) {
                params[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(40))) + 70.0;
                params[1] = 6.0f;
                params[2] = 9.0f;
                spawn_owned_object(920,
                static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(1000))) + 120.0),900.0f,
                static_cast<unsigned char>(facing_104),1,params,3);
            }
            if (action_13c == 0 || action_13c == 700) {
                set_action(731);
                return;
            }
            ++field_928;
            return;
        }
    case 12:
    case 13:
    case 14:
    case 15:
        if (policy_counter_81e == 0 && action_13c == 700) {
            set_action(770);
            policy_counter_81e = 1;
            return;
        }
        if (other_fighter_170->health_184 <= 0) return;
        if (policy_counter_81e == 1 && (action_13c == 700 || action_13c == 0)) {
            policy_counter_81e = 2;
            set_action(740);
            return;
        }
        if (policy_counter_81e == 2 && (action_13c == 700 || action_13c == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(8))) + 5.0;
            policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 12.0;
            policy_scale_864 = 0.5f;
            set_action(701);
            policy_counter_81e = 1;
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
        {
            if ((action_13c == 700 || action_13c == 0)) {
                set_action(771);
                return;
            }
            float params[3];
            if (action_13c == 750 && sequence_13e == 1) {
                if (field_7d6 == 1 && health_184 <= 7500) {
                    field_7ec = 2.0f;
                    params[0] = 0.0f;
                    params[1] = 0.0f;
                    params[2] = 18.0f;
                    policy_counter_81e = 1;
                    field_7d6 = 2;
                    field_51c = 180;
                    field_520 = 180;
                    policy_counter_81c = 180;
                    spawn_owned_object(940,
                    x_ec+static_cast<float>(facing_104*30),
                    static_cast<float>(y_f0+120.0),static_cast<unsigned char>(facing_104),1,params,3);
                }
                if (field_7d6 == 2 && health_184 <= 5000) {
                    field_7ec = 2.0f;
                    params[0] = 0.0f;
                    params[1] = 0.0f;
                    params[2] = 18.0f;
                    policy_counter_81e = 1;
                    field_7d6 = 3;
                    field_51c = 180;
                    field_520 = 180;
                    policy_counter_81c = 180;
                    spawn_owned_object(940,
                    x_ec+static_cast<float>(facing_104*30),
                    static_cast<float>(y_f0+120.0),static_cast<unsigned char>(facing_104),1,params,3);
                }
                if (field_7d6 == 3 && health_184 <= 2500) {
                    field_7ec = 2.0f;
                    params[0] = 0.0f;
                    params[1] = 0.0f;
                    params[2] = 18.0f;
                    policy_counter_81e = 1;
                    field_7d6 = 4;
                    field_51c = 180;
                    field_520 = 180;
                    policy_counter_81c = 180;
                    spawn_owned_object(940,
                    x_ec+static_cast<float>(facing_104*30),
                    static_cast<float>(y_f0+120.0),static_cast<unsigned char>(facing_104),1,params,3);
                }
            }
            if (policy_counter_81e == 0) {
                field_7d8 = 0;
                policy_counter_81c = 240;
            }
            if (policy_counter_81e == 1) {
                field_7d8 = 1;
                if (health_184 >= 7500) {
                    if (policy_counter_81c <= 0) {
                        policy_counter_81c = 120;
                        policy_counter_81e = 2;
                        field_7d2 = 0;
                        field_7d8 = 2;
                    }
                } else if (health_184 >= 5000) {
                    if (policy_counter_81c <= 0) {
                        if (policy_counter_820 == 0) {
                            policy_counter_81e = 2;
                            field_7d8 = 2;
                            policy_counter_81c = 120;
                            policy_counter_820 = 1;
                            field_7d2 = 0;
                            return;
                        }
                        if (policy_counter_820 == 1) {
                            policy_counter_81e = 3;
                            policy_counter_820 = 0;
                            field_7d8 = 3;
                            field_7d2 = 0;
                            policy_counter_81c = 60;
                            return;
                        }
                    }
                } else if (health_184 >= 2500) {
                    if (policy_counter_81c <= 0) {
                        if (policy_counter_822 == 0) {
                            policy_counter_81c = 180;
                            policy_counter_81e = 4;
                            policy_counter_822 = 1;
                            policy_counter_820 = 1;
                            field_7d2 = 0;
                            return;
                        }
                        if (policy_counter_820%3 == 0) {
                            policy_counter_81c = 180;
                            policy_counter_81e = 4;
                            ++policy_counter_820;
                            field_7d2 = 0;
                            return;
                        }
                        if (static_cast<unsigned>(selector_random_roll(100)) < 50) {
                            ++policy_counter_820;
                            policy_counter_81c = 240;
                            field_7d2 = 0;
                            policy_counter_81e = 2;
                            field_7d8 = 2;
                            return;
                        } else {
                            ++policy_counter_820;
                            policy_counter_81c = 240;
                            field_7d2 = 0;
                            policy_counter_81e = 3;
                            field_7d8 = 3;
                            return;
                        }
                    }
                } else if (policy_counter_81c <= 0) {
                    field_7d2 = 0;
                    policy_counter_81c = 60;
                    if (g_match_identifier == 0) policy_counter_81c = 120;
                    policy_counter_81e = 7;
                    field_7d8 = 4;
                    return;
                }
            }
            if (policy_counter_81e == 2) {
                field_7d8 = 2;
                if (policy_counter_81c <= 0) {
                    field_7d2 = 0;
                    field_7d8 = 0;
                    policy_counter_81e = 6;
                    policy_counter_81c = 60;
                    return;
                }
            }
            if (policy_counter_81e == 3) {
                field_7d8 = 3;
                if (policy_counter_81c <= 0) {
                    field_7d2 = 0;
                    field_7d8 = 0;
                    policy_counter_81e = 6;
                    policy_counter_81c = 60;
                    return;
                }
            }
            if (policy_counter_81e == 4) {
                field_7d8 = 4;
                if (policy_counter_81c <= 0) {
                    field_7d2 = 0;
                    field_7d8 = 5;
                    policy_counter_81e = 5;
                    policy_counter_81c = 180;
                    return;
                }
            }
            if (policy_counter_81e == 5) {
                field_7d8 = 5;
                if (policy_counter_81c <= 0) {
                    field_7d2 = 0;
                    field_7d8 = 0;
                    policy_counter_81e = 6;
                    policy_counter_81c = 60;
                    return;
                }
            }
            if (policy_counter_81e == 6) {
                field_7d8 = 0;
                if (policy_counter_81c <= 0) {
                    field_7d2 = 0;
                    field_7d8 = 1;
                    policy_counter_81e = 1;
                    policy_counter_81c = 120;
                    return;
                }
            }
            if (policy_counter_81e == 7) {
                field_7d8 = 4;
                if (policy_counter_81c <= 0) {
                    field_7d2 = 0;
                    field_7d8 = 6;
                    policy_counter_81e = 8;
                    policy_counter_81c = 60;
                    return;
                }
            }
            if (policy_counter_81e == 8) {
                field_7d8 = 5;
                if (policy_counter_81c <= 0) {
                    field_7d2 = 0;
                    field_7d8 = 0;
                    policy_counter_81e = 1;
                    policy_counter_81c = 30;
                    return;
                }
            }
            return;
        }
    }
}

} // namespace th123
