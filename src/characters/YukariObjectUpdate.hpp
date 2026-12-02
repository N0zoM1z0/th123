#ifndef TH123_YUKARI_OBJECT_UPDATE_HPP
#define TH123_YUKARI_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th123 {

extern int g_match_identifier;
extern float g_update_left, g_update_right, g_update_top;

class YukariUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct YukariUpdateAuxView {
    unsigned char pad_000[0xe8];
    float field_e8;
    float field_ec;
};

struct YukariUpdateTargetView {
    unsigned char check_469ef0();
    unsigned char check_469f10();
    unsigned char check_469f50();

    unsigned char pad_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char pad_0f4[0x10];
    signed char facing_104;
    unsigned char pad_105[0x7f];
    short word_174;
};

// Pointer-only owner view (the spawning fighter).
class YukariUpdateOwnerView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int select_sequence(short sequence);

    void release_auxiliary();
    float stage_surface_height();
    void publish_layout_scalar(float value);
    void dispatch_character_wave_handle(unsigned index);
    void deduct_spirit_487870(int amount);
    unsigned char check_469ef0();

    unsigned char pad_004[0xe8];
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x4];
    float field_100;
    signed char facing_104;
    unsigned char pad_105[0xe];
    unsigned char color_a_113;
    unsigned char pad_114[0x18];
    float rotation_12c;
    unsigned char pad_130[0xc];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    unsigned char pad_142[0x42];
    short word_174;
    unsigned char pad_186[0x10];
    short word_186;
    unsigned char pad_198[0x310];
    short word_4a8;
    unsigned char pad_4aa[0x1fa];
    signed char byte_6a4;
    unsigned char pad_6a5[0x1];
    signed char byte_606;
    unsigned char pad_6a7[0x1];
    signed char byte_608;
    signed char byte_609;
    signed char byte_60a;
    unsigned char pad_6ab[0x1];
    signed char byte_60c;
    unsigned char pad_6ad[0x1];
    signed char byte_6ae;
    unsigned char pad_6af[0x9d];
    float field_6ac;
    unsigned char pad_750[0xa5];
    unsigned char byte_751;
    unsigned char pad_7f6[0x9a];
    short word_7a4;
    short word_7a6;
    unsigned char byte_7a8;
    unsigned char pad_895[0x3];
    float bridge_7ac[4];
    short word_7bc;
    unsigned char pad_8aa[0xa];
    short word_8b4;
    unsigned char pad_8b6[0x2];
    float arr_x_8b8[3];
    float arr_y_8c4[3];
};

// Matches CharacterObject non-primary CObjectBase subobject at +0x34c.
class YukariLifetimeBase {
public:
    __forceinline void retire() { --lifetime_330; }

    int lifetime_330;
    unsigned char pad_350[0x4];
};

// Matches CharacterObject primary AttackObject base at +0x000..+0x34c.
class YukariAttackBase {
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

    YukariUpdateMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x4];
    float field_100;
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
    unsigned char pad_148[0xc];
    YukariUpdateAuxView *aux_154;
    unsigned char pad_158[0x18];
    YukariUpdateTargetView *target_170;
    unsigned char pad_174[0x1c];
    int field_180;
    signed char byte_184;
    unsigned char pad_195[0x1b7];
};

// Pointer-only primary call view: never construct or embed this receiver.
class YukariObjectUpdateView : public YukariLifetimeBase, public YukariAttackBase {
public:
    virtual void update_action_state();

    unsigned char emit_repeated(int mode, int count200, int count201);
    void release_auxiliary();
    unsigned char advance_frame();
    unsigned char advance_six(int limit);
    unsigned char advance_phase(int limit);
    void *position_relative(int x, int y);
    float stage_surface_height();
    void replace_secondary(int key, float width, int subdivisions, int bands, int blend);
    void release_secondary();
    void set_secondary_alpha(unsigned char alpha);
    void publish_layout_scalar(float value);
    void dispatch_character_wave_handle(unsigned index);
    void turn_heading(float bias, float max_step, float y_offset);
    void update_ping_pong_motion();
    void update_default_action();

