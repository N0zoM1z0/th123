#ifndef TH123_SAKUYA_OBJECT_ACTION_ENTRY_HPP
#define TH123_SAKUYA_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th123 {

class SakuyaEntryMotionView {
public:
    void set_components(float angle, float magnitude);
};

struct SakuyaOpponentView {
    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
};

struct SakuyaOwnerView {
    unsigned char unknown_000[0x168];
    SakuyaOpponentView *opponent_168;
    unsigned char unknown_16c[0x53c];
    signed char skill_6a8;
    signed char skill_6a9;

    void dispatch_character_wave_handle(unsigned int handle);
};

// Pointer-only primary-vtable view. Never construct or embed this receiver.
class SakuyaObjectEntryView {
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
                                   char layer, const unsigned *words, int count);
    virtual void *spawn_parented(int action, float x, float y, unsigned char facing,
                                 char layer, const unsigned *words, int count);

    void continue_action_980();
    void continue_default_action();
    void replace_secondary(int key, float half_width, int subdivisions, int bands, int blend);
    void attach_parent_link(void *parent);

    unsigned char unknown_004[0xe8];
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char unknown_0fc[0x8];
    unsigned char facing_104;
    unsigned char unknown_105[0xe];
    unsigned char alpha_113;
    int field_114;
    unsigned char unknown_118[0x4];
    float field_11c;
    float field_120;
    float field_124;
    float field_128;
    float field_12c;
    unsigned char unknown_130[0xc];
    short action_id_13c;
    short sequence_id_13e;
    unsigned char unknown_140[0x4c];
    unsigned char field_18c;
    unsigned char unknown_18d[0x3];
    int phase_state_190;
    char phase_index_194;
    unsigned char unknown_195[0x3];
    float field_198;
    unsigned char unknown_19c[0x6];
    short word_1a2;
    unsigned char unknown_1a4[0x1b8];
    float *parameters_35c;
    short field_360;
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
    SakuyaOwnerView *owner_398;
    void *parent_39c;
};

typedef char CheckSakuyaOwner_opp[offsetof(SakuyaOwnerView, opponent_168) == 0x168 ? 1 : -1];
typedef char CheckSakuyaOwner_skill[offsetof(SakuyaOwnerView, skill_6a9) == 0x6a9 ? 1 : -1];
typedef char CheckSakuyaObject_x_ec[offsetof(SakuyaObjectEntryView, x_ec) == 0xec ? 1 : -1];
typedef char CheckSakuyaObject_facing_104[offsetof(SakuyaObjectEntryView, facing_104) == 0x104 ? 1 : -1];
typedef char CheckSakuyaObject_alpha_113[offsetof(SakuyaObjectEntryView, alpha_113) == 0x113 ? 1 : -1];
typedef char CheckSakuyaObject_field_114[offsetof(SakuyaObjectEntryView, field_114) == 0x114 ? 1 : -1];
typedef char CheckSakuyaObject_field_11c[offsetof(SakuyaObjectEntryView, field_11c) == 0x11c ? 1 : -1];
typedef char CheckSakuyaObject_action_id_13c[offsetof(SakuyaObjectEntryView, action_id_13c) == 0x13c ? 1 : -1];
typedef char CheckSakuyaObject_field_18c[offsetof(SakuyaObjectEntryView, field_18c) == 0x18c ? 1 : -1];
typedef char CheckSakuyaObject_phase_index_194[offsetof(SakuyaObjectEntryView, phase_index_194) == 0x194 ? 1 : -1];
typedef char CheckSakuyaObject_field_198[offsetof(SakuyaObjectEntryView, field_198) == 0x198 ? 1 : -1];
typedef char CheckSakuyaObject_word_1a2[offsetof(SakuyaObjectEntryView, word_1a2) == 0x1a2 ? 1 : -1];
typedef char CheckSakuyaObject_parameters_35c[offsetof(SakuyaObjectEntryView, parameters_35c) == 0x35c ? 1 : -1];
typedef char CheckSakuyaObject_field_36c[offsetof(SakuyaObjectEntryView, field_36c) == 0x36c ? 1 : -1];
typedef char CheckSakuyaObject_field_378[offsetof(SakuyaObjectEntryView, field_378) == 0x378 ? 1 : -1];
typedef char CheckSakuyaObject_field_394[offsetof(SakuyaObjectEntryView, field_394) == 0x394 ? 1 : -1];
typedef char CheckSakuyaObject_owner_398[offsetof(SakuyaObjectEntryView, owner_398) == 0x398 ? 1 : -1];

int __cdecl selector_random_roll(int limit);
float __cdecl atan2_degrees(float y, float x);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);

} // namespace th123

#endif
