#ifndef TH123_IKU_OBJECT_UPDATE_HPP
#define TH123_IKU_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th123 {

extern int g_match_identifier;

class IkuUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct IkuFrameAnchorView {
    unsigned char pad_000[0x98];
    int x_98;
    int y_9c;
};

// Pointer-only fighter view used for both the owner and the opponent.
struct IkuUpdateFighterView {
    unsigned char pad_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char pad_0f4[0x10];
    signed char facing_104;
    unsigned char pad_105[0x37];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    unsigned char pad_142[0x16];
    IkuFrameAnchorView *anchor_158;
    unsigned char pad_15c[0x28];
    short word_174;
    unsigned char pad_186[0x10];
    short word_186;
    unsigned char pad_198[0x50e];
    signed char byte_607;
    signed char byte_608;
    signed char byte_609;
    signed char byte_60a;
    signed char byte_60b;
    signed char byte_60c;
    unsigned char pad_6ac[0x3];
    signed char byte_60f;
    unsigned char pad_6b0[0xa8];
    int field_758;
    unsigned char pad_75c[0x4];
    int field_6c0;
    int field_6c4;
    unsigned char pad_768[0x8c];
    signed char byte_750;
    unsigned char byte_751;
    unsigned char pad_7f6[0x76];
    short word_78c;
    unsigned char pad_86e[0x2e];
    short word_7b0;
    unsigned char pad_89e[0x2];
    unsigned char byte_7b2;

    void dispatch_character_wave_handle(unsigned index);
    float stage_surface_height();
    unsigned char check_469ef0();
};

// Matches CharacterObject's non-primary CObjectBase subobject at +0x34c.
class IkuLifetimeBase {
public:
    __forceinline void retire() { --lifetime_330; }

    int lifetime_330;
    unsigned char pad_350[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x34c.
class IkuAttackBase {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int select_sequence(short sequence);
    virtual void slot10();
    virtual unsigned char next_sequence_block();
    virtual void slot18();
    virtual int set_sequence_frame(short frame);
    virtual unsigned char next_sequence_frame();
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

    IkuUpdateMotionView motion_004;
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
    float field_124;
    unsigned char pad_128[0x4];
    float rotation_12c;
    unsigned char pad_130[0xc];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    short frame_timer_142;
    int time_counter_144;
    unsigned char pad_148[0x28];
    IkuUpdateFighterView *target_170;
    unsigned char pad_174[0x1c];
    int field_180;
    signed char byte_184;
    unsigned char pad_195[0x1b7];
};

// Pointer-only primary call view: never construct or embed this receiver.
class IkuObjectUpdateView : public IkuLifetimeBase, public IkuAttackBase {
public:
    virtual void update_action_state();

    unsigned char emit_repeated(int mode, int count200, int count201);
    unsigned char advance_frame();
    unsigned char advance_six(int limit);
    unsigned char advance_phase(int limit);
    float stage_surface_height();
    void set_crop_rect(float u0, float v0, float u1, float v1);
    void set_sprite_uv_size(float u, float v);
    void turn_heading(float bias, float max_step, float y_offset);
    void update_ping_pong_motion();
    void set_secondary_flags(unsigned char a, unsigned char b);
    void set_secondary_alpha(unsigned char alpha);
    void *position_relative(int x, int y);
    void emit_fighter_effect_438ce0(int action, float x, float y, int facing, int layer);
    void publish_bounds(int a, int b, int c, int d, short e, short f, short g);
    void update_default_action();

    unsigned char pad_354[0x8];
    float *params_340;
    unsigned char pad_360[0xc];
    short word_364;
    short word_366;
    short word_368;
    short word_36a;
    unsigned char pad_374[0x4];
    float field_370;
    float field_374;
    float field_378;
    unsigned char pad_384[0x12];
    short word_386;
    IkuUpdateFighterView *owner_348;
    IkuObjectUpdateView *related_34c;
};

#define IKU_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

IKU_UPD_CHECK(IkuFrameAnchorView, x_98, 0x098);
IKU_UPD_CHECK(IkuFrameAnchorView, y_9c, 0x09c);

IKU_UPD_CHECK(IkuUpdateFighterView, x_ec, 0x0ec);
IKU_UPD_CHECK(IkuUpdateFighterView, y_f0, 0x0f0);
IKU_UPD_CHECK(IkuUpdateFighterView, facing_104, 0x104);
IKU_UPD_CHECK(IkuUpdateFighterView, action_id_13c, 0x13c);
IKU_UPD_CHECK(IkuUpdateFighterView, sequence_index_13e, 0x13e);
IKU_UPD_CHECK(IkuUpdateFighterView, frame_index_140, 0x140);
IKU_UPD_CHECK(IkuUpdateFighterView, anchor_158, 0x158);
IKU_UPD_CHECK(IkuUpdateFighterView, word_174, 0x184);
IKU_UPD_CHECK(IkuUpdateFighterView, word_186, 0x196);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_607, 0x6a6);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_608, 0x6a7);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_609, 0x6a8);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_60a, 0x6a9);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_60b, 0x6aa);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_60c, 0x6ab);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_60f, 0x6af);
IKU_UPD_CHECK(IkuUpdateFighterView, field_758, 0x758);
IKU_UPD_CHECK(IkuUpdateFighterView, field_6c0, 0x760);
IKU_UPD_CHECK(IkuUpdateFighterView, field_6c4, 0x764);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_750, 0x7f4);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_751, 0x7f5);
IKU_UPD_CHECK(IkuUpdateFighterView, word_78c, 0x86c);
IKU_UPD_CHECK(IkuUpdateFighterView, word_7b0, 0x89c);
IKU_UPD_CHECK(IkuUpdateFighterView, byte_7b2, 0x8a0);

