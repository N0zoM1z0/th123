#ifndef TH123_IKU_OBJECT_ACTION_ENTRY_HPP
#define TH123_IKU_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th123 {

class IkuEntryMotionView {
public:
    void set_components(float angle, float magnitude);
};

// Pointer-only primary-vtable view. Never construct or embed this receiver.
class IkuObjectEntryView {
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
    float stage_height();
    void setup_ribbon_arc(float a, float b, float c, float d, float e);
    void setup_hitbox_bounds(float a, float b, float c, float d);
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
    unsigned char unknown_114[0x8];
    float field_11c;
    float field_120;
    float field_124;
    float field_128;
    float field_12c;
    unsigned char unknown_130[0x4];
    unsigned char field_134;
    unsigned char unknown_135[0x7];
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
    float field_38c;
    float field_390;
    short field_394;
    short field_396;
    unsigned char *owner_398;
    void *parent_39c;
};

typedef char CheckIkuObjectEntryView_x_ec[offsetof(IkuObjectEntryView, x_ec) == 0xec ? 1 : -1];
typedef char CheckIkuObjectEntryView_facing_104[offsetof(IkuObjectEntryView, facing_104) == 0x104 ? 1 : -1];
typedef char CheckIkuObjectEntryView_alpha_113[offsetof(IkuObjectEntryView, alpha_113) == 0x113 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_11c[offsetof(IkuObjectEntryView, field_11c) == 0x11c ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_134[offsetof(IkuObjectEntryView, field_134) == 0x134 ? 1 : -1];
typedef char CheckIkuObjectEntryView_action_id_13c[offsetof(IkuObjectEntryView, action_id_13c) == 0x13c ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_18c[offsetof(IkuObjectEntryView, field_18c) == 0x18c ? 1 : -1];
typedef char CheckIkuObjectEntryView_phase_state_190[offsetof(IkuObjectEntryView, phase_state_190) == 0x190 ? 1 : -1];
typedef char CheckIkuObjectEntryView_phase_index_194[offsetof(IkuObjectEntryView, phase_index_194) == 0x194 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_198[offsetof(IkuObjectEntryView, field_198) == 0x198 ? 1 : -1];
typedef char CheckIkuObjectEntryView_word_1a2[offsetof(IkuObjectEntryView, word_1a2) == 0x1a2 ? 1 : -1];
typedef char CheckIkuObjectEntryView_parameters_35c[offsetof(IkuObjectEntryView, parameters_35c) == 0x35c ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_36c[offsetof(IkuObjectEntryView, field_36c) == 0x36c ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_378[offsetof(IkuObjectEntryView, field_378) == 0x378 ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_38c[offsetof(IkuObjectEntryView, field_38c) == 0x38c ? 1 : -1];
typedef char CheckIkuObjectEntryView_field_394[offsetof(IkuObjectEntryView, field_394) == 0x394 ? 1 : -1];
typedef char CheckIkuObjectEntryView_owner_398[offsetof(IkuObjectEntryView, owner_398) == 0x398 ? 1 : -1];
typedef char CheckIkuObjectEntryView_parent_39c[offsetof(IkuObjectEntryView, parent_39c) == 0x39c ? 1 : -1];

int __cdecl selector_random_roll(int limit);

} // namespace th123

#endif
