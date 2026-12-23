#ifndef TH123_YOUMU_OBJECT_UPDATE_HPP
#define TH123_YOUMU_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th123 {

class YoumuUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

class YoumuUpdateTargetView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void on_hit(int sequence);

    unsigned char pad_004[0xe8];
    float x_ec;
    float y_f0;
    unsigned char pad_0f4[0xa2];
    short hit_stop_196;
    unsigned char pad_198[0xc];
    float field_1a4;
    float field_1a8;
};

struct YoumuUpdateOwnerView {
    unsigned char pad_000[0xec];
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x8];
    signed char facing_104;
    unsigned char pad_105[0xe];
    unsigned char color_a_113;
    unsigned char pad_114[0x28];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    unsigned char pad_142[0x2e];
    YoumuUpdateTargetView *target_170;
    unsigned char pad_174[0x10];
    short health_184;
    unsigned char pad_186[0x10];
    short hit_stop_196;
    unsigned char pad_198[0x38e];
    short word_526;
    unsigned char pad_528[0x4];
    int field_52c;
    unsigned char pad_530[0x174];
    signed char level_6a4;
    unsigned char pad_6a5[0x2];
    signed char level_6a7;
    unsigned char pad_6a8[0x3];
    signed char level_6ab;
    unsigned char pad_6ac[0x3];
    signed char level_6af;
    unsigned char pad_6b0[0x120];
    short word_7d0;
    short word_7d2;
    unsigned char pad_7d4[0x98];
    short word_86c;
    short word_86e;
    unsigned char pad_870[0x61];
    unsigned char byte_8d1;
    short command_8d2;
    short word_8d4;
    short word_8d6;
    unsigned char pad_8d8[0x4];
    float slash_x_8dc;
    float slash_y_8e0;
    float slash_angle_8e4;
    unsigned char slash_active_8e8;

    void dispatch_character_wave_handle(unsigned index);
    unsigned char is_in_hitstun();
    void dispatch_indexed_event_member(unsigned index);
};

// Matches CharacterObject's non-primary CObjectBase subobject at +0x34c.
class YoumuLifetimeBase {
public:
    int lifetime_34c;
    unsigned char pad_350[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x34c.
class YoumuAttackBase {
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
    virtual void *spawn_unparented(int action, float x, float y, unsigned char facing, signed char layer, const float *words, int count);
    virtual void *spawn_parented(int action, float x, float y, unsigned char facing, signed char layer, const float *words, int count);

    YoumuUpdateMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x4];
    float gravity_100;
    signed char facing_104;
    unsigned char pad_105[0xb];
    unsigned char color_b_110;
    unsigned char color_g_111;
    unsigned char color_r_112;
    unsigned char color_a_113;
    int field_114;
    unsigned char pad_118[0x4];
    float scale_x_11c;
    float scale_y_120;
    float rotation_x_124;
    float rotation_y_128;
    float rotation_12c;
    unsigned char pad_130[0xc];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    short frame_timer_142;
    int time_counter_144;
    unsigned char pad_148[0x28];
    YoumuUpdateTargetView *target_170;
    unsigned char pad_174[0x10];
    short health_184;
    unsigned char pad_186[0x6];
    unsigned char skill_index_18c;
    unsigned char pad_18d[0x3];
    int field_190;
    signed char byte_194;
    unsigned char pad_195[0xb];
    signed char limit_1a0;
    unsigned char pad_1a1[0x1ab];
};

// Pointer-only primary call view: never construct or embed this receiver.
class YoumuObjectUpdateView : public YoumuLifetimeBase, public YoumuAttackBase {
public:
    virtual void update_action_state();

    unsigned char advance_frame();
    unsigned char advance_phase(int limit);
    unsigned char advance_six(int limit);
    unsigned char emit_repeated(int mode, int count200, int count201);
    void *position_relative(int x, int y);
    void publish_bounds(int left, int top, int right, int bottom, short angle, short scale_x, short scale_y);
    void emit_fighter_effect(int effect, float x, float y, int facing, int layer);
    void forward_hit_quantity(int amount, int limit, short kind, signed char flag);
    void apply_delayed_owner_pose(int delay);
    void turn_heading(float bias, float max_step, float y_offset);
    float stage_surface_height();
    void update_ping_pong_motion();
    void update_default_action();

    unsigned char pad_354[0x4];
    signed char byte_358;
    unsigned char pad_359[0x3];
    float *params_35c;
    short word_360;
    unsigned char pad_362[0xa];
    short word_36c;
    short word_36e;
    short word_370;
    unsigned char pad_372[0x2];
    short word_374;
    unsigned char pad_376[0x2];
    float field_378;
    float field_37c;
    float field_380;
    float field_384;
    unsigned char pad_388[0x10];
    YoumuUpdateOwnerView *owner_398;
};

#define YOUMU_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

YOUMU_UPD_CHECK(YoumuUpdateTargetView, x_ec, 0x0ec);
YOUMU_UPD_CHECK(YoumuUpdateTargetView, hit_stop_196, 0x196);
YOUMU_UPD_CHECK(YoumuUpdateTargetView, field_1a4, 0x1a4);

YOUMU_UPD_CHECK(YoumuUpdateOwnerView, x_ec, 0x0ec);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, facing_104, 0x104);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, color_a_113, 0x113);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, action_id_13c, 0x13c);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, target_170, 0x170);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, health_184, 0x184);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, hit_stop_196, 0x196);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, word_526, 0x526);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, field_52c, 0x52c);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, level_6a4, 0x6a4);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, level_6a7, 0x6a7);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, level_6ab, 0x6ab);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, level_6af, 0x6af);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, word_7d0, 0x7d0);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, word_86c, 0x86c);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, byte_8d1, 0x8d1);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, word_8d6, 0x8d6);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, slash_x_8dc, 0x8dc);
YOUMU_UPD_CHECK(YoumuUpdateOwnerView, slash_active_8e8, 0x8e8);

typedef char Check_YoumuLifetimeBase_size[sizeof(YoumuLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_YoumuAttackBase_size[sizeof(YoumuAttackBase) == 0x34c ? 1 : -1];

YOUMU_UPD_CHECK(YoumuObjectUpdateView, motion_004, 0x004);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, x_ec, 0x0ec);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, gravity_100, 0x100);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, facing_104, 0x104);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, color_b_110, 0x110);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, field_114, 0x114);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, scale_x_11c, 0x11c);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, rotation_12c, 0x12c);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, action_id_13c, 0x13c);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, time_counter_144, 0x144);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, target_170, 0x170);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, health_184, 0x184);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, skill_index_18c, 0x18c);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, field_190, 0x190);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, byte_194, 0x194);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, limit_1a0, 0x1a0);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, lifetime_34c, 0x34c);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, byte_358, 0x358);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, params_35c, 0x35c);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, word_360, 0x360);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, word_36c, 0x36c);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, word_374, 0x374);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, field_378, 0x378);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, field_384, 0x384);
YOUMU_UPD_CHECK(YoumuObjectUpdateView, owner_398, 0x398);

#undef YOUMU_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);
extern int g_match_identifier;

} // namespace th123

#endif
