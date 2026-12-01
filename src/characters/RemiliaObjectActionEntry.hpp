#ifndef TH123_REMILIA_OBJECT_ACTION_ENTRY_HPP
#define TH123_REMILIA_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th123 {

class RemiliaEntryMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

struct RemiliaAuxiliaryView {
    unsigned char unknown_000[0xe8];
    float x_e8;
    float y_ec;
    unsigned char unknown_0f0[0x8];
    float scale_x_f8;
    float scale_y_fc;
    unsigned char unknown_100[0x4];
    signed char facing_104;
};

struct RemiliaOwnerSkillView {
    unsigned char unknown_000[0x6af];
    signed char skill_level_6af;
};

// Pointer-only primary-vtable view. Never construct or embed this receiver.
class RemiliaObjectEntryView {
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
    virtual void slot44();
    virtual void *spawn_parented(int action, float x, float y, signed char facing,
                                 int layer, const unsigned *words, int count);

    void continue_action_980();
    void continue_default_action();
    void replace_secondary(int key, float half_width, int subdivisions,
                           int bands, int blend);
    void replace_auxiliary(short resource);

    RemiliaEntryMotionView motion_004;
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
    unsigned char unknown_140[0x14];
    RemiliaAuxiliaryView *aux_154;
    unsigned char unknown_158[0x34];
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
    RemiliaOwnerSkillView *owner_398;
};

typedef char CheckRemiliaAux_x_e8[offsetof(RemiliaAuxiliaryView, x_e8) == 0xe8 ? 1 : -1];
typedef char CheckRemiliaAux_scale_x_f8[offsetof(RemiliaAuxiliaryView, scale_x_f8) == 0xf8 ? 1 : -1];
typedef char CheckRemiliaAux_facing_104[offsetof(RemiliaAuxiliaryView, facing_104) == 0x104 ? 1 : -1];
typedef char CheckRemiliaObj_motion_004[offsetof(RemiliaObjectEntryView, motion_004) == 0x004 ? 1 : -1];
typedef char CheckRemiliaObj_x_ec[offsetof(RemiliaObjectEntryView, x_ec) == 0x0ec ? 1 : -1];
typedef char CheckRemiliaObj_facing_104[offsetof(RemiliaObjectEntryView, facing_104) == 0x104 ? 1 : -1];
typedef char CheckRemiliaObj_field_108[offsetof(RemiliaObjectEntryView, field_108) == 0x108 ? 1 : -1];
typedef char CheckRemiliaObj_alpha_113[offsetof(RemiliaObjectEntryView, alpha_113) == 0x113 ? 1 : -1];
typedef char CheckRemiliaObj_scale_x_11c[offsetof(RemiliaObjectEntryView, scale_x_11c) == 0x11c ? 1 : -1];
typedef char CheckRemiliaObj_action_id_13c[offsetof(RemiliaObjectEntryView, action_id_13c) == 0x13c ? 1 : -1];
typedef char CheckRemiliaObj_aux_154[offsetof(RemiliaObjectEntryView, aux_154) == 0x154 ? 1 : -1];
typedef char CheckRemiliaObj_byte_18c[offsetof(RemiliaObjectEntryView, byte_18c) == 0x18c ? 1 : -1];
typedef char CheckRemiliaObj_byte_194[offsetof(RemiliaObjectEntryView, byte_194) == 0x194 ? 1 : -1];
typedef char CheckRemiliaObj_field_198[offsetof(RemiliaObjectEntryView, field_198) == 0x198 ? 1 : -1];
typedef char CheckRemiliaObj_word_1a2[offsetof(RemiliaObjectEntryView, word_1a2) == 0x1a2 ? 1 : -1];
typedef char CheckRemiliaObj_params_35c[offsetof(RemiliaObjectEntryView, params_35c) == 0x35c ? 1 : -1];
typedef char CheckRemiliaObj_word_36c[offsetof(RemiliaObjectEntryView, word_36c) == 0x36c ? 1 : -1];
typedef char CheckRemiliaObj_field_378[offsetof(RemiliaObjectEntryView, field_378) == 0x378 ? 1 : -1];
typedef char CheckRemiliaObj_word_394[offsetof(RemiliaObjectEntryView, word_394) == 0x394 ? 1 : -1];
typedef char CheckRemiliaObj_owner_398[offsetof(RemiliaObjectEntryView, owner_398) == 0x398 ? 1 : -1];

int __cdecl selector_random_roll(int limit);

} // namespace th123

#endif
