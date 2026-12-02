#include <stddef.h>
#include "characters/FighterInputPolicy.hpp"
#include "characters/CpuActionPolicies.hpp"

namespace th123 {

extern int g_match_identifier;

// Pointer-only view of Yuyuko's primary fighter object and vtable.
class YuyukoControlModeView : public FighterInputPolicyView {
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
    short sequence_13e;
    unsigned char unknown_140[0x30];
    YuyukoControlModeView *other_fighter_170;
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
    unsigned char unknown_869[0x27];
    int field_890;
    int field_894;
    int field_898;
};

typedef char YuyukoControl_action_offset[
offsetof(YuyukoControlModeView, action_13c) == 0x13c ? 1 : -1];
typedef char YuyukoControl_health_offset[
offsetof(YuyukoControlModeView, health_184) == 0x184 ? 1 : -1];
typedef char YuyukoControl_sequence_offset[
offsetof(YuyukoControlModeView, sequence_controller_5e8) == 0x5e8 ? 1 : -1];
typedef char YuyukoControl_counter_offset[
offsetof(YuyukoControlModeView, policy_counter_818) == 0x818 ? 1 : -1];
typedef char YuyukoControl_policy_offset[
offsetof(YuyukoControlModeView, policy_x_85c) == 0x85c ? 1 : -1];
typedef char YuyukoControl_flag_offset[
offsetof(YuyukoControlModeView, policy_active_868) == 0x868 ? 1 : -1];

void YuyukoControlModeView::update_control_mode()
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
            if (x_ec < 320.0f) {
                if (facing_104 == 1) {
                    policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(5))) + 5.0;
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 12.0;
                } else {
                    policy_x_85c = -5.0-static_cast<float>(static_cast<unsigned>(selector_random_roll(5)));
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 12.0;
                }
            } else if (x_ec > 960.0) {
                if (facing_104 == 1) {
                    policy_x_85c = -5.0-static_cast<float>(static_cast<unsigned>(selector_random_roll(5)));
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 12.0;
                } else {
                    policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(5))) + 5.0;
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 12.0;
                }
            } else {
                policy_x_85c = 5.0-static_cast<float>(static_cast<unsigned>(selector_random_roll(10)));
                policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 10.0;
                policy_scale_864 = 0.3f;
                set_action(701);
                policy_counter_81e = 2;
                return;
            }
            policy_scale_864 = 0.3f;
            set_action(701);
            policy_counter_81e = 2;
        }
        if (policy_counter_81e == 2) {
            if (other_fighter_170->health_184 > 0) {
                if ((action_13c == 700 || action_13c == 0)) {
                    face_opponent_and_flip_horizontal_velocity();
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
        if (policy_counter_81e == 1 && (action_13c == 700 || action_13c == 0)) {
            set_action(720);
            policy_counter_81e = 2;
            return;
        }
        if (policy_counter_81e == 2 && other_fighter_170->health_184 > 0 && (action_13c == 700 || action_13c == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            if (x_ec < 320.0f) {
                if (facing_104 == 1) {
                    set_action(725);
                    policy_counter_81e = 1;
                    return;
                }
                else {
                    set_action(726);
                    policy_counter_81e = 1;
                    return;
                }
            } else if (x_ec > 960.0) {
                if (facing_104 == 1) {
                    set_action(726);
                    policy_counter_81e = 1;
                    return;
                }
                else {
                    set_action(725);
                    policy_counter_81e = 1;
                    return;
                }
            } else {
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50) {
                    set_action(725);
                    policy_counter_81e = 1;
                    return;
                }
                else {
                    set_action(726);
                    policy_counter_81e = 1;
                    return;
                }
            }
        }
        return;
    case 8:
    case 9:
    case 10:
    case 11:
        if (policy_counter_81e == 0 && (action_13c == 700 || action_13c == 0)) {
            set_action(730);
            policy_counter_81e = 1;
            return;
        }
        if (action_13c == 731 && sequence_13e == 2) {
            --field_890;
            --field_894;
            if (field_890 <= 0) {
                float count;
                switch (g_match_identifier) {
                case 3:
                    count = 6.0f;
                    break;
                case 2:
                    count = 4.0f;
                    break;
                case 1:
                    count = 3.0f;
                    break;
                case 0:
                    count = 1.0f;
                    break;
                }
                if (field_890%30 == 0) {
                    if (count>static_cast<float>(field_898)) {
                        float const x = static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(800))) + 240.0);
                        float const y = static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(400))) + 100.0);
                        float params[3];
                        params[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(100))) + 650.0;
                        for (float index = 0.0f; index < 12.0f; index+=1.0) {
                            params[0] = index*30.0;
                            params[2] = 0.0f;
                            spawn_owned_object(920,x,y,static_cast<unsigned char>(facing_104),1,params,3);
                        }
                        ++field_898;
                        dispatch_character_wave_handle(13);
                        return;
                    } else {
                        field_898 = 0;
                        field_890 = 180;
                        return;
                    }
                }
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
        if (action_13c == 700) set_action(0);
        update_cpu_action_policy();
        return;
    }
}

} // namespace th123
