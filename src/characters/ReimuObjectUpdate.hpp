#ifndef TH123_REIMU_OBJECT_UPDATE_HPP
#define TH123_REIMU_OBJECT_UPDATE_HPP
#include <stddef.h>
namespace th123 {
int __cdecl selector_random_roll(int modulus);
unsigned int __cdecl mt19937_next_u32();
float __cdecl lookup_orientation_sine_quantized_abs(float degrees);
float __cdecl lookup_orientation_cosine_quantized_abs(float degrees);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);
float __cdecl sqrt_float_value(float value);
float __cdecl absolute_scalar_float(float value);
int __cdecl square_int_value(int value);
float __cdecl lookup_orientation_sine(int degrees);
float __cdecl lookup_orientation_ratio_quantized_abs(int degrees);
float __cdecl lookup_orientation_cosine(int degrees);
extern int g_battle_difficulty;
struct ReimuCameraView {
    unsigned char unknown_00[0x5c];
    float viewport_left;
    float viewport_top;
    float viewport_right;
    float viewport_bottom;
};
extern ReimuCameraView g_battle_camera;

class ReimuObjectUpdateView;
class ReimuUpdateMotionView {
public:
    int selector_random_range(int lower, int upper);
    void set_components(float angle, float magnitude);
    unsigned char opaque_000[0xe8];
};
class ReimuSurfaceView {
public:
    void fill_stage_surface_range(float a, float b, float c);
    unsigned char opaque_000[0xc];
};
struct ReimuAuxView {
    unsigned char unknown_000[0xe8];
    float field_e8;
    float field_ec;
    unsigned char unknown_0f0[0x8];
    float scale_x_f8;
    float scale_y_fc;
    unsigned char unknown_100[0x4];
    signed char facing_104;
};
class ReimuSequenceSlotsView {
public:
    short *subscript(unsigned index);
    unsigned char opaque_000[4];
};
struct ReimuUpdateFrameView {
    unsigned char unknown_000[0x98];
    int offset_x_98;
    int offset_y_9c;
    short command_a0;
    short argument_a2;
};
class ReimuUpdateFighterView {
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
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char unknown_0fc[0x8];
    signed char facing_104;
    unsigned char unknown_105[0xe];
    unsigned char color_a_113;
    unsigned char unknown_114[0x8];
    float scale_x_11c;
    float scale_y_120;
    unsigned char unknown_124[0x18];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    short frame_timer_142;
    unsigned char unknown_144[0x14];
    ReimuUpdateFrameView *frame_data_158;
    unsigned char unknown_15c[0xc];
    ReimuUpdateFighterView *opponent_168;
    unsigned char unknown_16c[0x4];
    ReimuUpdateFighterView *target_170;
    unsigned char unknown_174[0x10];
    short health_184;
    short max_health_186;
    int round_damage_188;
    unsigned char unknown_18c[0x4];
    int field_190;
    unsigned char unknown_194[0x2];
    short hit_stop_196;
    unsigned char unknown_198[0x306];
    short word_49e;
    unsigned char unknown_4a0[0x8];
    short word_4a8;
    unsigned char unknown_4aa[0x10];
    short word_4ba;
    unsigned char unknown_4bc[0x2];
    short word_4be;
    unsigned char unknown_4c0[0x5c];
    short melee_invulnerable_time_51c;
    unsigned char unknown_51e[0x2];
    short bullet_invulnerable_time_520;
    unsigned char unknown_522[0x2a];
    float field_54c;
    unsigned char unknown_550[0x94];
    short word_5e4;
    unsigned char unknown_5e6[0xbe];
    signed char skill_levels_6a4[0x20];
    unsigned char unknown_6c4[0x90];
    int input_horizontal_754;
    int input_vertical_758;
    unsigned input_a_75c;
    unsigned input_b_760;
    unsigned input_c_764;
    unsigned char unknown_768[0x68];
    short word_7d0;
    unsigned char unknown_7d2[0x6];
    short word_7d8;
    unsigned char unknown_7da[0x1a];
    unsigned char byte_7f4;
    unsigned char byte_7f5;
    unsigned char unknown_7f6[0x76];
    short story_effect_phase_done_86c;
    short story_effect_resume_requested_86e;
    unsigned char unknown_870[0x18];
    short word_888;
    short word_88a;
    unsigned char unknown_88c[0x4];
    short continuous_time_stop_ticks_890;
    short alternating_time_stop_ticks_892;
    short word_894;
    unsigned char unknown_896[0x2];
    short word_898;
    short word_89a;
    unsigned char byte_89c;
    unsigned char unknown_89d[0x3];
    short word_8a0;
    short story_target_respawn_ticks_8a2;
    unsigned char unknown_8a4[0x8];
    // Unverified TH105 field names; offsets are assigned as each action is checked natively.
    // (color and time-stop marker live at their native offsets above)
    short flag_0, flag_4, state_4, delay_3, orb_charges, orb_charge_ticks;
    float inner_boundary_min_x, inner_boundary_max_x, inner_boundary_max_y, inner_boundary_min_y;
    float outer_boundary_min_x, outer_boundary_max_x, outer_boundary_max_y, outer_boundary_min_y;
    float stage_surface_height();
    unsigned char check_469ef0();
    unsigned char check_469f50();
    void dispatch_character_wave_handle(unsigned index);
    void apply_guard_crush(short amount);
    void dispatch_indexed_event_member(unsigned index);
    void publish_battle_layout_scalar(float value);
    void spawn_owned_object_via_manager(int action, float x, float y, unsigned char facing,
                                        signed char layer, const void *words, int count);
};
class ReimuLifetimeBase {
public:
    __forceinline void retire() { --lifetime_34c; }
    int lifetime_34c;
    unsigned char unknown_350[4];
};
class ReimuAttackBase {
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
    ReimuUpdateMotionView motion_004;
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
    float rotation_x_124;
    float rotation_y_128;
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
    ReimuAuxView * aux_154;
    ReimuUpdateFrameView *frame_data_158;
    unsigned char unknown_15c[0x10];
    void * field_16c;
    ReimuUpdateFighterView * target_170;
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
class ReimuObjectUpdateView : public ReimuLifetimeBase, public ReimuAttackBase {
public:
    virtual void update_action_state();
    __forceinline void advance_orbit();
    void replace_secondary_ex(int action,int mode,float alpha_step,int a,int b,int c);
    unsigned char update_from_owner_and_target(short expected_state);
    unsigned char update_owner_tracking_and_proximity();
    unsigned char emit_repeated(int mode, int count200, int count201);
    unsigned char advance_frame();
    void update_default_action();
    void release_auxiliary_renderer();
    void replace_auxiliary(short resource);
    unsigned char crossed_surface_descending();
    unsigned char advance_six(int limit);
    unsigned char advance_phase(int limit);
    void release_secondary();
    float stage_surface_height();
    void publish_bounds(int left, int top, int right, int bottom, short angle, short scale_x, short scale_y);
    void set_crop_rect(float left, float top, float right, float bottom);
    void turn_heading(float bias, float max_step, float y_offset);
    void *position_relative(int x, int y);
    int apply_current_frame();
    void set_secondary_alpha(unsigned char alpha);
    void update_ping_pong_motion();
    void replace_secondary(short action, float alpha_step, int a, int b, int c);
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
    ReimuUpdateFighterView *owner_398;
    ReimuObjectUpdateView *related_39c;
    unsigned char unknown_3a0[0xc];
    __forceinline bool retire_on_collision5();
    __forceinline bool emit_or_retire(int mode, int c1, int c2);
    __forceinline bool is_oob() const;
    __forceinline bool is_outside_wide() const
    {
        return x_ec > 1680.0 || x_ec < -400.0
            || y_f0 > 1000.0 || y_f0 < -160.0f;
    }
    __forceinline bool is_vx_over5() const;
};
#define REIMU_CHECK(T,M,O) typedef char Check_##T##_##M[offsetof(T,M)==(O)?1:-1]
REIMU_CHECK(ReimuUpdateFighterView, color_a_113, 0x113);
REIMU_CHECK(ReimuUpdateFighterView, target_170, 0x170);
REIMU_CHECK(ReimuUpdateFighterView, hit_stop_196, 0x196);
REIMU_CHECK(ReimuUpdateFighterView, melee_invulnerable_time_51c, 0x51c);
REIMU_CHECK(ReimuUpdateFighterView, field_54c, 0x54c);
REIMU_CHECK(ReimuUpdateFighterView, word_5e4, 0x5e4);
REIMU_CHECK(ReimuUpdateFighterView, byte_7f4, 0x7f4);
REIMU_CHECK(ReimuUpdateFighterView, continuous_time_stop_ticks_890, 0x890);
REIMU_CHECK(ReimuUpdateFighterView, story_target_respawn_ticks_8a2, 0x8a2);
REIMU_CHECK(ReimuUpdateFighterView, health_184, 0x184);
REIMU_CHECK(ReimuUpdateFighterView, field_190, 0x190);
REIMU_CHECK(ReimuUpdateFighterView, skill_levels_6a4, 0x6a4);
REIMU_CHECK(ReimuUpdateFighterView, input_horizontal_754, 0x754);
REIMU_CHECK(ReimuUpdateFighterView, word_7d0, 0x7d0);
REIMU_CHECK(ReimuUpdateFighterView, word_4a8, 0x4a8);
REIMU_CHECK(ReimuUpdateFighterView, word_4be, 0x4be);
REIMU_CHECK(ReimuUpdateFighterView, velocity_x_f4, 0xf4);
REIMU_CHECK(ReimuUpdateFighterView, byte_7f5, 0x7f5);
REIMU_CHECK(ReimuUpdateFighterView, word_7d8, 0x7d8);
REIMU_CHECK(ReimuUpdateFighterView, story_effect_phase_done_86c, 0x86c);
REIMU_CHECK(ReimuUpdateFighterView, word_888, 0x888);
REIMU_CHECK(ReimuUpdateFighterView, action_id_13c, 0x13c);
REIMU_CHECK(ReimuObjectUpdateView, word_36c, 0x36c);
REIMU_CHECK(ReimuObjectUpdateView, field_378, 0x378);
REIMU_CHECK(ReimuObjectUpdateView, owner_398, 0x398);
REIMU_CHECK(ReimuObjectUpdateView, x_ec, 0xec);
REIMU_CHECK(ReimuObjectUpdateView, facing_104, 0x104);
REIMU_CHECK(ReimuObjectUpdateView, byte_194, 0x194);
#undef REIMU_CHECK
} // namespace th123
#endif
