#ifndef TH123_OBJECT_PINGPONG_HPP
#define TH123_OBJECT_PINGPONG_HPP

#include <stddef.h>

namespace th123 {

// Observed primary receiver prefix only. Do not instantiate or embed this view.
class ObjectPingPongView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0c();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1c();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2c();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3c();
    virtual void slot40();
    virtual void *spawn_unparented(int action, float x, float y,
        unsigned char facing, int layer, const unsigned *words, int count);

    void update_ping_pong_motion_and_periodic_spawn();

    unsigned char unknown_004[0xe8];
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char unknown_0fc[8];
    signed char facing_104;
    unsigned char unknown_105[0xe];
    unsigned char ping_pong_phase_113;
    unsigned char unknown_114[8];
    float scale_x_11c;
    float scale_y_120;
    unsigned char unknown_124[8];
    float angle_12c;
    unsigned char unknown_130[0xe];
    short update_mode_13e;
    unsigned char unknown_140[4];
    int time_counter_144;
    unsigned char unknown_148[0x204];
    int lifetime_34c;
    unsigned char unknown_350[8];
    unsigned char spawn_field_358;
    unsigned char unknown_359[3];
    float *parameters_35c;
    unsigned char unknown_360[0xc];
    unsigned short ping_pong_direction_36c;
    unsigned char unknown_36e[0xa];
    float spawn_phase_378;
    float spawn_rate_37c;
};

#define PINGPONG_OFFSET(M,O) typedef char Check_ObjectPingPong_##M[offsetof(ObjectPingPongView,M)==O ? 1 : -1]
PINGPONG_OFFSET(x_ec,0xec);
PINGPONG_OFFSET(y_f0,0xf0);
PINGPONG_OFFSET(velocity_x_f4,0xf4);
PINGPONG_OFFSET(velocity_y_f8,0xf8);
PINGPONG_OFFSET(facing_104,0x104);
PINGPONG_OFFSET(ping_pong_phase_113,0x113);
PINGPONG_OFFSET(scale_x_11c,0x11c);
PINGPONG_OFFSET(scale_y_120,0x120);
PINGPONG_OFFSET(angle_12c,0x12c);
PINGPONG_OFFSET(update_mode_13e,0x13e);
PINGPONG_OFFSET(time_counter_144,0x144);
PINGPONG_OFFSET(lifetime_34c,0x34c);
PINGPONG_OFFSET(spawn_field_358,0x358);
PINGPONG_OFFSET(parameters_35c,0x35c);
PINGPONG_OFFSET(ping_pong_direction_36c,0x36c);
PINGPONG_OFFSET(spawn_phase_378,0x378);
PINGPONG_OFFSET(spawn_rate_37c,0x37c);
#undef PINGPONG_OFFSET

} // namespace th123

#endif
