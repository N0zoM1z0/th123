#ifndef TH123_CHARACTER_OBJECT_STEERING_HPP
#define TH123_CHARACTER_OBJECT_STEERING_HPP

#include <stddef.h>

namespace th123 {

float __cdecl atan2_degrees(float y, float x);

// Pointer-only observed target prefix; no complete object is allocated here.
struct CharacterObjectSteeringTargetView {
    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
};

// Field accesses independently checked in TH123 0048CCA0..0048CDD9.
// The common parameter pointer is +35C in TH123, not TH105's +340.
struct CharacterObjectSteeringView {
    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x10];
    signed char facing_104;
    unsigned char unknown_105[0x6b];
    CharacterObjectSteeringTargetView *target_170;
    unsigned char unknown_174[0x1e8];
    float *heading_35c;

    void turn_heading_toward_related(
        float heading_bias, float max_step, float y_offset);
};

#define STEERING_OFFSET(T,M,O) typedef char Check_##T##_##M[offsetof(T,M)==O ? 1 : -1]
STEERING_OFFSET(CharacterObjectSteeringTargetView,x_ec,0xec);
STEERING_OFFSET(CharacterObjectSteeringTargetView,y_f0,0xf0);
STEERING_OFFSET(CharacterObjectSteeringView,x_ec,0xec);
STEERING_OFFSET(CharacterObjectSteeringView,y_f0,0xf0);
STEERING_OFFSET(CharacterObjectSteeringView,facing_104,0x104);
STEERING_OFFSET(CharacterObjectSteeringView,target_170,0x170);
STEERING_OFFSET(CharacterObjectSteeringView,heading_35c,0x35c);
#undef STEERING_OFFSET

} // namespace th123

#endif
