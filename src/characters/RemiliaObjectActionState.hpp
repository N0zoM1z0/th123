#ifndef TH123_REMILIA_OBJECT_ACTION_STATE_HPP
#define TH123_REMILIA_OBJECT_ACTION_STATE_HPP

#include <stddef.h>

namespace th123 {

class RemiliaUpdateMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct RemiliaFrameDataView {
    unsigned char pad_000[0x98];
    int offset_x_98;
    int offset_y_9c;
};

struct RemiliaUpdateOwnerView {
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0c();
    virtual void slot10();
    virtual unsigned char next_sequence_block();

    unsigned char pad_004[0xe8];
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x4];
    float gravity_100;
    unsigned char pad_104[0x38];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    unsigned char pad_142[0x16];
    RemiliaFrameDataView *frame_data_158;
    unsigned char pad_15c[0x28];
    short word_184;
    unsigned char pad_186[0x10];
    short word_196;
    unsigned char pad_198[0x511];
    signed char skill_6a9;
    unsigned char pad_6aa[0x126];
    short word_7d0;
    unsigned char pad_7d2[0x23];
    unsigned char byte_7f5;
    unsigned char pad_7f6[0x9a];
    short word_890;

    void dispatch_character_wave_handle(unsigned index);
};

// Matches CharacterObject's non-primary CObjectBase subobject at +0x34c.
class RemiliaLifetimeBase {
public:
    __forceinline void retire() { --lifetime_34c; }

    int lifetime_34c;
    unsigned char pad_350[0x4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x34c.
class RemiliaAttackBase {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void select_sequence(short sequence);
    virtual void slot10();
    virtual unsigned char next_sequence_block();
    virtual void slot18();
    virtual void slot1c();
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
        int action, float x, float y, char facing, char layer,
        const unsigned *words, int count);
    virtual void *spawn_parented(
        int action, float x, float y, char facing, char layer,
        const unsigned *words, int count);

    RemiliaUpdateMotionView motion_004;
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
    RemiliaUpdateOwnerView *target_170;
    unsigned char pad_174[0x1c];
    int field_190;
    signed char byte_194;
    unsigned char pad_195[0x1b7];
};

// Pointer-only primary call view: never construct or embed this receiver.
class RemiliaObjectUpdateView : public RemiliaLifetimeBase, public RemiliaAttackBase {
public:
    virtual void update_action_state();

    unsigned char emit_repeated(int mode, int count200, int count201);
    unsigned char advance_frame();
    unsigned char advance_phase(int limit);
    void advance_state_six_counter_conditional(int limit);
    void replace_secondary(short key, float width, int subdivisions, int bands, int blend);
    void turn_heading(float bias, float max_step, float y_offset);
    void *position_relative(int x, int y);
    float stage_surface_height_at_x();
    void update_ping_pong_motion();
    void update_default_action();

    unsigned char pad_354[0x8];
    float *params_35c;
    unsigned char pad_360[0xc];
    short word_36c;
    short word_36e;
    unsigned char pad_370[0x8];
    float field_378;
    float field_37c;
    float field_380;
    float field_384;
    float field_388;
    unsigned char pad_38c[0xc];
    RemiliaUpdateOwnerView *owner_398;
    RemiliaObjectUpdateView *related_39c;
};

#define REMILIA_UPD_CHECK(T, M, OFF) \
    typedef char Check_##T##_##M[offsetof(T, M) == (OFF) ? 1 : -1]

REMILIA_UPD_CHECK(RemiliaFrameDataView, offset_x_98, 0x98);
REMILIA_UPD_CHECK(RemiliaFrameDataView, offset_y_9c, 0x9c);

REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, x_ec, 0x0ec);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, y_f0, 0x0f0);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, velocity_x_f4, 0x0f4);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, velocity_y_f8, 0x0f8);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, gravity_100, 0x100);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, action_id_13c, 0x13c);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, sequence_index_13e, 0x13e);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, frame_index_140, 0x140);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, frame_data_158, 0x158);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, word_184, 0x184);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, word_196, 0x196);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, skill_6a9, 0x6a9);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, word_7d0, 0x7d0);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, byte_7f5, 0x7f5);
REMILIA_UPD_CHECK(RemiliaUpdateOwnerView, word_890, 0x890);

typedef char Check_RemiliaLifetimeBase_size[sizeof(RemiliaLifetimeBase) == 0x08 ? 1 : -1];
typedef char Check_RemiliaAttackBase_size[sizeof(RemiliaAttackBase) == 0x34c ? 1 : -1];

REMILIA_UPD_CHECK(RemiliaObjectUpdateView, motion_004, 0x004);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, x_ec, 0x0ec);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, y_f0, 0x0f0);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, velocity_x_f4, 0x0f4);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, velocity_y_f8, 0x0f8);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, facing_104, 0x104);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, color_b_110, 0x110);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, color_g_111, 0x111);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, color_r_112, 0x112);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, color_a_113, 0x113);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, scale_x_11c, 0x11c);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, scale_y_120, 0x120);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, rotation_12c, 0x12c);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, action_id_13c, 0x13c);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, sequence_index_13e, 0x13e);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, frame_index_140, 0x140);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, frame_timer_142, 0x142);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, time_counter_144, 0x144);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, target_170, 0x170);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, field_190, 0x190);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, byte_194, 0x194);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, lifetime_34c, 0x34c);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, params_35c, 0x35c);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, word_36c, 0x36c);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, word_36e, 0x36e);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, field_378, 0x378);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, field_37c, 0x37c);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, field_380, 0x380);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, field_384, 0x384);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, field_388, 0x388);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, owner_398, 0x398);
REMILIA_UPD_CHECK(RemiliaObjectUpdateView, related_39c, 0x39c);

#undef REMILIA_UPD_CHECK

int __cdecl selector_random_roll(int limit);
float __cdecl atan2_degrees(float y, float x);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);

} // namespace th123

#endif
