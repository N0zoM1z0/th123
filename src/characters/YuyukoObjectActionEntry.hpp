#ifndef TH123_YUYUKO_OBJECT_ACTION_ENTRY_HPP
#define TH123_YUYUKO_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th123 {

class YuyukoEntryMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct YuyukoOwnerView {
    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x5b2];
    signed char byte_6a6;
    signed char byte_6a7;
    signed char byte_6a8;
    unsigned char unknown_6a9[0x133];
    float field_7dc;
};

// Pointer-only partial primary call view. Never construct or embed this receiver.
class YuyukoObjectEntryView {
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
    virtual void *spawn_unparented(int action, float x, float y, unsigned char facing, char layer, const unsigned *words, int count);
    virtual void *spawn_parented(int action, float x, float y, unsigned char facing, char layer, const unsigned *words, int count);

    void continue_action_980();
    void continue_default_action();
    void replace_secondary(short key, float half_width, int divisions, int bands, int blend);

    YuyukoEntryMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char unknown_0fc[0x8];
    signed char facing_104;
    unsigned char unknown_105[0x3];
    float field_108;
    float field_10c;
    unsigned char unknown_110[0x3];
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
    unsigned char unknown_140[0x4];
    int int_144;
    unsigned char unknown_148[0x44];
    unsigned char byte_18c;
    unsigned char unknown_18d[0x7];
    char byte_194;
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
    YuyukoOwnerView *owner_398;
    YuyukoObjectEntryView *parent_39c;
};

typedef char CheckYuyukoOwner_x_ec[offsetof(YuyukoOwnerView, x_ec) == 0xec ? 1 : -1];
typedef char CheckYuyukoOwner_byte_6a7[offsetof(YuyukoOwnerView, byte_6a7) == 0x6a7 ? 1 : -1];
typedef char CheckYuyukoOwner_byte_6a8[offsetof(YuyukoOwnerView, byte_6a8) == 0x6a8 ? 1 : -1];
typedef char CheckYuyukoOwner_field_7dc[offsetof(YuyukoOwnerView, field_7dc) == 0x7dc ? 1 : -1];
typedef char CheckYuyukoObj_motion_004[offsetof(YuyukoObjectEntryView, motion_004) == 0x004 ? 1 : -1];
typedef char CheckYuyukoObj_x_ec[offsetof(YuyukoObjectEntryView, x_ec) == 0x0ec ? 1 : -1];
typedef char CheckYuyukoObj_facing_104[offsetof(YuyukoObjectEntryView, facing_104) == 0x104 ? 1 : -1];
typedef char CheckYuyukoObj_field_108[offsetof(YuyukoObjectEntryView, field_108) == 0x108 ? 1 : -1];
typedef char CheckYuyukoObj_alpha_113[offsetof(YuyukoObjectEntryView, alpha_113) == 0x113 ? 1 : -1];
typedef char CheckYuyukoObj_scale_x_11c[offsetof(YuyukoObjectEntryView, scale_x_11c) == 0x11c ? 1 : -1];
typedef char CheckYuyukoObj_action_id_13c[offsetof(YuyukoObjectEntryView, action_id_13c) == 0x13c ? 1 : -1];
typedef char CheckYuyukoObj_int_144[offsetof(YuyukoObjectEntryView, int_144) == 0x144 ? 1 : -1];
typedef char CheckYuyukoObj_byte_18c[offsetof(YuyukoObjectEntryView, byte_18c) == 0x18c ? 1 : -1];
typedef char CheckYuyukoObj_byte_194[offsetof(YuyukoObjectEntryView, byte_194) == 0x194 ? 1 : -1];
typedef char CheckYuyukoObj_field_198[offsetof(YuyukoObjectEntryView, field_198) == 0x198 ? 1 : -1];
typedef char CheckYuyukoObj_word_1a2[offsetof(YuyukoObjectEntryView, word_1a2) == 0x1a2 ? 1 : -1];
typedef char CheckYuyukoObj_layer_358[offsetof(YuyukoObjectEntryView, layer_358) == 0x358 ? 1 : -1];
typedef char CheckYuyukoObj_params_35c[offsetof(YuyukoObjectEntryView, params_35c) == 0x35c ? 1 : -1];
typedef char CheckYuyukoObj_word_36c[offsetof(YuyukoObjectEntryView, word_36c) == 0x36c ? 1 : -1];
typedef char CheckYuyukoObj_field_378[offsetof(YuyukoObjectEntryView, field_378) == 0x378 ? 1 : -1];
typedef char CheckYuyukoObj_word_394[offsetof(YuyukoObjectEntryView, word_394) == 0x394 ? 1 : -1];
typedef char CheckYuyukoObj_owner_398[offsetof(YuyukoObjectEntryView, owner_398) == 0x398 ? 1 : -1];
typedef char CheckYuyukoObj_parent_39c[offsetof(YuyukoObjectEntryView, parent_39c) == 0x39c ? 1 : -1];

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);

} // namespace th123

#endif
