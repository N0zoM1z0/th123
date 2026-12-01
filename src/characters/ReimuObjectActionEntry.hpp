#ifndef TH123_REIMU_OBJECT_ACTION_ENTRY_HPP
#define TH123_REIMU_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th123 {

class ReimuEntryMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct ReimuFrameDataView {
    unsigned char unknown_000[0x98];
    int offset_x_98;
    int offset_y_9c;
};

struct ReimuOwnerView {
    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x64];
    ReimuFrameDataView *frame_data_158;
    unsigned char unknown_15c[0x549];
    signed char skill_6a5;
    unsigned char unknown_6a6[0x2];
    signed char skill_6a8;
    unsigned char unknown_6a9[0x5];
    signed char skill_6ae;
};

struct ReimuTargetView {
    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
};

// Pointer-only partial primary call view. Never construct or embed this receiver.
class ReimuObjectEntryView {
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
    void aim_towards_target(float offset_x, float speed, float offset_y);
    void setup_hitbox_bounds(float a, float b, float c, float d);
    void replace_secondary(short key, float half_width, int divisions, int bands, int blend);

    ReimuEntryMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char unknown_0fc[0x8];
    signed char facing_104;
    unsigned char unknown_105[0x3];
    float field_108;
    float field_10c;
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
    unsigned char unknown_140[0x30];
    ReimuTargetView *target_170;
    unsigned char unknown_174[0x10];
    short word_184;
    unsigned char unknown_186[0x6];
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
    ReimuOwnerView *owner_398;
    ReimuObjectEntryView *related_39c;
};

typedef char CheckReimuFrame_98[offsetof(ReimuFrameDataView, offset_x_98) == 0x98 ? 1 : -1];
typedef char CheckReimuOwner_158[offsetof(ReimuOwnerView, frame_data_158) == 0x158 ? 1 : -1];
typedef char CheckReimuOwner_6a5[offsetof(ReimuOwnerView, skill_6a5) == 0x6a5 ? 1 : -1];
typedef char CheckReimuOwner_6ae[offsetof(ReimuOwnerView, skill_6ae) == 0x6ae ? 1 : -1];
typedef char CheckReimuObj_x_ec[offsetof(ReimuObjectEntryView, x_ec) == 0x0ec ? 1 : -1];
typedef char CheckReimuObj_field_108[offsetof(ReimuObjectEntryView, field_108) == 0x108 ? 1 : -1];
typedef char CheckReimuObj_alpha_113[offsetof(ReimuObjectEntryView, alpha_113) == 0x113 ? 1 : -1];
typedef char CheckReimuObj_scale_11c[offsetof(ReimuObjectEntryView, scale_x_11c) == 0x11c ? 1 : -1];
typedef char CheckReimuObj_action_13c[offsetof(ReimuObjectEntryView, action_id_13c) == 0x13c ? 1 : -1];
typedef char CheckReimuObj_target_170[offsetof(ReimuObjectEntryView, target_170) == 0x170 ? 1 : -1];
typedef char CheckReimuObj_word_184[offsetof(ReimuObjectEntryView, word_184) == 0x184 ? 1 : -1];
typedef char CheckReimuObj_byte_18c[offsetof(ReimuObjectEntryView, byte_18c) == 0x18c ? 1 : -1];
typedef char CheckReimuObj_field_198[offsetof(ReimuObjectEntryView, field_198) == 0x198 ? 1 : -1];
typedef char CheckReimuObj_word_1a2[offsetof(ReimuObjectEntryView, word_1a2) == 0x1a2 ? 1 : -1];
typedef char CheckReimuObj_params_35c[offsetof(ReimuObjectEntryView, params_35c) == 0x35c ? 1 : -1];
typedef char CheckReimuObj_word_36c[offsetof(ReimuObjectEntryView, word_36c) == 0x36c ? 1 : -1];
typedef char CheckReimuObj_field_378[offsetof(ReimuObjectEntryView, field_378) == 0x378 ? 1 : -1];
typedef char CheckReimuObj_word_394[offsetof(ReimuObjectEntryView, word_394) == 0x394 ? 1 : -1];
typedef char CheckReimuObj_owner_398[offsetof(ReimuObjectEntryView, owner_398) == 0x398 ? 1 : -1];
typedef char CheckReimuObj_related_39c[offsetof(ReimuObjectEntryView, related_39c) == 0x39c ? 1 : -1];

int __cdecl selector_random_roll(int limit);
unsigned int __cdecl mt19937_next_u32();
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_int_deg(int deg);
float __cdecl atan2_degrees(float dy, float dx);
extern int g_match_identifier;

} // namespace th123

#endif
