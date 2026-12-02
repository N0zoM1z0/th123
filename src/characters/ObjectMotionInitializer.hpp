#ifndef TH123_OBJECT_MOTION_INITIALIZER_HPP
#define TH123_OBJECT_MOTION_INITIALIZER_HPP

#include <stddef.h>

namespace th123 {

// The real 438C00 receiver begins four bytes into the primary object. Its
// component_f0/f4 are the enclosing object's velocity_x_f4/velocity_y_f8.
// This observed prefix is embedded, so no fake primary-this ABI is declared.
struct ObjectMotionInitializerComponentsView {
    void set_oriented_components(float angle, float magnitude);

    unsigned char unknown_000[0xe8];
    float x_e8;
    float y_ec;
    float velocity_x_f0;
    float velocity_y_f4;
};

struct ObjectMotionInitializerOwnerView {
    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
};

// Pointer-only primary receiver prefix. Never construct or embed this view as
// a complete CharacterObject allocation. Generic owner364 is not roster398.
class ObjectMotionInitializerView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    // Actual primary slot+0C -> 4652A0 consumes only low16; still one DWORD
    // argument slot and RET4. No accepted shared declaration is modified.
    virtual int select_sequence(short sequence);

    void initialize_ping_pong_motion();

    ObjectMotionInitializerComponentsView motion_004;
    unsigned char unknown_0fc[0x17];
    unsigned char alpha_113;
    unsigned char unknown_114[8];
    float scale_x_11c;
    float scale_y_120;
    unsigned char unknown_124[0x1a];
    short sequence_id_13e;
    unsigned char unknown_140[0x21c];
    float *parameters_35c;
    unsigned char unknown_360[4];
    ObjectMotionInitializerOwnerView *owner_364;
    unsigned char unknown_368[4];
    short owner_offset_x_36c;
    short owner_offset_y_36e;
    unsigned char unknown_370[8];
    float phase_378;
    float rate_37c;
};

#define MOTION_INIT_OFFSET(T,M,O) \
    typedef char Check_##T##_##M[offsetof(T,M)==(O) ? 1 : -1]
MOTION_INIT_OFFSET(ObjectMotionInitializerComponentsView,x_e8,0xe8);
MOTION_INIT_OFFSET(ObjectMotionInitializerComponentsView,y_ec,0xec);
MOTION_INIT_OFFSET(ObjectMotionInitializerComponentsView,velocity_x_f0,0xf0);
MOTION_INIT_OFFSET(ObjectMotionInitializerComponentsView,velocity_y_f4,0xf4);
typedef char ObjectMotionInitializerComponentsView_size[
    sizeof(ObjectMotionInitializerComponentsView)==0xf8 ? 1 : -1];
MOTION_INIT_OFFSET(ObjectMotionInitializerOwnerView,x_ec,0xec);
MOTION_INIT_OFFSET(ObjectMotionInitializerOwnerView,y_f0,0xf0);
MOTION_INIT_OFFSET(ObjectMotionInitializerView,motion_004,4);
MOTION_INIT_OFFSET(ObjectMotionInitializerView,alpha_113,0x113);
MOTION_INIT_OFFSET(ObjectMotionInitializerView,scale_x_11c,0x11c);
MOTION_INIT_OFFSET(ObjectMotionInitializerView,scale_y_120,0x120);
MOTION_INIT_OFFSET(ObjectMotionInitializerView,sequence_id_13e,0x13e);
MOTION_INIT_OFFSET(ObjectMotionInitializerView,parameters_35c,0x35c);
MOTION_INIT_OFFSET(ObjectMotionInitializerView,owner_364,0x364);
MOTION_INIT_OFFSET(ObjectMotionInitializerView,owner_offset_x_36c,0x36c);
MOTION_INIT_OFFSET(ObjectMotionInitializerView,owner_offset_y_36e,0x36e);
MOTION_INIT_OFFSET(ObjectMotionInitializerView,phase_378,0x378);
MOTION_INIT_OFFSET(ObjectMotionInitializerView,rate_37c,0x37c);
typedef char ObjectMotionInitializerView_size[
    sizeof(ObjectMotionInitializerView)==0x380 ? 1 : -1];
#undef MOTION_INIT_OFFSET

int __cdecl selector_random_roll(int limit);

} // namespace th123

#endif
