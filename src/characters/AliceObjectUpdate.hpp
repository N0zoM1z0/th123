#ifndef TH123_ALICE_OBJECT_UPDATE_HPP
#define TH123_ALICE_OBJECT_UPDATE_HPP
#include <stddef.h>
namespace th123 {
int __cdecl selector_random_roll(int modulus);
float __cdecl lookup_orientation_sine_quantized_abs(float degrees);
float __cdecl lookup_orientation_cosine_quantized_abs(float degrees);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);
float __cdecl sqrt_float_value(float value);
float __cdecl absolute_scalar_float(float value);
int __cdecl square_int_value(int value);
float __cdecl lookup_orientation_sine(int degrees);
float __cdecl lookup_orientation_cosine(int degrees);
extern int g_battle_difficulty;

class AliceObjectUpdateView;
class AliceUpdateMotionView {
public:
    void set_components(float angle, float magnitude);
    unsigned char opaque_000[0xe8];
};
class AliceSurfaceView {
public:
    void fill_stage_surface_range(float a, float b, float c);
    unsigned char opaque_000[0xc];
};
struct AliceAuxView {
    unsigned char unknown_000[0xe8];
    float field_e8;
    float field_ec;
};
class AliceSequenceSlotsView {
public:
    short *subscript(unsigned index);
    unsigned char opaque_000[4];
};
struct AliceUpdateFrameView {
    unsigned char unknown_000[0x98];
    int offset_x_98;
    int offset_y_9c;
    short command_a0;
    short argument_a2;
};
class AliceUpdateFighterView {
public:
    virtual void slot00();
    virtual int set_action_sequence(short action, int sequence);
    virtual int set_action(short action);
    virtual int select_sequence(short sequence);
    virtual void slot10();
    virtual unsigned char next_sequence_block();
    unsigned char unknown_004[0xe8];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x10];
    signed char facing_104;
    unsigned char unknown_105[0x37];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    unsigned char unknown_142[0x16];
    AliceUpdateFrameView *frame_data_158;
    unsigned char unknown_15c[0x14];
    AliceUpdateFighterView *target_170;
    unsigned char unknown_174[0x10];
    short health_184;
    unsigned char unknown_186[0xa];
    int field_190;
    unsigned char unknown_194[0x314];
    short word_4a8;
    unsigned char unknown_4aa[0x1fa];
    signed char skill_levels_6a4[0x20];
    unsigned char unknown_6c4[0x90];
    int input_horizontal_754;
    int input_vertical_758;
    unsigned input_a_75c;
    unsigned input_b_760;
    unsigned input_c_764;
    unsigned char unknown_768[0x68];
    short word_7d0;
    unsigned char unknown_7d2[0x23];
    unsigned char byte_7f5;
    unsigned char unknown_7f6[0x76];
    short story_effect_phase_done_86c;
    short story_effect_resume_requested_86e;
    unsigned char unknown_870[0x18];
    short word_888;
    short word_88a;
    unsigned char unknown_88c[0x4];
    short doll_counters_890[4];
    short doll_orbit_phase_898;
    short story_doll_count_89a;
    float placed_doll_x_89c[4];
    float placed_doll_y_8ac[4];
    unsigned char orbit_doll_command_pending_8bc;
    unsigned char placed_doll_consumed_8bd[4];
    unsigned char check_469ef0();
    void dispatch_character_wave_handle(unsigned index);
    void apply_guard_crush(short amount);
    void dispatch_indexed_event_member(unsigned index);
    void publish_battle_layout_scalar(float value);
};
class AliceLifetimeBase {
public:
    __forceinline void retire() { --lifetime_34c; }
    int lifetime_34c;
    unsigned char unknown_350[4];
};
class AliceAttackBase {
public:
    virtual void slot00();
    virtual void slot04();
    virtual int set_action(short action);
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
    virtual void *spawn_unparented(int action,float x,float y,unsigned char facing,
        signed char layer,const void *words,int count);
    virtual void *spawn_parented(int action,float x,float y,unsigned char facing,
        signed char layer,const void *words,int count);
    AliceUpdateMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char unknown_0fc[0x4];
    float gravity_100;
    signed char facing_104;
    unsigned char unknown_105[0x3];
    float field_108;
    float field_10c;
    unsigned char color_b_110;
    unsigned char color_g_111;
    unsigned char color_r_112;
    unsigned char color_a_113;
    unsigned field_114;
    unsigned char unknown_118[0x4];
    float scale_x_11c;
    float scale_y_120;
    unsigned char unknown_124[0x8];
    float rotation_12c;
    void *texture_handles_130;
    unsigned char screen_space_134;
    unsigned char stage_projection_enabled_135;
    unsigned char unknown_136[2];
    float stage_projection_y_offset_138;
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    short frame_timer_142;
    int time_counter_144;
    unsigned char unknown_148[0x8];
    void *field_150;
    AliceAuxView * aux_154;
    AliceUpdateFrameView *frame_data_158;
    unsigned char unknown_15c[0x10];
    void * field_16c;
    AliceUpdateFighterView * target_170;
    unsigned char unknown_174[0x10];
    short health_184;
    short max_health_186;
    int round_damage_188;
    signed char skill_index_18c;
    unsigned char unknown_18d[3];
    int field_190;
    signed char byte_194;
    unsigned char unknown_195[0x34c-0x195];
};
class AliceObjectUpdateView : public AliceLifetimeBase, public AliceAttackBase {
public:
    virtual void update_action_state();
    unsigned char update_from_owner_and_target(short expected_state);
    unsigned char update_owner_tracking_and_proximity();
    unsigned char emit_repeated(int mode, int count200, int count201);
    unsigned char advance_frame();
    void update_default_action();
    unsigned char advance_six(int limit);
    unsigned char advance_phase(int limit);
    void release_secondary();
    float stage_surface_height();
    void publish_bounds(int left, int top, int right, int bottom, short angle, short scale_x, short scale_y);
    void turn_heading(float bias, float max_step, float y_offset);
    void *position_relative(int x, int y);
    int apply_current_frame();
    void set_secondary_alpha(unsigned char alpha);
    void update_ping_pong_motion();
    void replace_secondary(int action, float alpha_step, int a, int b, int c);
    void emit_effect(int action, float x, float y, unsigned char facing, int layer);
    void dispatch_indexed_event_member(unsigned index);
    void publish_battle_layout_scalar(float value);
    void set_hue_color(int degrees);
    unsigned unknown_354;
    signed char byte_358;
    unsigned char unknown_359[0x3];
    float *params_35c;
    short word_360;
    unsigned char unknown_362[0xa];
    short word_36c;
    short word_36e;
    short word_370;
    short word_372;
    short word_374;
    unsigned char unknown_376[0x2];
    float field_378;
    float field_37c;
    float field_380;
    float field_384;
    float field_388;
    unsigned char unknown_38c[0xc];
    AliceUpdateFighterView *owner_398;
    AliceObjectUpdateView *related_39c;
    unsigned char unknown_3a0[0xc];
    short placed_doll_slot_3ac;
    __forceinline bool retire_on_collision5();
    __forceinline bool emit_or_retire(int mode, int c1, int c2);
    __forceinline bool is_oob() const;
    __forceinline bool is_vx_over5() const;
};
#define ALICE_CHECK(T,M,O) typedef char Check_##T##_##M[offsetof(T,M)==(O)?1:-1]
ALICE_CHECK(AliceUpdateFighterView, target_170, 0x170);
ALICE_CHECK(AliceUpdateFighterView, health_184, 0x184);
ALICE_CHECK(AliceUpdateFighterView, field_190, 0x190);
ALICE_CHECK(AliceUpdateFighterView, skill_levels_6a4, 0x6a4);
ALICE_CHECK(AliceUpdateFighterView, input_horizontal_754, 0x754);
ALICE_CHECK(AliceUpdateFighterView, word_7d0, 0x7d0);
ALICE_CHECK(AliceUpdateFighterView, word_4a8, 0x4a8);
ALICE_CHECK(AliceUpdateFighterView, byte_7f5, 0x7f5);
ALICE_CHECK(AliceUpdateFighterView, story_effect_phase_done_86c, 0x86c);
ALICE_CHECK(AliceUpdateFighterView, word_888, 0x888);
ALICE_CHECK(AliceUpdateFighterView, doll_counters_890, 0x890);
ALICE_CHECK(AliceUpdateFighterView, placed_doll_x_89c, 0x89c);
ALICE_CHECK(AliceUpdateFighterView, orbit_doll_command_pending_8bc, 0x8bc);
ALICE_CHECK(AliceUpdateFighterView, action_id_13c, 0x13c);
ALICE_CHECK(AliceObjectUpdateView, word_36c, 0x36c);
ALICE_CHECK(AliceObjectUpdateView, field_378, 0x378);
ALICE_CHECK(AliceObjectUpdateView, owner_398, 0x398);
ALICE_CHECK(AliceObjectUpdateView, x_ec, 0xec);
ALICE_CHECK(AliceObjectUpdateView, facing_104, 0x104);
ALICE_CHECK(AliceObjectUpdateView, byte_194, 0x194);
ALICE_CHECK(AliceObjectUpdateView, placed_doll_slot_3ac, 0x3ac);
#undef ALICE_CHECK
} // namespace th123
#endif
