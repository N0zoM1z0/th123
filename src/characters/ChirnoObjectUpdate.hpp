#ifndef TH123_CHIRNO_OBJECT_UPDATE_HPP
#define TH123_CHIRNO_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th123 {

class ChirnoUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

// Current animation frame of a character object.
struct ChirnoUpdateFrameView {
    unsigned char pad_000[0x88];
    int offset_x_88;
    int offset_y_8c;
    unsigned char pad_090[0x8];
    int offset_x_98;
    int offset_y_9c;
    short state_a0;
    short field_a2;
    short field_a4;
};

struct ChirnoUpdateAuxView {
    unsigned char pad_000[0xe8];
    float field_e8;
};

struct ChirnoUpdateOwnerView {
    virtual void slot_00();
    virtual void set_action(int action, int sequence);
    virtual void slot_08(int value);
    virtual void select_sequence(int sequence);
    unsigned char pad_004[0xe8];
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x8];
    signed char facing_104;
    unsigned char pad_105[0xe];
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
    unsigned char pad_148[0x10];
    ChirnoUpdateFrameView *frame_158;
    unsigned char pad_15c[0x28];
    short health_184;
    unsigned char pad_186[0xa];
    int field_190;
    unsigned char pad_194[0x2];
    short hit_stop_196;
    unsigned char pad_198[0xc];
    float field_1a4;
    float field_1a8;
    unsigned char pad_1ac[0x30e];
    short field_4ba;
    unsigned char pad_4bc[0x2];
    short field_4be;
    unsigned char pad_4c0[0x6c];
    int field_52c;
    unsigned char pad_530[0x41];
    unsigned char byte_571;
    unsigned char pad_572[0x74];
    signed char byte_5e6;
    unsigned char pad_5e7[0xbe];
    signed char skill_level_6a5;
    signed char skill_level_6a6;
    signed char skill_level_6a7;
    signed char skill_level_6a8;
    signed char skill_level_6a9;
    signed char skill_level_6aa;
    signed char skill_level_6ab;
    unsigned char pad_6ac[0x2];
    signed char skill_level_6ae;
    signed char skill_level_6af;
    unsigned char pad_6b0[0x9c];
    float field_74c;
    unsigned char pad_750[0x4];
    int field_754;
    unsigned char pad_758[0x78];
    short field_7d0;
    unsigned char pad_7d2[0x1a];
    float field_7ec;
    float field_7f0;
    unsigned char byte_7f4;
    unsigned char byte_7f5;
    unsigned char pad_7f6[0x96];
    unsigned char byte_88c_unused;
    unsigned char pad_88d[0x3];
    int field_890;
    unsigned char pad_894[0x8];
    unsigned char byte_89c;
    unsigned char pad_89d[0x3];
    int field_8a0;
    int field_8a4;

    void dispatch_character_wave_handle(unsigned index);
    void publish_layout_scalar(float value);
    unsigned char is_in_hitstun();
    void call_469c70(int a, int b, int c);
    unsigned char check_469f30();
    unsigned char check_469f50();
    void dispatch_indexed_event_member(unsigned index);
    void emit_fighter_effect(int effect, float x, float y, unsigned char facing, int layer);
};

// Matches CharacterObject's non-primary CObjectBase subobject at +0x34c.
class ChirnoLifetimeBase {
public:
    int lifetime_34c;
    unsigned char pad_350[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x34c.
class ChirnoAttackBase {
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

    ChirnoUpdateMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x4];
    float gravity_100;
    signed char facing_104;
    unsigned char pad_105[0x3];
    float field_108;
    float field_10c;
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
    unsigned char pad_148[0xc];
    ChirnoUpdateAuxView *aux_154;
    ChirnoUpdateFrameView *frame_158;
    unsigned char pad_15c[0x14];
    ChirnoUpdateOwnerView *target_170;
    unsigned char pad_174[0x10];
    short health_184;
    unsigned char pad_186[0x6];
    signed char skill_index_18c;
    unsigned char pad_18d[0x3];
    int field_190;
    signed char byte_194;
    unsigned char pad_195[0xb];
    signed char limit_1a0;
    unsigned char pad_1a1[0x1ab];
};

// Pointer-only primary call view: never construct or embed this receiver.
class ChirnoObjectUpdateView : public ChirnoLifetimeBase, public ChirnoAttackBase {
public:
    virtual void update_action_state();

    // Inline: its field references are numbered at expansion time, which is
    // what keeps velocity ahead of position in the shared movement steps.
    __forceinline bool is_out_of_arena()
    {
        return x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -100.0;
    }

