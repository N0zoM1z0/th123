#ifndef TH123_PATCHOULI_OBJECT_ACTION_ENTRY_HPP
#define TH123_PATCHOULI_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th123 {

class PatchouliEntryMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct PatchouliAuxiliaryView {
    unsigned char unknown_000[0xe8];
    float x_e8;
    float y_ec;
    unsigned char unknown_0f0[0x8];
    float scale_x_f8;
    float scale_y_fc;
    unsigned char unknown_100[0x4];
    unsigned char facing_104;
};

struct PatchouliFrameDataView {
    unsigned char unknown_000[0x98];
    int offset_x_98;
    int offset_y_9c;
};

struct PatchouliOwnerView {
    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x64];
    PatchouliFrameDataView *frame_data_158;
    unsigned char unknown_15c[0x550];
    signed char byte_6ac;
    signed char byte_6ad;
};

// Pointer-only partial primary call view. Never construct or embed this receiver.
class PatchouliObjectEntryView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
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
    virtual void *spawn_unparented(int action, float x, float y, char facing, char layer, const unsigned *words, int count);
    virtual void *spawn_parented(int action, float x, float y, char facing, char layer, const unsigned *words, int count);

    void continue_action_980();
    void continue_default_action();
    void attach_parent_link(void *target);
    void replace_auxiliary(short resource);
    void replace_secondary(short key, float half_width, int divisions, int bands, int blend);
    float stage_height();

    PatchouliEntryMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char unknown_0fc[0x4];
    float field_100;
    signed char facing_104;
    unsigned char unknown_105[0xb];
    unsigned char color_110;
    unsigned char color_111;
    unsigned char color_112;
    unsigned char alpha_113;
    unsigned char unknown_114[0x8];
    float scale_x_11c;
    float scale_y_120;
    float field_124;
    float field_128;
    float rotation_12c;
    unsigned char unknown_130[0xc];
    short action_id_13c;
    short sequence_id_13e;
    unsigned char unknown_140[0x14];
    PatchouliAuxiliaryView *aux_154;
    unsigned char unknown_158[0x34];
    unsigned char byte_18c;
    unsigned char unknown_18d[0x3];
    int int_190;
    unsigned char byte_194;
    unsigned char unknown_195[0x3];
    float field_198;
    unsigned char unknown_19c[0x6];
    short word_1a2;
    unsigned char unknown_1a4[0x1b4];
    char layer_358;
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
    unsigned char unknown_38c[0x8];
    short word_394;
    short word_396;
    PatchouliOwnerView *owner_398;
    PatchouliObjectEntryView *target_39c;
};

typedef char CheckPatchouliAux_x_e8[offsetof(PatchouliAuxiliaryView, x_e8) == 0xe8 ? 1 : -1];
typedef char CheckPatchouliAux_scale_x_f8[offsetof(PatchouliAuxiliaryView, scale_x_f8) == 0xf8 ? 1 : -1];
typedef char CheckPatchouliAux_facing_104[offsetof(PatchouliAuxiliaryView, facing_104) == 0x104 ? 1 : -1];
typedef char CheckPatchouliFrame_offset_x_98[offsetof(PatchouliFrameDataView, offset_x_98) == 0x98 ? 1 : -1];
typedef char CheckPatchouliOwner_x_ec[offsetof(PatchouliOwnerView, x_ec) == 0xec ? 1 : -1];
typedef char CheckPatchouliOwner_frame_158[offsetof(PatchouliOwnerView, frame_data_158) == 0x158 ? 1 : -1];
typedef char CheckPatchouliOwner_byte_6ac[offsetof(PatchouliOwnerView, byte_6ac) == 0x6ac ? 1 : -1];
typedef char CheckPatchouliObj_motion_004[offsetof(PatchouliObjectEntryView, motion_004) == 0x004 ? 1 : -1];
typedef char CheckPatchouliObj_x_ec[offsetof(PatchouliObjectEntryView, x_ec) == 0x0ec ? 1 : -1];
typedef char CheckPatchouliObj_facing_104[offsetof(PatchouliObjectEntryView, facing_104) == 0x104 ? 1 : -1];
typedef char CheckPatchouliObj_color_110[offsetof(PatchouliObjectEntryView, color_110) == 0x110 ? 1 : -1];
typedef char CheckPatchouliObj_scale_x_11c[offsetof(PatchouliObjectEntryView, scale_x_11c) == 0x11c ? 1 : -1];
typedef char CheckPatchouliObj_action_id_13c[offsetof(PatchouliObjectEntryView, action_id_13c) == 0x13c ? 1 : -1];
typedef char CheckPatchouliObj_aux_154[offsetof(PatchouliObjectEntryView, aux_154) == 0x154 ? 1 : -1];
typedef char CheckPatchouliObj_byte_18c[offsetof(PatchouliObjectEntryView, byte_18c) == 0x18c ? 1 : -1];
typedef char CheckPatchouliObj_field_198[offsetof(PatchouliObjectEntryView, field_198) == 0x198 ? 1 : -1];
typedef char CheckPatchouliObj_word_1a2[offsetof(PatchouliObjectEntryView, word_1a2) == 0x1a2 ? 1 : -1];
typedef char CheckPatchouliObj_layer_358[offsetof(PatchouliObjectEntryView, layer_358) == 0x358 ? 1 : -1];
typedef char CheckPatchouliObj_params_35c[offsetof(PatchouliObjectEntryView, params_35c) == 0x35c ? 1 : -1];
typedef char CheckPatchouliObj_word_36c[offsetof(PatchouliObjectEntryView, word_36c) == 0x36c ? 1 : -1];
typedef char CheckPatchouliObj_field_378[offsetof(PatchouliObjectEntryView, field_378) == 0x378 ? 1 : -1];
typedef char CheckPatchouliObj_word_394[offsetof(PatchouliObjectEntryView, word_394) == 0x394 ? 1 : -1];
typedef char CheckPatchouliObj_owner_398[offsetof(PatchouliObjectEntryView, owner_398) == 0x398 ? 1 : -1];

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
extern int g_match_identifier;

} // namespace th123

#endif
