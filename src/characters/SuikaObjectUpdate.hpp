#ifndef TH123_SUIKA_OBJECT_UPDATE_HPP
#define TH123_SUIKA_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th123 {

class SuikaUpdateMotionView {
public:
    void set_components(float angle, float magnitude);
    int selector_random_range(int min_value, int max_value);

    unsigned char opaque_000[0xe8];
};

// Pointer-only fighter view used for both owner_348 (+0x398) and target_170.
struct SuikaUpdateOwnerView {
    unsigned char pad_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char pad_0f4[0x10];
    signed char facing_104;
    unsigned char pad_105[0x37];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    unsigned char pad_142[0x42];
    short word_174; // +0x184
    unsigned char pad_186[0x396];
    short word_4a8; // +0x51c
    unsigned char pad_51e[0x2];
    short word_4ac; // +0x520
    unsigned char pad_522[0x4];
    short word_4b2; // +0x526
    unsigned char pad_528[0x4];
    int field_4b8; // +0x52c
    unsigned char pad_530[0x175];
    signed char byte_605; // +0x6a5
    unsigned char pad_6a6[0x1];
    signed char byte_607; // +0x6a7
    signed char byte_608; // +0x6a8
    unsigned char pad_6a9[0x2];
    signed char byte_60b; // +0x6ab
    unsigned char pad_6ac[0x1];
    signed char byte_60d; // +0x6ad
    unsigned char pad_6ae[0x9e];
    float field_6ac; // +0x74c
    unsigned char pad_750[0x80];
    short word_730; // +0x7d0
    short word_732; // +0x7d2
    unsigned char pad_7d4[0x8];
    float field_73c; // +0x7dc
    unsigned char pad_7e0[0x15];
    unsigned char byte_751; // +0x7f5

    void dispatch_character_wave_handle(unsigned index);
    void publish_battle_layout_scalar(float value);
};

// Matches CharacterObject's non-primary CObjectBase subobject at +0x34c.
class SuikaLifetimeBase {
public:
    __forceinline void retire() { --lifetime_330; }

    int lifetime_330;
    unsigned char pad_350[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x34c.
class SuikaAttackBase {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int select_sequence(short sequence);
    virtual void slot10();
    virtual unsigned char next_sequence_block();
    virtual void slot18();
    virtual int select_frame(short frame);
    virtual unsigned char next_sequence_frame();
    virtual void slot24();
    virtual void update_action_state();
    virtual void slot2c();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3c();
    virtual void slot40();
    virtual void *spawn_unparented(
        int action,
        float x,
        float y,
        signed char facing,
        signed char layer,
        const void *words,
        int count);
    virtual void *spawn_parented(
        int action,
        float x,
        float y,
        signed char facing,
        signed char layer,
        const void *words,
        int count);

    SuikaUpdateMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x4];
    float acceleration_y_100;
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
    SuikaUpdateOwnerView *target_170;
    unsigned char pad_174[0x10];
    short word_174; // +0x184
    unsigned char pad_186[0xa];
    int field_180; // +0x190
    signed char byte_184; // +0x194
    unsigned char pad_195[0x1b7];
};

// Pointer-only primary call view: never construct or embed this receiver.
class SuikaObjectUpdateView : public SuikaLifetimeBase, public SuikaAttackBase {
public:
    virtual void update_action_state();

    unsigned char advance_frame();
    unsigned char advance_six(int limit);
    unsigned char advance_phase(int limit);
    unsigned char emit_repeated(int mode, int count200, int count201);
    void replace_secondary(int action, float scale, int a2, int a3, int a4);
    void release_secondary();
    void release_auxiliary();
    void turn_heading(float bias, float max_step, float y_offset);
    float stage_surface_height();
    int has_crossed_stage_surface_while_descending();
    void publish_battle_layout_scalar(float value);
    void emit_effect(int id, float x, float y, unsigned char facing, int trailing);
    void forward_hit_quantity(int a0, int a1, short a2, signed char a3);
    void publish_bounds_descriptor(int a0, int a1, int a2, int a3, short a4, short a5, short a6);
    SuikaUpdateOwnerView *position_relative_to_owner(int x, int y);
    void update_ping_pong_motion();
    void update_default_action();

    unsigned char pad_354[0x8];
    float *params_340; // +0x35c
    short word_344; // +0x360
    unsigned char pad_362[0xa];
    short word_364; // +0x36c
    short word_366; // +0x36e
    unsigned char pad_370[0x8];
    float field_370; // +0x378
    float field_374; // +0x37c
    float field_380;
    float field_384;
    float field_388;
    unsigned char pad_38c[0xc];
    SuikaUpdateOwnerView *owner_348; // +0x398
    SuikaObjectUpdateView *related_34c; // +0x39c
};

#define SUIKA_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

SUIKA_UPD_CHECK(SuikaUpdateOwnerView, x_ec, 0x0ec);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, y_f0, 0x0f0);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, facing_104, 0x104);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, action_id_13c, 0x13c);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, sequence_index_13e, 0x13e);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, frame_index_140, 0x140);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, word_174, 0x184);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, word_4a8, 0x51c);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, word_4ac, 0x520);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, word_4b2, 0x526);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, field_4b8, 0x52c);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, byte_605, 0x6a5);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, byte_607, 0x6a7);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, byte_608, 0x6a8);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, byte_60b, 0x6ab);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, byte_60d, 0x6ad);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, field_6ac, 0x74c);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, word_730, 0x7d0);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, word_732, 0x7d2);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, field_73c, 0x7dc);
SUIKA_UPD_CHECK(SuikaUpdateOwnerView, byte_751, 0x7f5);

typedef char Check_SuikaLifetimeBase_size[sizeof(SuikaLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_SuikaAttackBase_size[sizeof(SuikaAttackBase) == 0x34c ? 1 : -1];

SUIKA_UPD_CHECK(SuikaObjectUpdateView, motion_004, 0x004);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, x_ec, 0x0ec);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, velocity_y_f8, 0x0f8);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, acceleration_y_100, 0x100);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, facing_104, 0x104);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, color_b_110, 0x110);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, color_a_113, 0x113);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, scale_x_11c, 0x11c);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, rotation_12c, 0x12c);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, action_id_13c, 0x13c);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, time_counter_144, 0x144);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, target_170, 0x170);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, word_174, 0x184);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, field_180, 0x190);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, byte_184, 0x194);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, lifetime_330, 0x34c);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, params_340, 0x35c);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, word_344, 0x360);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, word_364, 0x36c);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, word_366, 0x36e);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, field_370, 0x378);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, field_374, 0x37c);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, owner_348, 0x398);
SUIKA_UPD_CHECK(SuikaObjectUpdateView, related_34c, 0x39c);

#undef SUIKA_UPD_CHECK

int __cdecl selector_random_roll(int modulus);
float __cdecl lookup_orientation_sine_quantized_abs(float degrees);
float __cdecl lookup_orientation_cosine_quantized_abs(float degrees);
float __cdecl lookup_orientation_sine(int degrees);
float __cdecl lookup_orientation_cosine(int degrees);
float __cdecl lookup_orientation_ratio_quantized_abs(int degrees);
float __cdecl square_float_value(float value);
float __cdecl atan2_degrees(float y, float x);
float __cdecl absolute_scalar_float(float value);

extern int g_match_identifier;

}

#endif
