#ifndef TH123_AYA_OBJECT_ACTION_ENTRY_HPP
#define TH123_AYA_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th123 {

class AyaEntryMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct AyaFighterView {
    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x5b7];
    signed char skill_level_6ab;
};

class AyaObjectEntryView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void select_sequence(short sequence);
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
    void replace_secondary(int key, float half_width, int subdivisions,
                           int bands, int blend);

    AyaEntryMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char unknown_0fc[0x8];
    signed char facing_104;
    unsigned char unknown_105[0x0e];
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
    AyaFighterView *target_170;
    unsigned char unknown_174[0x18];
    unsigned char byte_18c;
    unsigned char unknown_18d[0x7];
    unsigned char byte_194;
    unsigned char unknown_195[0x3];
    float field_198;
    unsigned char unknown_19c[0x6];
    short word_1a2;
    unsigned char unknown_1a4[0x1b8];
    float *params_35c;
    short word_360;
    unsigned char unknown_362[0x2];
    AyaFighterView *owner_364;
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
    AyaFighterView *owner_398;
};

typedef char CheckAyaFighter_x_ec[offsetof(AyaFighterView, x_ec) == 0xec ? 1 : -1];
typedef char CheckAyaFighter_skill_6ab[offsetof(AyaFighterView, skill_level_6ab) == 0x6ab ? 1 : -1];
typedef char CheckAyaObj_target_170[offsetof(AyaObjectEntryView, target_170) == 0x170 ? 1 : -1];
typedef char CheckAyaObj_byte_18c[offsetof(AyaObjectEntryView, byte_18c) == 0x18c ? 1 : -1];
typedef char CheckAyaObj_byte_194[offsetof(AyaObjectEntryView, byte_194) == 0x194 ? 1 : -1];
typedef char CheckAyaObj_field_198[offsetof(AyaObjectEntryView, field_198) == 0x198 ? 1 : -1];
typedef char CheckAyaObj_word_1a2[offsetof(AyaObjectEntryView, word_1a2) == 0x1a2 ? 1 : -1];
typedef char CheckAyaObj_params_35c[offsetof(AyaObjectEntryView, params_35c) == 0x35c ? 1 : -1];
typedef char CheckAyaObj_owner_364[offsetof(AyaObjectEntryView, owner_364) == 0x364 ? 1 : -1];
typedef char CheckAyaObj_word_36c[offsetof(AyaObjectEntryView, word_36c) == 0x36c ? 1 : -1];
typedef char CheckAyaObj_field_378[offsetof(AyaObjectEntryView, field_378) == 0x378 ? 1 : -1];
typedef char CheckAyaObj_word_394[offsetof(AyaObjectEntryView, word_394) == 0x394 ? 1 : -1];

int __cdecl selector_random_roll(int limit);
unsigned int __cdecl mt19937_next_u32();
float __cdecl atan2_degrees(float y, float x);

} // namespace th123

#endif
