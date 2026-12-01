#ifndef TH123_MARISA_OBJECT_ACTION_ENTRY_HPP
#define TH123_MARISA_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th123 {

struct MarisaEntryMotionView {
    unsigned char base_000;
    void set_components(float angle, float magnitude);
};

struct MarisaAuxiliaryView {
    unsigned char pad_000[0xe8];
    float field_e8;
    float field_ec;
    unsigned char pad_0f0[0x8];
    float field_f8;
    float field_fc;
    unsigned char pad_100[0x4];
    unsigned char facing_104;
};

struct MarisaFrameDataView {
    unsigned char pad_000[0x98];
    int offset_x_98;
    int offset_y_9c;
};

struct MarisaOwnerView {
    unsigned char pad_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char pad_0f4[0x64];
    MarisaFrameDataView *frame_data_158;
    unsigned char pad_15c[0x14];
    MarisaOwnerView *target_170;
    unsigned char pad_174[0x53b];
    signed char skill_6af;
    unsigned char pad_6b0[0x1e8];
    float field_898;

    int spawn_owned(int action, float x, float y, char facing, char layer, const unsigned *words, int count);
};

// Pointer-only primary call view. Never construct or embed this receiver.
class MarisaObjectEntryView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int select_sequence(short sequence);
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual int select_frame(short frame);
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
    void replace_secondary(short key, float half_width, int divisions, int bands, int blend);
    void replace_auxiliary(short resource);
    void setup_hitbox_bounds(float a, float b, float c, float d);

    MarisaEntryMotionView motion_004;
    unsigned char pad_005[0xe7];
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x8];
    signed char facing_104;
    unsigned char pad_105[0x3];
    float field_108;
    float field_10c;
    unsigned char color_b_110;
    unsigned char color_g_111;
    unsigned char color_r_112;
    unsigned char color_a_113;
    unsigned char pad_114[0x8];
    float scale_x_11c;
    float scale_y_120;
    float field_124;
    float field_128;
    float rotation_12c;
    unsigned char pad_130[0x4];
    unsigned char byte_134;
    unsigned char byte_135;
    unsigned char pad_136[0x2];
    float field_138;
    short action_id_13c;
    short sequence_id_13e;
    short frame_id_140;
    unsigned char pad_142[0x2];
    int time_counter_144;
    unsigned char pad_148[0xc];
    MarisaAuxiliaryView *aux_154;
    unsigned char pad_158[0x18];
    MarisaOwnerView *target_170;
    unsigned char pad_174[0x18];
    unsigned char byte_18c;
    unsigned char pad_18d[0x3];
    int field_190;
    char byte_194;
    unsigned char pad_195[0x3];
    float field_198;
    unsigned char pad_19c[0x6];
    short word_1a2;
    unsigned char pad_1a4[0x1b8];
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
    unsigned char pad_38c[0x8];
    short word_394;
    short word_396;
    MarisaOwnerView *owner_398;
    MarisaObjectEntryView *related_39c;
};

typedef char CheckMarisaAux_facing_104[offsetof(MarisaAuxiliaryView, facing_104) == 0x104 ? 1 : -1];
typedef char CheckMarisaOwner_frame_158[offsetof(MarisaOwnerView, frame_data_158) == 0x158 ? 1 : -1];
typedef char CheckMarisaOwner_target_170[offsetof(MarisaOwnerView, target_170) == 0x170 ? 1 : -1];
typedef char CheckMarisaOwner_field_898[offsetof(MarisaOwnerView, field_898) == 0x898 ? 1 : -1];
typedef char CheckMarisaEntry_x_ec[offsetof(MarisaObjectEntryView, x_ec) == 0xec ? 1 : -1];
typedef char CheckMarisaEntry_facing_104[offsetof(MarisaObjectEntryView, facing_104) == 0x104 ? 1 : -1];
typedef char CheckMarisaEntry_color_a_113[offsetof(MarisaObjectEntryView, color_a_113) == 0x113 ? 1 : -1];
typedef char CheckMarisaEntry_field_138[offsetof(MarisaObjectEntryView, field_138) == 0x138 ? 1 : -1];
typedef char CheckMarisaEntry_action_id_13c[offsetof(MarisaObjectEntryView, action_id_13c) == 0x13c ? 1 : -1];
typedef char CheckMarisaEntry_aux_154[offsetof(MarisaObjectEntryView, aux_154) == 0x154 ? 1 : -1];
typedef char CheckMarisaEntry_target_170[offsetof(MarisaObjectEntryView, target_170) == 0x170 ? 1 : -1];
typedef char CheckMarisaEntry_byte_18c[offsetof(MarisaObjectEntryView, byte_18c) == 0x18c ? 1 : -1];
typedef char CheckMarisaEntry_byte_194[offsetof(MarisaObjectEntryView, byte_194) == 0x194 ? 1 : -1];
typedef char CheckMarisaEntry_field_198[offsetof(MarisaObjectEntryView, field_198) == 0x198 ? 1 : -1];
typedef char CheckMarisaEntry_word_1a2[offsetof(MarisaObjectEntryView, word_1a2) == 0x1a2 ? 1 : -1];
typedef char CheckMarisaEntry_params_35c[offsetof(MarisaObjectEntryView, params_35c) == 0x35c ? 1 : -1];
typedef char CheckMarisaEntry_word_36c[offsetof(MarisaObjectEntryView, word_36c) == 0x36c ? 1 : -1];
typedef char CheckMarisaEntry_field_378[offsetof(MarisaObjectEntryView, field_378) == 0x378 ? 1 : -1];
typedef char CheckMarisaEntry_word_394[offsetof(MarisaObjectEntryView, word_394) == 0x394 ? 1 : -1];
typedef char CheckMarisaEntry_owner_398[offsetof(MarisaObjectEntryView, owner_398) == 0x398 ? 1 : -1];
typedef char CheckMarisaEntry_related_39c[offsetof(MarisaObjectEntryView, related_39c) == 0x39c ? 1 : -1];

int __cdecl selector_random_roll(int limit);
unsigned __cdecl mt19937_next_u32();
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
extern int g_match_identifier;

} // namespace th123

#endif
