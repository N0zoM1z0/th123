#ifndef TH123_CHARACTER_OBJECT_ADJACENT_LEAVES_HPP
#define TH123_CHARACTER_OBJECT_ADJACENT_LEAVES_HPP

#include <stddef.h>

namespace th123 {

// Pointer-only receiver prefix, independently read from the TH123 PE.
struct CharacterObjectLeafOwnerView {
    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x10];
    signed char facing_104;
    unsigned char unknown_105[0x37];
    short action_id_13c;
};

// These helpers use the common fighter link at+364. The roster-specific
// CharacterObjectEx owner link at+398 is a separate field and is not used here.
// Do not construct or embed this observed view as a complete object allocation.
class CharacterObjectAdjacentView {
public:
    unsigned char advance_state_six_counter_conditional(int limit);
    unsigned char advance_phase_counter_conditional(int limit);
    unsigned char emit_repeated_effects_for_owner_state(
        int mode, int effect_200_count, int effect_201_count);
    CharacterObjectLeafOwnerView *position_relative_to_owner_offsets(
        int x_offset, int y_offset);

    // Real existing thiscall service at438CE0, declared without a body here.
    void emit_effect(int action, float x, float y, int facing, int layer);

    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char unknown_0fc[8];
    signed char facing_104;
    unsigned char unknown_105[0x8b];
    int phase_state_190;
    unsigned char phase_index_194;
    unsigned char unknown_195[0x1cf];
    CharacterObjectLeafOwnerView *owner_364;
    unsigned char unknown_368[0x2c];
    short state_six_counter_394;
    short phase_counter_396;
};

#define ADJACENT_OFFSET(T,M,O) typedef char Check_##T##_##M[offsetof(T,M)==O ? 1 : -1]
ADJACENT_OFFSET(CharacterObjectLeafOwnerView,x_ec,0xec);
ADJACENT_OFFSET(CharacterObjectLeafOwnerView,y_f0,0xf0);
ADJACENT_OFFSET(CharacterObjectLeafOwnerView,facing_104,0x104);
ADJACENT_OFFSET(CharacterObjectLeafOwnerView,action_id_13c,0x13c);
ADJACENT_OFFSET(CharacterObjectAdjacentView,x_ec,0xec);
ADJACENT_OFFSET(CharacterObjectAdjacentView,y_f0,0xf0);
ADJACENT_OFFSET(CharacterObjectAdjacentView,velocity_x_f4,0xf4);
ADJACENT_OFFSET(CharacterObjectAdjacentView,velocity_y_f8,0xf8);
ADJACENT_OFFSET(CharacterObjectAdjacentView,facing_104,0x104);
ADJACENT_OFFSET(CharacterObjectAdjacentView,phase_state_190,0x190);
ADJACENT_OFFSET(CharacterObjectAdjacentView,phase_index_194,0x194);
ADJACENT_OFFSET(CharacterObjectAdjacentView,owner_364,0x364);
ADJACENT_OFFSET(CharacterObjectAdjacentView,state_six_counter_394,0x394);
ADJACENT_OFFSET(CharacterObjectAdjacentView,phase_counter_396,0x396);
#undef ADJACENT_OFFSET

} // namespace th123

#endif
