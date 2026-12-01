#ifndef TH123_YOUMU_OBJECT_ACTION_ENTRY_HPP
#define TH123_YOUMU_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th123 {

class YoumuEntryMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct YoumuAuxiliaryView {
    unsigned char unknown_000[0xe8];
    float x_e8;
    float y_ec;
    unsigned char unknown_0f0[0x8];
    float scale_x_f8;
    float scale_y_fc;
    unsigned char unknown_100[0x4];
    signed char facing_104;
};

struct YoumuFighterView {
    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char unknown_0f4[0x5b0];
    signed char skill_level_6a4;
    unsigned char unknown_6a5[0x3];
    signed char skill_level_6a8;
};

class YoumuObjectEntryView {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int select_sequence(short sequence);
    virtual void slot10();
    virtual unsigned char next_sequence_block();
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
    void attach_owner(YoumuFighterView *owner);

    YoumuEntryMotionView motion_004;
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char unknown_0fc[0x8];
    signed char facing_104;
    unsigned char unknown_105[0x3];
    float field_108;
    float field_10c;
    unsigned char unknown_110[0xc];
    float scale_x_11c;
    float scale_y_120;
    float field_124;
    float field_128;
    float rotation_12c;
    unsigned char unknown_130[0xc];
    short action_id_13c;
    short sequence_id_13e;
    unsigned char unknown_140[0x14];
    YoumuAuxiliaryView *aux_154;
    unsigned char unknown_158[0x18];
    YoumuFighterView *target_170;
    unsigned char unknown_174[0x18];
    unsigned char byte_18c;
    unsigned char unknown_18d[0x7];
    unsigned char byte_194;
    unsigned char unknown_195[0x3];
    float field_198;
    unsigned char unknown_19c[0x5];
    unsigned char byte_1a1;
    short word_1a2;
    unsigned char unknown_1a4[0x1b8];
    float *params_35c;
    short word_360;
    unsigned char unknown_362[0x2];
    YoumuFighterView *owner_364;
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
    YoumuFighterView *owner_398;
};

typedef char CheckYoumuObj_aux_154[offsetof(YoumuObjectEntryView, aux_154) == 0x154 ? 1 : -1];
typedef char CheckYoumuObj_target_170[offsetof(YoumuObjectEntryView, target_170) == 0x170 ? 1 : -1];
typedef char CheckYoumuObj_byte_18c[offsetof(YoumuObjectEntryView, byte_18c) == 0x18c ? 1 : -1];
typedef char CheckYoumuObj_byte_194[offsetof(YoumuObjectEntryView, byte_194) == 0x194 ? 1 : -1];
typedef char CheckYoumuObj_field_198[offsetof(YoumuObjectEntryView, field_198) == 0x198 ? 1 : -1];
typedef char CheckYoumuObj_word_1a2[offsetof(YoumuObjectEntryView, word_1a2) == 0x1a2 ? 1 : -1];
typedef char CheckYoumuObj_params_35c[offsetof(YoumuObjectEntryView, params_35c) == 0x35c ? 1 : -1];
typedef char CheckYoumuObj_word_36c[offsetof(YoumuObjectEntryView, word_36c) == 0x36c ? 1 : -1];
typedef char CheckYoumuObj_field_378[offsetof(YoumuObjectEntryView, field_378) == 0x378 ? 1 : -1];
typedef char CheckYoumuObj_word_394[offsetof(YoumuObjectEntryView, word_394) == 0x394 ? 1 : -1];
typedef char CheckYoumuObj_owner_398[offsetof(YoumuObjectEntryView, owner_398) == 0x398 ? 1 : -1];

int __cdecl selector_random_roll(int limit);
unsigned int __cdecl mt19937_next_u32();
float __cdecl atan2_degrees(float y, float x);
float __cdecl sin_degrees(float angle);
float __cdecl cos_degrees(float angle);
extern int g_match_identifier;

} // namespace th123

#endif