    unsigned char pad_354[0x8];
    float *params_340;
    short word_344;
    unsigned char pad_362[0xa];
    short word_364;
    short word_366;
    short word_370;
    short word_36a;
    short word_36c;
    unsigned char pad_376[0x2];
    float field_370;
    float field_374;
    float field_378;
    unsigned char pad_384[0x14];
    YukariUpdateOwnerView *owner_348;
    YukariObjectUpdateView *related_34c;
};

#define YUKARI_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

YUKARI_UPD_CHECK(YukariUpdateAuxView, field_e8, 0x0e8);
YUKARI_UPD_CHECK(YukariUpdateAuxView, field_ec, 0x0ec);
YUKARI_UPD_CHECK(YukariUpdateTargetView, x_ec, 0x0ec);
YUKARI_UPD_CHECK(YukariUpdateTargetView, y_f0, 0x0f0);
YUKARI_UPD_CHECK(YukariUpdateTargetView, facing_104, 0x104);
YUKARI_UPD_CHECK(YukariUpdateTargetView, word_174, 0x184);

YUKARI_UPD_CHECK(YukariUpdateOwnerView, word_174, 0x184);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, word_186, 0x196);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, word_4a8, 0x4a8);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_6a4, 0x6a4);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_606, 0x6a6);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_608, 0x6a8);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_609, 0x6a9);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_60a, 0x6aa);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_60c, 0x6ac);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_6ae, 0x6ae);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, field_6ac, 0x74c);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_751, 0x7f5);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, word_7a4, 0x890);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, word_7a6, 0x892);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, byte_7a8, 0x894);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, bridge_7ac, 0x898);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, word_7bc, 0x8a8);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, word_8b4, 0x8b4);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, arr_x_8b8, 0x8b8);
YUKARI_UPD_CHECK(YukariUpdateOwnerView, arr_y_8c4, 0x8c4);

typedef char Check_YukariLifetimeBase_size[sizeof(YukariLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_YukariAttackBase_size[sizeof(YukariAttackBase) == 0x34c ? 1 : -1];

YUKARI_UPD_CHECK(YukariObjectUpdateView, aux_154, 0x154);
YUKARI_UPD_CHECK(YukariObjectUpdateView, target_170, 0x170);
YUKARI_UPD_CHECK(YukariObjectUpdateView, field_180, 0x190);
YUKARI_UPD_CHECK(YukariObjectUpdateView, byte_184, 0x194);
YUKARI_UPD_CHECK(YukariObjectUpdateView, lifetime_330, 0x34c);
YUKARI_UPD_CHECK(YukariObjectUpdateView, params_340, 0x35c);
YUKARI_UPD_CHECK(YukariObjectUpdateView, word_344, 0x360);
YUKARI_UPD_CHECK(YukariObjectUpdateView, word_364, 0x36c);
YUKARI_UPD_CHECK(YukariObjectUpdateView, word_366, 0x36e);
YUKARI_UPD_CHECK(YukariObjectUpdateView, word_370, 0x370);
YUKARI_UPD_CHECK(YukariObjectUpdateView, word_36a, 0x372);
YUKARI_UPD_CHECK(YukariObjectUpdateView, word_36c, 0x374);
YUKARI_UPD_CHECK(YukariObjectUpdateView, field_370, 0x378);
YUKARI_UPD_CHECK(YukariObjectUpdateView, field_374, 0x37c);
YUKARI_UPD_CHECK(YukariObjectUpdateView, field_378, 0x380);
YUKARI_UPD_CHECK(YukariObjectUpdateView, owner_348, 0x398);
YUKARI_UPD_CHECK(YukariObjectUpdateView, related_34c, 0x39c);

#undef YUKARI_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);
int __cdecl square_int_value(int value);
float __cdecl lookup_orientation_sine(int angle);

} // namespace th123

#endif