    unsigned char advance_frame();
    unsigned char advance_phase(int limit);
    unsigned char advance_six(int limit);
    unsigned char emit_repeated(int mode, int count200, int count201);
    void publish_bounds(int left, int top, int right, int bottom, short angle, short scale_x, short scale_y);
    void release_secondary();
    void aim_towards_target(float offset_x, float speed, float offset_y);
    void turn_heading(float bias, float max_step, float y_offset);
    void position_relative(int x, int y);
    void replace_secondary(int action, float alpha_step, int a, int b, int c);
    void emit_fighter_effect(int effect, float x, float y, unsigned char facing, int layer);
    void setup_hitbox_bounds(float left, float top, float right, float bottom);
    void set_sprite_uv_size(float u, float v);
    void publish_layout_scalar(float value);
    float stage_surface_height();
    unsigned char classify_fighter_x_boundary();
    void forward_hit_quantity(int amount, int limit, short kind, signed char flag);
    float sample_stage_height(float x);
    void update_ping_pong_motion();
    void update_default_action();
    // Places this object on a tilted ellipse around a center point.
    void set_orbit_position(float radius, float angle, float tilt, float center_x, float center_y,
                            float scale_x, float scale_y);

    unsigned char pad_354[0x4];
    signed char byte_358;
    unsigned char pad_359[0x3];
    float *params_35c;
    short word_360;
    unsigned char pad_362[0xa];
    short word_36c;
    short word_36e;
    short word_370;
    short word_372;
    short word_374;
    unsigned char pad_376[0x2];
    float field_378;
    float field_37c;
    float field_380;
    float field_384;
    float field_388;
    unsigned char pad_38c[0xc];
    ChirnoUpdateOwnerView *owner_398;
    ChirnoObjectUpdateView *related_39c;
};

#define CHIRNO_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

CHIRNO_UPD_CHECK(ChirnoUpdateOwnerView, x_ec, 0x0ec);
CHIRNO_UPD_CHECK(ChirnoUpdateOwnerView, facing_104, 0x104);
CHIRNO_UPD_CHECK(ChirnoUpdateOwnerView, action_id_13c, 0x13c);
CHIRNO_UPD_CHECK(ChirnoUpdateOwnerView, frame_158, 0x158);
CHIRNO_UPD_CHECK(ChirnoUpdateOwnerView, field_190, 0x190);
CHIRNO_UPD_CHECK(ChirnoUpdateOwnerView, hit_stop_196, 0x196);
CHIRNO_UPD_CHECK(ChirnoUpdateOwnerView, skill_level_6a5, 0x6a5);
CHIRNO_UPD_CHECK(ChirnoUpdateOwnerView, skill_level_6a9, 0x6a9);
CHIRNO_UPD_CHECK(ChirnoUpdateOwnerView, skill_level_6af, 0x6af);
CHIRNO_UPD_CHECK(ChirnoUpdateOwnerView, field_7f0, 0x7f0);
CHIRNO_UPD_CHECK(ChirnoUpdateOwnerView, byte_7f5, 0x7f5);
CHIRNO_UPD_CHECK(ChirnoUpdateOwnerView, byte_89c, 0x89c);

typedef char Check_ChirnoLifetimeBase_size[sizeof(ChirnoLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_ChirnoAttackBase_size[sizeof(ChirnoAttackBase) == 0x34c ? 1 : -1];

CHIRNO_UPD_CHECK(ChirnoObjectUpdateView, motion_004, 0x004);
CHIRNO_UPD_CHECK(ChirnoObjectUpdateView, x_ec, 0x0ec);
CHIRNO_UPD_CHECK(ChirnoObjectUpdateView, facing_104, 0x104);
CHIRNO_UPD_CHECK(ChirnoObjectUpdateView, scale_x_11c, 0x11c);
CHIRNO_UPD_CHECK(ChirnoObjectUpdateView, rotation_12c, 0x12c);
CHIRNO_UPD_CHECK(ChirnoObjectUpdateView, action_id_13c, 0x13c);
CHIRNO_UPD_CHECK(ChirnoObjectUpdateView, field_190, 0x190);
CHIRNO_UPD_CHECK(ChirnoObjectUpdateView, byte_194, 0x194);
CHIRNO_UPD_CHECK(ChirnoObjectUpdateView, lifetime_34c, 0x34c);
CHIRNO_UPD_CHECK(ChirnoObjectUpdateView, byte_358, 0x358);
CHIRNO_UPD_CHECK(ChirnoObjectUpdateView, params_35c, 0x35c);
CHIRNO_UPD_CHECK(ChirnoObjectUpdateView, word_36c, 0x36c);
CHIRNO_UPD_CHECK(ChirnoObjectUpdateView, field_378, 0x378);
CHIRNO_UPD_CHECK(ChirnoObjectUpdateView, field_388, 0x388);
CHIRNO_UPD_CHECK(ChirnoObjectUpdateView, owner_398, 0x398);
CHIRNO_UPD_CHECK(ChirnoObjectUpdateView, related_39c, 0x39c);

#undef CHIRNO_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl lookup_orientation_sine(int degrees);
float __cdecl atan2_degrees(float y, float x);
float __cdecl lookup_orientation_tangent(float angle);
float __cdecl absolute_scalar_float(float value);
float __cdecl sqrt_float_value(float value);
extern int g_match_identifier;

} // namespace th123

#endif
