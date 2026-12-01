#ifndef TH123_KOMACHI_OBJECT_ACTION_ENTRY_HPP
#define TH123_KOMACHI_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th123 {

struct KomachiEntryMotionView {
    unsigned char base_000;
    void set_components(float angle, float magnitude);
};

struct KomachiOwnerSkillView {
    unsigned char unknown_000[0x6af];
    signed char skill_level_6af;
};

class KomachiObjectEntryView {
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
    void replace_secondary(int key, float half_width, int subdivisions, int bands, int blend);
    float stage_height();

    KomachiEntryMotionView motion_004;
    unsigned char pad_005[0xe7];
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char pad_0fc[0x8];
    unsigned char facing_104;
    unsigned char pad_105[0xe];
    unsigned char alpha_113;
    unsigned char pad_114[0x8];
    float scale_x_11c;
    float scale_y_120;
    float field_124;
    float field_128;
    float rotation_12c;
    unsigned char pad_130[0xc];
    short action_id_13c;
    short sequence_id_13e;
    unsigned char pad_140[0x4];
    int time_counter_144;
    unsigned char pad_148[0x44];
    unsigned char byte_18c;
    unsigned char pad_18d[0x7];
    unsigned char byte_194;
    unsigned char pad_195[0x3];
    float field_198;
    unsigned char pad_19c[0x6];
    short word_1a2;
    unsigned char pad_1a4[0x1b8];
    float *params_35c;
    unsigned char pad_360[0xc];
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
    KomachiOwnerSkillView *owner_398;
};

typedef char CheckKomachiEntry_x_ec[offsetof(KomachiObjectEntryView, x_ec) == 0xec ? 1 : -1];
typedef char CheckKomachiEntry_facing_104[offsetof(KomachiObjectEntryView, facing_104) == 0x104 ? 1 : -1];
typedef char CheckKomachiEntry_alpha_113[offsetof(KomachiObjectEntryView, alpha_113) == 0x113 ? 1 : -1];
typedef char CheckKomachiEntry_rotation_12c[offsetof(KomachiObjectEntryView, rotation_12c) == 0x12c ? 1 : -1];
typedef char CheckKomachiEntry_action_id_13c[offsetof(KomachiObjectEntryView, action_id_13c) == 0x13c ? 1 : -1];
typedef char CheckKomachiEntry_time_counter_144[offsetof(KomachiObjectEntryView, time_counter_144) == 0x144 ? 1 : -1];
typedef char CheckKomachiEntry_byte_18c[offsetof(KomachiObjectEntryView, byte_18c) == 0x18c ? 1 : -1];
typedef char CheckKomachiEntry_byte_194[offsetof(KomachiObjectEntryView, byte_194) == 0x194 ? 1 : -1];
typedef char CheckKomachiEntry_field_198[offsetof(KomachiObjectEntryView, field_198) == 0x198 ? 1 : -1];
typedef char CheckKomachiEntry_word_1a2[offsetof(KomachiObjectEntryView, word_1a2) == 0x1a2 ? 1 : -1];
typedef char CheckKomachiEntry_params_35c[offsetof(KomachiObjectEntryView, params_35c) == 0x35c ? 1 : -1];
typedef char CheckKomachiEntry_word_36c[offsetof(KomachiObjectEntryView, word_36c) == 0x36c ? 1 : -1];
typedef char CheckKomachiEntry_field_378[offsetof(KomachiObjectEntryView, field_378) == 0x378 ? 1 : -1];
typedef char CheckKomachiEntry_word_394[offsetof(KomachiObjectEntryView, word_394) == 0x394 ? 1 : -1];
typedef char CheckKomachiEntry_owner_398[offsetof(KomachiObjectEntryView, owner_398) == 0x398 ? 1 : -1];

int __cdecl selector_random_roll(int limit);
unsigned __cdecl mt19937_next_u32();
extern int g_match_identifier;

} // namespace th123

#endif
