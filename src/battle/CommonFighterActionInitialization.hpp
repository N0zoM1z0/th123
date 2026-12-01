#pragma once
#include <stddef.h>

namespace th123 {

struct FighterActionScratchView {
    void reset();
};

class CommonActionEntryView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual int set_action(short);
    virtual int select_sequence(short);

    void initialize_common_action_entry();
    void zero_motion();
    void advance_secondary_event_effect_cycle();
    void emit_effect(short, float, float, unsigned char, int);
    void publish_layout_scalar(float);
    void dispatch_event(unsigned);
    void dispatch_sequence_window(signed char, int, int);
    unsigned char advance_frame_and_dispatch();
    void dispatch_character_wave_handle(unsigned int);
    void call_469c70(int, int, int);
    void call_483d60();
    void call_483db0();
    int spawn_owned_object(int, float, float, unsigned char, int, const void *, int);

    FighterActionScratchView *action_scratch()
    {
        return reinterpret_cast<FighterActionScratchView *>(unknown_004);
    }

    unsigned char unknown_004[0xe8];
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char unknown_0fc[0x4];
    float acceleration_y_100;
    signed char facing_104;
    unsigned char unknown_105[0x3];
    float field_108;
    float field_10c;
    unsigned char unknown_110[0x1c];
    float field_12c;
    unsigned char unknown_130[0xc];
    short action_id_13c;
    short field_13e;
    short frame_index_140;
    short frame_timer_142;
    int field_144;
    unsigned char unknown_148[0x44];
    signed char field_18c;
    unsigned char unknown_18d[0x3];
    int phase_state_190;
    unsigned char phase_index_194;
    unsigned char unknown_195;
    short field_196;
    unsigned char unknown_198[0xc];
    float field_1a4;
    float field_1a8;
    unsigned char unknown_1ac[0x2ee];
    unsigned char field_49a;
    unsigned char field_49b;
    unsigned char unknown_49c;
    unsigned char field_49d;
    unsigned char unknown_49e[0x8];
    short field_4a6;
    unsigned char unknown_4a8[0x74];
    short field_51c;
    unsigned char unknown_51e[0x42];
    short field_560;
    unsigned char unknown_562[0xf];
    unsigned char field_571;
    unsigned char field_572;
    unsigned char unknown_573[0x73];
    signed char field_5e6;
    unsigned char unknown_5e7[0xbd];
    // Four card rows share the alternatives in each column.
    signed char skill_levels_6a4[4][4];
    unsigned char unknown_6b4[0xa0];
    int field_754;
    int field_758;
    unsigned char unknown_75c[0xc];
    unsigned field_768;
    unsigned char unknown_76c[0x58];
    unsigned char field_7c4;
    unsigned char unknown_7c5[0xb];
    short field_7d0;
    short field_7d2;
    short field_7d4;
    short field_7d6;
    short field_7d8;
    unsigned char unknown_7da[0x2];
    float field_7dc;
    float field_7e0;
    float field_7e4;
    float field_7e8;
    float field_7ec;
    unsigned char unknown_7f0[0x4];
    unsigned char field_7f4;
    unsigned char unknown_7f5[0x3f];
    short field_834;
    unsigned char unknown_836[0x6];
    unsigned char field_83c;
    unsigned char unknown_83d[0x3];
    float field_840;
    float field_844;
    unsigned char unknown_848[0x6];
    short field_84e;
    short field_850;
    short field_852;
    float field_854;
    float field_858;
    unsigned char unknown_85c[0x28];
    short field_884;
    unsigned char unknown_886[0x6];
    short field_88c;
    short field_88e;
};

#define OFFCHECK(name, off) typedef char CheckCommonActionEntryView_##name[offsetof(CommonActionEntryView, name) == off ? 1 : -1]
OFFCHECK(x_ec, 0xec);
OFFCHECK(y_f0, 0xf0);
OFFCHECK(velocity_x_f4, 0xf4);
OFFCHECK(velocity_y_f8, 0xf8);
OFFCHECK(acceleration_y_100, 0x100);
OFFCHECK(facing_104, 0x104);
OFFCHECK(field_108, 0x108);
OFFCHECK(field_10c, 0x10c);
OFFCHECK(field_12c, 0x12c);
OFFCHECK(action_id_13c, 0x13c);
OFFCHECK(phase_state_190, 0x190);
OFFCHECK(phase_index_194, 0x194);
OFFCHECK(field_196, 0x196);
OFFCHECK(field_1a4, 0x1a4);
OFFCHECK(field_1a8, 0x1a8);
OFFCHECK(field_49a, 0x49a);
OFFCHECK(field_49b, 0x49b);
OFFCHECK(field_4a6, 0x4a6);
OFFCHECK(field_51c, 0x51c);
OFFCHECK(field_560, 0x560);
OFFCHECK(field_571, 0x571);
OFFCHECK(field_572, 0x572);
OFFCHECK(field_5e6, 0x5e6);
OFFCHECK(skill_levels_6a4, 0x6a4);
OFFCHECK(field_754, 0x754);
OFFCHECK(field_758, 0x758);
OFFCHECK(field_768, 0x768);
OFFCHECK(field_7c4, 0x7c4);
OFFCHECK(field_7d0, 0x7d0);
OFFCHECK(field_7d2, 0x7d2);
OFFCHECK(field_7d4, 0x7d4);
OFFCHECK(field_7d6, 0x7d6);
OFFCHECK(field_7d8, 0x7d8);
OFFCHECK(field_7dc, 0x7dc);
OFFCHECK(field_7e0, 0x7e0);
OFFCHECK(field_7e4, 0x7e4);
OFFCHECK(field_7e8, 0x7e8);
OFFCHECK(field_7ec, 0x7ec);
OFFCHECK(field_7f4, 0x7f4);
OFFCHECK(field_834, 0x834);
OFFCHECK(field_83c, 0x83c);
OFFCHECK(field_840, 0x840);
OFFCHECK(field_844, 0x844);
OFFCHECK(field_84e, 0x84e);
OFFCHECK(field_850, 0x850);
OFFCHECK(field_852, 0x852);
OFFCHECK(field_854, 0x854);
OFFCHECK(field_858, 0x858);
OFFCHECK(field_884, 0x884);
OFFCHECK(field_88c, 0x88c);
OFFCHECK(field_88e, 0x88e);
#undef OFFCHECK

} // namespace th123
