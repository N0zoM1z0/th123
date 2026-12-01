#ifndef TH123_YUKARI_OBJECT_ACTION_ENTRY_HPP
#define TH123_YUKARI_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th123 {

class YukariEntryMotionView {
public:
    void set_components(float angle, float magnitude);
    int random_range(int lower, int upper);

    unsigned char opaque_000[0xe8];
};

struct YukariAuxiliaryView {
    unsigned char unknown_000[0xe8];
    float x_e8;
    float y_ec;
    unsigned char unknown_0f0[0x8];
    float scale_x_f8;
    float scale_y_fc;
    unsigned char unknown_100[0x4];
    unsigned char facing_104;
};

class YukariObjectEntryView {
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
    virtual void *spawn_unparented(int action, float x, float y, unsigned char facing,
                                   int layer, const unsigned *words, int count);
    virtual void *spawn_parented(int action, float x, float y, unsigned char facing,
                                 int layer, const unsigned *words, int count);

    void continue_action_980();
    void continue_default_action();
    void replace_auxiliary(short resource);
    void attach_parent(YukariObjectEntryView *parent);
    float stage_height();

    YukariEntryMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char unknown_0fc[0x8];
    signed char facing_104;
    unsigned char unknown_105[0x3];
    float field_108;
    float field_10c;
    unsigned char color_b_110;
    unsigned char color_g_111;
    unsigned char unknown_112;
    unsigned char alpha_113;
    unsigned char unknown_114[0x8];
    float scale_x_11c;
    float scale_y_120;
    float field_124;
    float field_128;
    float rotation_12c;
    unsigned char unknown_130[0x4];
    unsigned char byte_134;
    unsigned char byte_135;
    unsigned char unknown_136[0x6];
    short action_id_13c;
    short sequence_id_13e;
    unsigned char unknown_140[0x14];
    YukariAuxiliaryView *aux_154;
    unsigned char unknown_158[0x34];
    unsigned char byte_18c;
    unsigned char unknown_18d[0x3];
    int int_190;
    char byte_194;
    unsigned char unknown_195[0x3];
    float field_198;
    unsigned char unknown_19c[0x6];
    short word_1a2;
    unsigned char unknown_1a4[0x1b8];
    float *params_35c;
    short word_360;
    unsigned char unknown_362[0x2];
    YukariObjectEntryView *owner_364;
    unsigned char unknown_368[0x4];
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
    YukariObjectEntryView *owner_398;
    YukariObjectEntryView *parent_39c;
    unsigned char unknown_3a0[0x309];
    signed char byte_6a9;
    unsigned char unknown_6aa[0x3];
    signed char byte_6ad;
};

typedef char CheckYukariObj_byte_18c[offsetof(YukariObjectEntryView, byte_18c) == 0x18c ? 1 : -1];
typedef char CheckYukariObj_int_190[offsetof(YukariObjectEntryView, int_190) == 0x190 ? 1 : -1];
typedef char CheckYukariObj_byte_194[offsetof(YukariObjectEntryView, byte_194) == 0x194 ? 1 : -1];
typedef char CheckYukariObj_field_198[offsetof(YukariObjectEntryView, field_198) == 0x198 ? 1 : -1];
typedef char CheckYukariObj_word_1a2[offsetof(YukariObjectEntryView, word_1a2) == 0x1a2 ? 1 : -1];
typedef char CheckYukariObj_params_35c[offsetof(YukariObjectEntryView, params_35c) == 0x35c ? 1 : -1];
typedef char CheckYukariObj_owner_364[offsetof(YukariObjectEntryView, owner_364) == 0x364 ? 1 : -1];
typedef char CheckYukariObj_word_36c[offsetof(YukariObjectEntryView, word_36c) == 0x36c ? 1 : -1];
typedef char CheckYukariObj_field_378[offsetof(YukariObjectEntryView, field_378) == 0x378 ? 1 : -1];
typedef char CheckYukariObj_word_394[offsetof(YukariObjectEntryView, word_394) == 0x394 ? 1 : -1];
typedef char CheckYukariObj_owner_398[offsetof(YukariObjectEntryView, owner_398) == 0x398 ? 1 : -1];
typedef char CheckYukariObj_parent_39c[offsetof(YukariObjectEntryView, parent_39c) == 0x39c ? 1 : -1];
typedef char CheckYukariObj_byte_6a9[offsetof(YukariObjectEntryView, byte_6a9) == 0x6a9 ? 1 : -1];
typedef char CheckYukariObj_byte_6ad[offsetof(YukariObjectEntryView, byte_6ad) == 0x6ad ? 1 : -1];

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);

} // namespace th123

#endif
