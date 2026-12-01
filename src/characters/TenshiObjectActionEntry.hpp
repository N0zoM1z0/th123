#ifndef TH123_TENSHI_OBJECT_ACTION_ENTRY_HPP
#define TH123_TENSHI_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th123 {

class TenshiEntryMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct TenshiAuxiliaryView {
    unsigned char unknown_000[0xe8];
    float x_e8;
    float y_ec;
    unsigned char unknown_0f0[0x8];
    float scale_x_f8;
    float scale_y_fc;
    unsigned char unknown_100[0x4];
    unsigned char facing_104;
};

class TenshiObjectEntryView {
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
    float stage_height();
    void dispatch_character_wave_handle(unsigned index);

    TenshiEntryMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char unknown_0fc[0x8];
    signed char facing_104;
    unsigned char unknown_105[0xc];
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
    unsigned char unknown_140[0x4];
    int int_144;
    unsigned char unknown_148[0xc];
    TenshiAuxiliaryView *aux_154;
    unsigned char unknown_158[0x2c];
    short word_184;
    unsigned char unknown_186[0x6];
    unsigned char byte_18c;
    unsigned char unknown_18d[0x7];
    char byte_194;
    unsigned char unknown_195[0x3];
    float field_198;
    unsigned char unknown_19c[0x6];
    short word_1a2;
    unsigned char unknown_1a4[0x1b4];
    unsigned char layer_358;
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
    TenshiObjectEntryView *owner_398;
    TenshiObjectEntryView *parent_39c;
    unsigned char unknown_3a0[0x305];
    signed char byte_6a5;
    unsigned char unknown_6a6[0x6];
    signed char byte_6ac;
    unsigned char unknown_6ad[0x267];
    float field_914;
};

typedef char CheckTenshiObj_byte_18c[offsetof(TenshiObjectEntryView, byte_18c) == 0x18c ? 1 : -1];
typedef char CheckTenshiObj_byte_194[offsetof(TenshiObjectEntryView, byte_194) == 0x194 ? 1 : -1];
typedef char CheckTenshiObj_field_198[offsetof(TenshiObjectEntryView, field_198) == 0x198 ? 1 : -1];
typedef char CheckTenshiObj_word_1a2[offsetof(TenshiObjectEntryView, word_1a2) == 0x1a2 ? 1 : -1];
typedef char CheckTenshiObj_layer_358[offsetof(TenshiObjectEntryView, layer_358) == 0x358 ? 1 : -1];
typedef char CheckTenshiObj_params_35c[offsetof(TenshiObjectEntryView, params_35c) == 0x35c ? 1 : -1];
typedef char CheckTenshiObj_word_36c[offsetof(TenshiObjectEntryView, word_36c) == 0x36c ? 1 : -1];
typedef char CheckTenshiObj_field_378[offsetof(TenshiObjectEntryView, field_378) == 0x378 ? 1 : -1];
typedef char CheckTenshiObj_word_394[offsetof(TenshiObjectEntryView, word_394) == 0x394 ? 1 : -1];
typedef char CheckTenshiObj_owner_398[offsetof(TenshiObjectEntryView, owner_398) == 0x398 ? 1 : -1];
typedef char CheckTenshiObj_parent_39c[offsetof(TenshiObjectEntryView, parent_39c) == 0x39c ? 1 : -1];
typedef char CheckTenshiObj_byte_6ac[offsetof(TenshiObjectEntryView, byte_6ac) == 0x6ac ? 1 : -1];
typedef char CheckTenshiObj_field_914[offsetof(TenshiObjectEntryView, field_914) == 0x914 ? 1 : -1];

int __cdecl selector_random_roll(int limit);
extern int g_event_effect_id;
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);

} // namespace th123

#endif
