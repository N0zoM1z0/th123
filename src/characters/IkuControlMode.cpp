#include <stddef.h>
#include <math.h>
#include "characters/FighterInputPolicy.hpp"
#include "characters/CpuActionPolicies.hpp"

namespace th123 {

float __cdecl lookup_orientation_cosine_quantized_abs(float);

extern int g_match_identifier;

// Pointer-only view of Iku's primary fighter object and vtable.
class IkuControlModeView : public FighterInputPolicyView {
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
    IkuControlModeView *other_fighter_170;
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

typedef char IkuControl_action_offset[
offsetof(IkuControlModeView, action_13c) == 0x13c ? 1 : -1];
typedef char IkuControl_health_offset[
offsetof(IkuControlModeView, health_184) == 0x184 ? 1 : -1];
typedef char IkuControl_sequence_offset[
offsetof(IkuControlModeView, sequence_controller_5e8) == 0x5e8 ? 1 : -1];
typedef char IkuControl_counter_offset[
offsetof(IkuControlModeView, policy_counter_818) == 0x818 ? 1 : -1];
typedef char IkuControl_policy_offset[
offsetof(IkuControlModeView, policy_x_85c) == 0x85c ? 1 : -1];
typedef char IkuControl_flag_offset[
offsetof(IkuControlModeView, policy_active_868) == 0x868 ? 1 : -1];

void IkuControlModeView::update_control_mode()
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
        if (policy_counter_81e == 1 && (action_13c == 700 || action_13c == 0)) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(710);
            policy_counter_81e = 2;
            return;
        }
        if (policy_counter_81e == 2 && (action_13c == 700 || action_13c == 0)) {
            if (x_ec <= 640.0f) {
                policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(8)))*static_cast<float>(facing_104);
                policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
            } else {
                policy_x_85c = -static_cast<float>(static_cast<unsigned>(selector_random_roll(8)))*static_cast<float>(facing_104);
                policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
            }
            policy_scale_864 = 0.25f;
            set_action(701);
            policy_counter_81e = 1;
            return;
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
            policy_counter_820 = static_cast<short>(selector_random_roll(3));
            if (g_match_identifier == 0 || g_match_identifier == 1) policy_counter_820 = 0;
            if (policy_counter_820 == 0) {
                policy_x_85c = 2.0-static_cast<float>(static_cast<unsigned>(selector_random_roll(8)));
                policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                policy_scale_864 = 0.25f;
                set_action(701);
                policy_counter_81e = 2;
                return;
            }
            if (policy_counter_820 == 1) {
                float const vy = static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0);
                policy_y_860 = vy;
                policy_scale_864 = 0.25f;
                float const delta = other_fighter_170->x_ec-x_ec;
                float const distance = static_cast<float>(fabs(static_cast<double>(delta)));
                policy_x_85c = distance/((vy*2)*4.0);
                policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(6) - 3))+policy_x_85c;
                if (policy_x_85c >= 10.0f) policy_x_85c = 10.0f;
                if (policy_x_85c <= -10.0f) policy_x_85c = -10.0f;
                set_action(701);
                policy_counter_81e = 2;
                return;
            }
            if (policy_counter_820 == 2) {
                if (x_ec <= 640.0f) {
                    policy_x_85c = static_cast<float>(static_cast<unsigned>(selector_random_roll(8)))*static_cast<float>(facing_104);
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                } else {
                    policy_x_85c = -static_cast<float>(static_cast<unsigned>(selector_random_roll(8)))*static_cast<float>(facing_104);
                    policy_y_860 = static_cast<float>(static_cast<unsigned>(selector_random_roll(4))) + 8.0;
                }
                policy_scale_864 = 0.25f;
                set_action(701);
                policy_counter_81e = 2;
                return;
            }
        }
        if (policy_counter_81e == 2 && (action_13c == 700 || action_13c == 0)) {
            set_action(720);
            policy_counter_81e = 1;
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
        if (policy_counter_81e == 1 && (action_13c == 700 || action_13c == 0)) set_action(730);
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
    case 12:
    case 13:
    case 14:
    case 15:
        {
            if (policy_counter_81e == 0) {
                if ((action_13c == 700 || action_13c == 0)) {
                    policy_counter_81e = 1;
                    set_action(740);
                    return;
                }
                field_51c = 2;
                field_520 = 2;
            }
            if (policy_counter_81e != 1) return;
            // The native switch supplies these only for identifiers 0..3.
            int period, burst_period;
            float count;
            switch (g_match_identifier) {
            case 3:
                count = 12.0f;
                burst_period = 120;
                period = 240;
                break;
            case 2:
                count = 12.0f;
                burst_period = 130;
                period = 300;
                break;
            case 1:
                count = 10.0f;
                burst_period = 140;
                period = 300;
                break;
            case 0:
                count = 10.0f;
                burst_period = 150;
                period = 300;
                break;
            }
            ++field_890;
            float params[3];
            if (field_890%period == 0 && g_match_identifier != 0) {
                dispatch_character_wave_handle(0);
                float const phase = static_cast<float>(static_cast<unsigned>(selector_random_roll(30)));
                for (float n = 0.0f;n<count;n+=1.0) {
                    params[0] = static_cast<float>(n*(360.0/count)+phase);
                    params[1] = 4.0f;
                    params[2] = 0.0f;
                    spawn_owned_object(930,x_ec,
                    static_cast<float>(y_f0+100.0),static_cast<unsigned char>(facing_104),1,params,3);
                }
                if (g_match_identifier == 3) {
                    for (float n = 0.0f;n<count;n+=1.0) {
                        params[0] = static_cast<float>(n*(360.0/count)+phase+180.0/count);
                        params[1] = 6.0f;
                        params[2] = 0.0f;
                        spawn_owned_object(930,x_ec,
                        static_cast<float>(y_f0+100.0),static_cast<unsigned char>(facing_104),1,params,3);
                    }
                }
            }
            if (field_890%burst_period == 60) {
                params[0] = 0.0f;
                params[1] = 0.0f;
                params[2] = 4.0f;
                field_894 = 1;
                field_898 = 0;
                spawn_owned_object(930,x_ec,
                static_cast<float>(y_f0+100.0),static_cast<unsigned char>(facing_104),1,params,3);
            }
            if (field_894 > 0) {
                float limit;
                switch (g_match_identifier) {
                case 3:
                    limit = 8.0f;
                    break;
                case 2:
                    limit = 7.0f;
                    break;
                case 1:
                    limit = 6.0f;
                    break;
                case 0:
                    limit = 4.0f;
                    break;
                }
                if (field_898%4 == 0) {
                    params[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(360)));
                    params[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(480))) + 20.0;
                    params[2] = 2.0f;
                    spawn_owned_object(930,
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-params[0])*params[1]*static_cast<float>(facing_104)+x_ec),
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-params[0])*params[1]+y_f0+100.0),
                    static_cast<unsigned char>(facing_104),1,params,3);
                    ++field_894;
                }
                if (static_cast<float>(field_894-1)>limit) field_894 = 0;
                ++field_898;
            }
            return;
        }
    }
}

} // namespace th123
