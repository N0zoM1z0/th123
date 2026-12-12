#pragma once

#include <stddef.h>
#include "battle/AnimationAuxiliarySprite.hpp"
#include "characters/CharacterObjectConstruction.hpp"

namespace th123 {

struct MeirinEntryFrameView {
    unsigned char unknown_000[0x98];
    int offset_x_98;
    int offset_y_9c;
};

struct MeirinEntryOwnerView {
    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x64];
    MeirinEntryFrameView *frame_data_158;
};

struct MeirinEntryMotionView {
    void set_components(float angle, float magnitude);
    unsigned char unknown_000[0xe8];
};

// Pointer-only primary receiver view for the object entry dispatch.
class MeirinObjectEntryView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    // The native slot uses only the low word of its stack argument.
    virtual int select_sequence(short sequence);
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1c();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2c();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void initialize_action_entry();
    virtual void slot40();
    virtual void *spawn_unparented(int action, float x, float y, unsigned char facing,
                                   unsigned char layer, const unsigned *words, int count);
    virtual void *spawn_parented(int action, float x, float y, unsigned char facing,
                                 unsigned char layer, const unsigned *words, int count);

    void continue_action_980();
    void continue_default_action();
    void replace_secondary(int key, float half_width, int divisions, int bands, int blend);
    void attach_aux_object(short resource_id);
    float stage_height();
    void set_hue_color(int phase);
    void setup_ribbon_arc(float angle, float magnitude, float rotation,
                          float x_scale, float y_scale);

    MeirinEntryMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char unknown_0fc[8];
    signed char facing_104;
    unsigned char unknown_105[0xb];
    unsigned char blue_110;
    unsigned char green_111;
    unsigned char red_112;
    unsigned char alpha_113;
    unsigned char unknown_114[8];
    float scale_x_11c;
    float scale_y_120;
    float field_124;
    float field_128;
    float rotation_12c;
    unsigned char unknown_130[4];
    unsigned char flag_134;
    unsigned char unknown_135[7];
    short action_id_13c;
    short sequence_id_13e;
    unsigned char unknown_140[0x14];
    AuxiliarySpriteRuntimeView *auxiliary_154;
    unsigned char unknown_158[0x34];
    unsigned char index_18c;
    unsigned char unknown_18d[7];
    unsigned char phase_index_194;
    unsigned char unknown_195[3];
    float field_198;
    unsigned char unknown_19c[6];
    short word_1a2;
    unsigned char unknown_1a4[0x1b8];
    float *params_35c;
    short word_360;
    unsigned char unknown_362[0xa];
    short word_36c;
    short word_36e;
    short word_370;
    short word_372;
    short word_374;
    unsigned char unknown_376[2];
    float field_378;
    float field_37c;
    float field_380;
    float field_384;
    float field_388;
    float field_38c;
    float field_390;
    short word_394;
    short word_396;
    MeirinEntryOwnerView *owner_398;
};

#define MEIRIN_ENTRY_OFFSET(T, F, O) typedef char T##_##F##_offset[offsetof(T, F) == O ? 1 : -1]
MEIRIN_ENTRY_OFFSET(MeirinEntryFrameView, offset_x_98, 0x98);
MEIRIN_ENTRY_OFFSET(MeirinEntryOwnerView, frame_data_158, 0x158);
MEIRIN_ENTRY_OFFSET(MeirinObjectEntryView, motion_004, 0x004);
MEIRIN_ENTRY_OFFSET(MeirinObjectEntryView, x_ec, 0xec);
MEIRIN_ENTRY_OFFSET(MeirinObjectEntryView, facing_104, 0x104);
MEIRIN_ENTRY_OFFSET(MeirinObjectEntryView, alpha_113, 0x113);
MEIRIN_ENTRY_OFFSET(MeirinObjectEntryView, flag_134, 0x134);
MEIRIN_ENTRY_OFFSET(MeirinObjectEntryView, action_id_13c, 0x13c);
MEIRIN_ENTRY_OFFSET(MeirinObjectEntryView, auxiliary_154, 0x154);
MEIRIN_ENTRY_OFFSET(MeirinObjectEntryView, index_18c, 0x18c);
MEIRIN_ENTRY_OFFSET(MeirinObjectEntryView, phase_index_194, 0x194);
MEIRIN_ENTRY_OFFSET(MeirinObjectEntryView, word_1a2, 0x1a2);
MEIRIN_ENTRY_OFFSET(MeirinObjectEntryView, params_35c, 0x35c);
MEIRIN_ENTRY_OFFSET(MeirinObjectEntryView, word_36c, 0x36c);
MEIRIN_ENTRY_OFFSET(MeirinObjectEntryView, field_378, 0x378);
MEIRIN_ENTRY_OFFSET(MeirinObjectEntryView, owner_398, 0x398);
#undef MEIRIN_ENTRY_OFFSET

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);

} // namespace th123
