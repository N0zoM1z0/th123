#ifndef TH123_YUYUKO_OBJECT_UPDATE_HPP
#define TH123_YUYUKO_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th123 {

extern float g_update_left, g_update_right, g_update_top;
extern int g_match_identifier;
extern unsigned int g_frame_counter;

class YuyukoUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct YuyukoUpdateTargetView {
    unsigned char pad_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char pad_0f4[0x90];
    short word_174;
};

struct YuyukoUpdateOwnerView {
    unsigned char pad_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char pad_0f4[0x10];
    signed char facing_104;
    unsigned char pad_105[0x37];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    unsigned char pad_142[0x2];
    int time_counter_144;
    unsigned char pad_148[0x28];
    YuyukoUpdateTargetView *target_170;
    unsigned char pad_174[0x10];
    short word_174;
    unsigned char pad_186[0x10];
    short word_186;
    unsigned char pad_198[0x50e];
    signed char byte_606;
    unsigned char pad_6a7[0x2];
    signed char byte_609;
    signed char byte_60a;
    unsigned char pad_6ab[0x1];
    signed char byte_60c;
    signed char byte_60d;
    unsigned char pad_6ae[0xa6];
    int field_6b4;
    int field_6b8;
    unsigned char pad_75c[0x7a];
    short word_7d6;
    unsigned char pad_7d8[0x4];
    float field_7dc;
    unsigned char pad_7e0[0x15];
    unsigned char byte_751;
    unsigned char pad_7f6[0xaa];
    int field_8a0;
    int field_8a4;
    int field_8a8;

    void dispatch_character_wave_handle(unsigned index);
    unsigned char check_469ef0();
};

// Matches CharacterObject's non-primary CObjectBase subobject at +0x34c.
class YuyukoLifetimeBase {
public:
    __forceinline void retire() { --lifetime_330; }

    int lifetime_330;
    unsigned char pad_350[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x34c.
class YuyukoAttackBase {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int select_sequence(short sequence);
    virtual void slot10();
    virtual unsigned char next_sequence_block();
    virtual void slot18();
    virtual int set_sequence_frame(short frame);
    virtual void slot20();
    virtual void slot24();
    virtual void update_action_state();
    virtual void slot2c();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3c();
    virtual void slot40();
    virtual void *spawn_unparented(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);
    virtual void *spawn_parented(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);

    YuyukoUpdateMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x8];
    signed char facing_104;
    unsigned char pad_105[0xb];
    unsigned char color_b_110;
    unsigned char color_g_111;
    unsigned char color_r_112;
    unsigned char color_a_113;
    unsigned char pad_114[0x8];
    float scale_x_11c;
    float scale_y_120;
    unsigned char pad_124[0x8];
    float rotation_12c;
    unsigned char pad_130[0xc];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    short frame_timer_142;
    int time_counter_144;
    unsigned char pad_148[0x28];
    YuyukoUpdateTargetView *target_170;
    unsigned char pad_174[0x10];
    short word_174;
    unsigned char pad_186[0x6];
    signed char byte_17c;
    unsigned char pad_18d[0x3];
    int field_180;
    signed char byte_184;
    unsigned char pad_195[0x1b7];
};

// Pointer-only primary call view: never construct or embed this receiver.
class YuyukoObjectUpdateView : public YuyukoLifetimeBase, public YuyukoAttackBase {
public:
    virtual void update_action_state();

    unsigned char emit_repeated(int mode, int count200, int count201);
    unsigned char advance_frame();
    unsigned char advance_six(int limit);
    unsigned char advance_phase(int limit);
    void replace_secondary(int key, float width, int subdivisions, int bands, int blend);
    void set_secondary_alpha(unsigned char alpha);
    void *position_relative(int x, int y);
    float stage_surface_height();
    void turn_heading(float bias, float max_step, float y_offset);
    void publish_bounds(int a, int b, int c, int d, short e, short f, short g);
    void update_ping_pong_motion();
    void emit_fighter_effect_438ce0(int action, float x, float y, int facing, int layer);
    void update_default_action();

    unsigned char pad_354[0x4];
    signed char byte_33c;
    unsigned char pad_359[0x3];
    float *params_340;
    unsigned char pad_360[0xc];
    short word_364;
    short word_366;
    unsigned char pad_370[0x2];
    short word_36a;
    short word_36c;
    unsigned char pad_376[0x2];
    float field_370;
    float field_374;
    float field_378;
    float field_37c;
    float field_380;
    unsigned char pad_38c[0xc];
    YuyukoUpdateOwnerView *owner_348;
    YuyukoObjectUpdateView *related_34c;
};

#define YUYUKO_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

YUYUKO_UPD_CHECK(YuyukoUpdateTargetView, x_ec, 0x0ec);
YUYUKO_UPD_CHECK(YuyukoUpdateTargetView, y_f0, 0x0f0);
YUYUKO_UPD_CHECK(YuyukoUpdateTargetView, word_174, 0x184);

YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, x_ec, 0x0ec);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, y_f0, 0x0f0);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, facing_104, 0x104);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, action_id_13c, 0x13c);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, sequence_index_13e, 0x13e);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, frame_index_140, 0x140);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, target_170, 0x170);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, word_174, 0x184);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, word_186, 0x196);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, byte_606, 0x6a6);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, byte_609, 0x6a9);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, byte_60a, 0x6aa);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, byte_60c, 0x6ac);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, byte_60d, 0x6ad);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, field_6b4, 0x754);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, field_6b8, 0x758);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, word_7d6, 0x7d6);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, field_7dc, 0x7dc);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, byte_751, 0x7f5);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, field_8a0, 0x8a0);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, field_8a4, 0x8a4);
YUYUKO_UPD_CHECK(YuyukoUpdateOwnerView, field_8a8, 0x8a8);

typedef char Check_YuyukoLifetimeBase_size[sizeof(YuyukoLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_YuyukoAttackBase_size[sizeof(YuyukoAttackBase) == 0x34c ? 1 : -1];

YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, motion_004, 0x004);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, x_ec, 0x0ec);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, y_f0, 0x0f0);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, velocity_x_f4, 0x0f4);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, velocity_y_f8, 0x0f8);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, facing_104, 0x104);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, color_b_110, 0x110);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, color_g_111, 0x111);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, color_r_112, 0x112);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, color_a_113, 0x113);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, scale_x_11c, 0x11c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, scale_y_120, 0x120);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, rotation_12c, 0x12c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, action_id_13c, 0x13c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, sequence_index_13e, 0x13e);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, frame_index_140, 0x140);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, frame_timer_142, 0x142);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, time_counter_144, 0x144);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, target_170, 0x170);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, word_174, 0x184);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, byte_17c, 0x18c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, field_180, 0x190);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, byte_184, 0x194);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, lifetime_330, 0x34c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, byte_33c, 0x358);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, params_340, 0x35c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, word_364, 0x36c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, word_366, 0x36e);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, word_36a, 0x372);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, word_36c, 0x374);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, field_370, 0x378);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, field_374, 0x37c);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, field_378, 0x380);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, field_37c, 0x384);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, field_380, 0x388);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, owner_348, 0x398);
YUYUKO_UPD_CHECK(YuyukoObjectUpdateView, related_34c, 0x39c);

#undef YUYUKO_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine(int angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);
float __cdecl sqrt_float_value(float value);

} // namespace th123

#endif
