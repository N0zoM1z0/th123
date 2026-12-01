#pragma once

#include <stddef.h>

namespace th123 {

unsigned int __cdecl mt19937_next_u32();
int __cdecl selector_random_roll(int limit);
float __cdecl atan2_degrees(float y, float x);

struct FighterSequenceSlot {
    short record_id_00;
    unsigned short field_02;
    unsigned char sprite_04[0x94];
};

typedef char FighterSequenceSlot_size_must_be_0x98[
    sizeof(FighterSequenceSlot) == 0x98 ? 1 : -1];

struct FighterSequenceController {
    unsigned unknown_00;
    FighterSequenceSlot **slots_04;
    unsigned slot_capacity_08;
    unsigned head_0c;
    unsigned live_count_10;

    FighterSequenceSlot *entry_at_checked(int index);
};

// Source-facing TH123 layout for fighter vtable slot +0x58 (CPU action policy).
struct CpuActionPolicyView {
    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x10];
    signed char facing_104;
    unsigned char unknown_105[0x37];
    short action_13c;
    unsigned char unknown_13e[0x32];
    CpuActionPolicyView *other_fighter_170;
    unsigned char unknown_174[0x1c];
    unsigned policy_state_190;
    unsigned char unknown_194[0x452];
    signed char sequence_state_5e6;
    signed char sequence_state_5e7;
    unsigned char sequence_controller_5e8[0x16c];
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
    signed char control_mode_7cc;
    unsigned char unknown_7cd[0x4b];
    short policy_counter_818;
    short policy_counter_81a;
    short policy_counter_81c;
    short policy_counter_81e;
    short policy_counter_820;
    short policy_random_822;

    void update_default_cpu_action_policy();
};

struct ReimuCpuActionPolicyView : CpuActionPolicyView {
    void update_cpu_action_policy();
};

struct MarisaCpuActionPolicyView : CpuActionPolicyView {
    void update_cpu_action_policy();
};

struct AliceCpuActionPolicyView : CpuActionPolicyView {
    void update_cpu_action_policy();
};

struct AyaCpuActionPolicyView : CpuActionPolicyView {
    void update_cpu_action_policy();
};

typedef char CpuActionPolicyView_size_must_be_0x824[
    sizeof(CpuActionPolicyView) == 0x824 ? 1 : -1];
typedef char CpuActionPolicyView_control_offset_must_be_0x754[
    offsetof(CpuActionPolicyView, control_754) == 0x754 ? 1 : -1];
typedef char CpuActionPolicyView_counter_offset_must_be_0x818[
    offsetof(CpuActionPolicyView, policy_counter_818) == 0x818 ? 1 : -1];

} // namespace th123
