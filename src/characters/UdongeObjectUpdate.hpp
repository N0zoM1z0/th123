#ifndef TH123_UDONGE_OBJECT_UPDATE_HPP
#define TH123_UDONGE_OBJECT_UPDATE_HPP
#include <stddef.h>
namespace th123 {
int __cdecl selector_random_roll(int modulus);
float __cdecl lookup_orientation_sine_quantized_abs(float degrees);
float __cdecl lookup_orientation_cosine_quantized_abs(float degrees);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);
extern int g_battle_difficulty;

class UdongeObjectUpdateView;
class UdongeUpdateMotionView {
public:
    void set_components(float angle, float magnitude);
    unsigned char opaque_000[0xe8];
};
class UdongeSurfaceView {
public:
    void fill_stage_surface_range(float a, float b, float c);
    unsigned char opaque_000[0xc];
};
struct UdongeAuxView {
    unsigned char unknown_000[0xe8];
    float field_e8;
    float field_ec;
};
class UdongeSequenceSlotsView {
public:
    short *subscript(unsigned index);
    unsigned char opaque_000[4];
};
struct UdongeUpdateFrameView {
    unsigned char unknown_000[0x98];
    int offset_x_98;
    int offset_y_9c;
    short command_a0;
    short argument_a2;
};
class UdongeUpdateFighterView {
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
    unsigned char unknown_105[0x3];
    float field_108;
    float field_10c;
    unsigned char unknown_110[0x3];
    unsigned char color_a_113;
    unsigned char unknown_114[0x18];
    float rotation_12c;
    unsigned char unknown_130[0xc];
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    unsigned char unknown_142[0x16];
    UdongeUpdateFrameView *frame_data_158;
    unsigned char unknown_15c[0x28];
    short health_184;
    unsigned char unknown_186[0xa];
    int field_190;
    unsigned char unknown_194[0x2];
    short word_196;
    unsigned char unknown_198[0x38c];
    short word_524;
    unsigned char unknown_526[0x17e];
    signed char skill_levels_6a4[0x20];
    unsigned char unknown_6c4[0x9c];
    int field_760;
    int field_764;
    unsigned char unknown_768[0x64];
    signed char byte_7cc;
    unsigned char unknown_7cd[3];
    short word_7d0;
    unsigned char unknown_7d2[0xa];
    float field_7dc;
    unsigned char unknown_7e0[0x15];
    unsigned char byte_7f5;
    unsigned char unknown_7f6[0x26];
    short word_81c;
    unsigned char unknown_81e[0x7a];
    short word_898;
    short word_89a;
    float field_89c;
    unsigned char unknown_8a0[0x8];
    short word_8a8;
    unsigned char unknown_8aa[0x6];
    short word_8b0;
    short word_8b2;
    void dispatch_character_wave_handle(unsigned index);
    void apply_guard_crush(short amount);
};
class UdongeLifetimeBase {
public:
    __forceinline void retire() { --lifetime_34c; }
    int lifetime_34c;
    unsigned char unknown_350[4];
};
class UdongeAttackBase {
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
    virtual void *spawn_unparented(int action,float x,float y,unsigned char facing,
        signed char layer,const void *words,int count);
    virtual void *spawn_parented(int action,float x,float y,unsigned char facing,
        signed char layer,const void *words,int count);
    UdongeUpdateMotionView motion_004;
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
    unsigned char unknown_114[0x8];
    float scale_x_11c;
    float scale_y_120;
    unsigned char unknown_124[0x8];
    float rotation_12c;
    UdongeSurfaceView surface_130;
    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    short frame_timer_142;
    int time_counter_144;
    unsigned char unknown_148[0x8];
    void *field_150;
    UdongeAuxView * aux_154;
    UdongeUpdateFrameView *frame_data_158;
    unsigned char unknown_15c[0x10];
    void * field_16c;
    UdongeUpdateFighterView * target_170;
    unsigned char unknown_174[0x10];
    short health_184;
    unsigned char unknown_186[0xa];
    int field_190;
    signed char byte_194;
    unsigned char unknown_195[0x34c-0x195];
};
class UdongeObjectUpdateView : public UdongeLifetimeBase, public UdongeAttackBase {
public:
    virtual void update_action_state();
    unsigned char emit_repeated(int mode, int count200, int count201);
    unsigned char advance_frame();
    void update_default_action();
    unsigned char advance_six(int limit);
    unsigned char advance_phase(int limit);
    float stage_surface_height();
    void publish_bounds(int left, int top, int right, int bottom, short angle, short scale_x, short scale_y);
    void turn_heading(float bias, float max_step, float y_offset);
    void *position_relative(int x, int y);
    int apply_current_frame();
    void set_secondary_alpha(unsigned char alpha);
    void update_ping_pong_motion();
    void replace_secondary(int action, float alpha_step, int a, int b, int c);
    void emit_effect(int action, float x, float y, int facing, int layer);
    unsigned unknown_354;
    signed char byte_358;
    unsigned char unknown_359[0x3];
    float *params_35c;
    unsigned char unknown_360[0xc];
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
    unsigned char unknown_388[0x10];
    UdongeUpdateFighterView *owner_398;
    UdongeObjectUpdateView *related_39c;
};
#define UDONGE_CHECK(T,M,O) typedef char Check_##T##_##M[offsetof(T,M)==(O)?1:-1]
UDONGE_CHECK(UdongeUpdateFighterView, health_184, 0x184);
UDONGE_CHECK(UdongeUpdateFighterView, skill_levels_6a4, 0x6a4);
UDONGE_CHECK(UdongeUpdateFighterView, byte_7cc, 0x7cc);
UDONGE_CHECK(UdongeUpdateFighterView, word_7d0, 0x7d0);
UDONGE_CHECK(UdongeUpdateFighterView, field_7dc, 0x7dc);
UDONGE_CHECK(UdongeUpdateFighterView, rotation_12c, 0x12c);
UDONGE_CHECK(UdongeUpdateFighterView, action_id_13c, 0x13c);
UDONGE_CHECK(UdongeUpdateFighterView, word_8a8, 0x8a8);
UDONGE_CHECK(UdongeUpdateFighterView, word_524, 0x524);
UDONGE_CHECK(UdongeUpdateFighterView, word_196, 0x196);
UDONGE_CHECK(UdongeUpdateFighterView, word_8b0, 0x8b0);
UDONGE_CHECK(UdongeUpdateFighterView, byte_7f5, 0x7f5);
UDONGE_CHECK(UdongeUpdateFighterView, word_81c, 0x81c);
UDONGE_CHECK(UdongeUpdateFighterView, word_898, 0x898);
UDONGE_CHECK(UdongeUpdateFighterView, field_89c, 0x89c);
UDONGE_CHECK(UdongeObjectUpdateView, word_36c, 0x36c);
UDONGE_CHECK(UdongeObjectUpdateView, field_378, 0x378);
UDONGE_CHECK(UdongeObjectUpdateView, owner_398, 0x398);
UDONGE_CHECK(UdongeObjectUpdateView, x_ec, 0xec);
UDONGE_CHECK(UdongeObjectUpdateView, gravity_100, 0x100);
UDONGE_CHECK(UdongeObjectUpdateView, facing_104, 0x104);
UDONGE_CHECK(UdongeObjectUpdateView, byte_194, 0x194);
#undef UDONGE_CHECK
} // namespace th123
#endif
