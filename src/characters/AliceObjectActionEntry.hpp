#ifndef TH123_ALICE_OBJECT_ACTION_ENTRY_HPP
#define TH123_ALICE_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th123 {

class AliceEntryMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct AliceFrameDataView {
    unsigned char unknown_000[0x98];
    int offset_x_98;
    int offset_y_9c;
};

struct AliceOwnerView {
    void dispatch_character_wave_handle(unsigned handle);

    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x64];
    AliceFrameDataView *frame_data_158;
    unsigned char unknown_15c[0x548];
    signed char skill_6a4;
    signed char skill_6a5;
    unsigned char unknown_6a6;
    signed char skill_6a7;
    unsigned char unknown_6a8;
    signed char skill_6a9;
    unsigned char unknown_6aa[0x1f0];
    short word_89a;
};

// Pointer-only primary call view. Never construct or embed this receiver.
class AliceObjectEntryView {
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
    virtual void *spawn_unparented(int action, float x, float y, char facing, int layer, const unsigned *words, int count);
    virtual void *spawn_parented(int action, float x, float y, char facing, int layer, const unsigned *words, int count);

    void continue_action_980();
    void continue_default_action();
    void replace_secondary(short key, float half_width, int divisions, int bands, int blend);

    AliceEntryMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char unknown_0fc[0x8];
    signed char facing_104;
    unsigned char unknown_105[0xe];
    unsigned char alpha_113;
    int field_114;
    unsigned char byte_118;
    unsigned char byte_119;
    unsigned char byte_11a;
    unsigned char unknown_11b;
    float field_11c;
    float field_120;
    float field_124;
    float field_128;
    float field_12c;
    unsigned char unknown_130[0x5];
    unsigned char field_135;
    unsigned char unknown_136[0x2];
    float field_138;
    short action_id_13c;
    short sequence_id_13e;
    unsigned char unknown_140[0x30];
    AliceObjectEntryView *peer_170;
    unsigned char unknown_174[0x18];
    unsigned char field_18c;
    unsigned char unknown_18d[0x3];
    int phase_state_190;
    unsigned char phase_index_194;
    unsigned char unknown_195[0x3];
    float field_198;
    unsigned char unknown_19c[0x6];
    short word_1a2;
    unsigned char unknown_1a4[0x1b4];
    char layer_358;
    unsigned char unknown_359[0x3];
    float *parameters_35c;
    short word_360;
    unsigned char unknown_362[0xa];
    short field_36c;
    short field_36e;
    short field_370;
    short field_372;
    short field_374;
    unsigned char unknown_376[0x2];
    float field_378;
    float field_37c;
    float field_380;
    float field_384;
    float field_388;
    unsigned char unknown_38c[0x8];
    short field_394;
    short field_396;
    AliceOwnerView *owner_398;
    AliceObjectEntryView *linked_object_39c;
};

typedef char CheckAliceFrame_98[offsetof(AliceFrameDataView, offset_x_98) == 0x98 ? 1 : -1];
typedef char CheckAliceOwner_158[offsetof(AliceOwnerView, frame_data_158) == 0x158 ? 1 : -1];
typedef char CheckAliceOwner_6a4[offsetof(AliceOwnerView, skill_6a4) == 0x6a4 ? 1 : -1];
typedef char CheckAliceOwner_6a7[offsetof(AliceOwnerView, skill_6a7) == 0x6a7 ? 1 : -1];
typedef char CheckAliceOwner_6a9[offsetof(AliceOwnerView, skill_6a9) == 0x6a9 ? 1 : -1];
typedef char CheckAliceOwner_89a[offsetof(AliceOwnerView, word_89a) == 0x89a ? 1 : -1];
typedef char CheckAliceObj_x_ec[offsetof(AliceObjectEntryView, x_ec) == 0xec ? 1 : -1];
typedef char CheckAliceObj_alpha_113[offsetof(AliceObjectEntryView, alpha_113) == 0x113 ? 1 : -1];
typedef char CheckAliceObj_field_11c[offsetof(AliceObjectEntryView, field_11c) == 0x11c ? 1 : -1];
typedef char CheckAliceObj_field_135[offsetof(AliceObjectEntryView, field_135) == 0x135 ? 1 : -1];
typedef char CheckAliceObj_field_138[offsetof(AliceObjectEntryView, field_138) == 0x138 ? 1 : -1];
typedef char CheckAliceObj_action_13c[offsetof(AliceObjectEntryView, action_id_13c) == 0x13c ? 1 : -1];
typedef char CheckAliceObj_peer_170[offsetof(AliceObjectEntryView, peer_170) == 0x170 ? 1 : -1];
typedef char CheckAliceObj_field_18c[offsetof(AliceObjectEntryView, field_18c) == 0x18c ? 1 : -1];
typedef char CheckAliceObj_field_198[offsetof(AliceObjectEntryView, field_198) == 0x198 ? 1 : -1];
typedef char CheckAliceObj_word_1a2[offsetof(AliceObjectEntryView, word_1a2) == 0x1a2 ? 1 : -1];
typedef char CheckAliceObj_params_35c[offsetof(AliceObjectEntryView, parameters_35c) == 0x35c ? 1 : -1];
typedef char CheckAliceObj_field_36c[offsetof(AliceObjectEntryView, field_36c) == 0x36c ? 1 : -1];
typedef char CheckAliceObj_field_378[offsetof(AliceObjectEntryView, field_378) == 0x378 ? 1 : -1];
typedef char CheckAliceObj_field_394[offsetof(AliceObjectEntryView, field_394) == 0x394 ? 1 : -1];
typedef char CheckAliceObj_owner_398[offsetof(AliceObjectEntryView, owner_398) == 0x398 ? 1 : -1];
typedef char CheckAliceObj_linked_39c[offsetof(AliceObjectEntryView, linked_object_39c) == 0x39c ? 1 : -1];

int __cdecl selector_random_roll(int limit);
float __cdecl atan2_degrees(float dy, float dx);
extern int g_match_identifier;

} // namespace th123

#endif