typedef char Check_IkuLifetimeBase_size[sizeof(IkuLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_IkuAttackBase_size[sizeof(IkuAttackBase) == 0x34c ? 1 : -1];

IKU_UPD_CHECK(IkuObjectUpdateView, motion_004, 0x004);
IKU_UPD_CHECK(IkuObjectUpdateView, x_ec, 0x0ec);
IKU_UPD_CHECK(IkuObjectUpdateView, velocity_y_f8, 0x0f8);
IKU_UPD_CHECK(IkuObjectUpdateView, facing_104, 0x104);
IKU_UPD_CHECK(IkuObjectUpdateView, color_b_110, 0x110);
IKU_UPD_CHECK(IkuObjectUpdateView, color_a_113, 0x113);
IKU_UPD_CHECK(IkuObjectUpdateView, scale_x_11c, 0x11c);
IKU_UPD_CHECK(IkuObjectUpdateView, field_124, 0x124);
IKU_UPD_CHECK(IkuObjectUpdateView, rotation_12c, 0x12c);
IKU_UPD_CHECK(IkuObjectUpdateView, action_id_13c, 0x13c);
IKU_UPD_CHECK(IkuObjectUpdateView, time_counter_144, 0x144);
IKU_UPD_CHECK(IkuObjectUpdateView, target_170, 0x170);
IKU_UPD_CHECK(IkuObjectUpdateView, field_180, 0x190);
IKU_UPD_CHECK(IkuObjectUpdateView, byte_184, 0x194);
IKU_UPD_CHECK(IkuObjectUpdateView, lifetime_330, 0x34c);
IKU_UPD_CHECK(IkuObjectUpdateView, params_340, 0x35c);
IKU_UPD_CHECK(IkuObjectUpdateView, word_364, 0x36c);
IKU_UPD_CHECK(IkuObjectUpdateView, word_36a, 0x372);
IKU_UPD_CHECK(IkuObjectUpdateView, field_370, 0x378);
IKU_UPD_CHECK(IkuObjectUpdateView, field_378, 0x380);
IKU_UPD_CHECK(IkuObjectUpdateView, word_386, 0x396);
IKU_UPD_CHECK(IkuObjectUpdateView, owner_348, 0x398);
IKU_UPD_CHECK(IkuObjectUpdateView, related_34c, 0x39c);

#undef IKU_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine(int angle);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl sqrt_float_value(float value);

} // namespace th123

#endif
