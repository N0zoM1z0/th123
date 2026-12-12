#include "characters/FighterInputPolicy.hpp"
#include "battle/CommonFighterActionInitialization.hpp"
#include "battle/CollisionPhaseRuntime.hpp"
#include "battle/SpellRuntime.hpp"
#include "battle/Collision.hpp"
#include <stddef.h>

namespace th123 {

struct SkillCardFields {
    unsigned char reserved_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char reserved_0f4[0x10];
    unsigned char facing_104;
    unsigned char reserved_105[0x5e8-0x105];
    FighterSequenceController sequence_5e8;
    unsigned char reserved_5fc[0x6c4-0x5fc];
    signed char levels_6c4[32];
};
typedef char SkillCardSequenceOffset[offsetof(SkillCardFields, sequence_5e8)==0x5e8?1:-1];
typedef char SkillCardLevelsOffset[offsetof(SkillCardFields, levels_6c4)==0x6c4?1:-1];

void FighterInputPolicyView::consume_skill_card()
{
    SkillCardFields *fields = reinterpret_cast<SkillCardFields *>(this);
    FighterSequenceController *sequence = &fields->sequence_5e8;

    switch (sequence->entry_at_checked(0)->record_id_00) {
    case 100:
        ++fields->levels_6c4[0];
        if (fields->levels_6c4[0] == 0)
            fields->levels_6c4[0] = 1;
        if (fields->levels_6c4[0] >= 5)
            fields->levels_6c4[0] = 4;
        fields->levels_6c4[4] = -1;
        fields->levels_6c4[8] = -1;
        fields->levels_6c4[12] = -1;
        break;
    case 101:
        ++fields->levels_6c4[1];
        if (fields->levels_6c4[1] == 0)
            fields->levels_6c4[1] = 1;
        if (fields->levels_6c4[1] >= 5)
            fields->levels_6c4[1] = 4;
        fields->levels_6c4[5] = -1;
        fields->levels_6c4[9] = -1;
        fields->levels_6c4[13] = -1;
        break;
    case 102:
        ++fields->levels_6c4[2];
        if (fields->levels_6c4[2] == 0)
            fields->levels_6c4[2] = 1;
        if (fields->levels_6c4[2] >= 5)
            fields->levels_6c4[2] = 4;
        fields->levels_6c4[6] = -1;
        fields->levels_6c4[10] = -1;
        fields->levels_6c4[14] = -1;
        break;
    case 103:
        ++fields->levels_6c4[3];
        if (fields->levels_6c4[3] == 0)
            fields->levels_6c4[3] = 1;
        if (fields->levels_6c4[3] >= 5)
            fields->levels_6c4[3] = 4;
        fields->levels_6c4[7] = -1;
        fields->levels_6c4[11] = -1;
        fields->levels_6c4[15] = -1;
        break;
    case 104:
        ++fields->levels_6c4[4];
        if (fields->levels_6c4[4] == 0)
            fields->levels_6c4[4] = 1;
        if (fields->levels_6c4[4] >= 5)
            fields->levels_6c4[4] = 4;
        fields->levels_6c4[0] = -1;
        fields->levels_6c4[8] = -1;
        fields->levels_6c4[12] = -1;
        break;
    case 105:
        ++fields->levels_6c4[5];
        if (fields->levels_6c4[5] == 0)
            fields->levels_6c4[5] = 1;
        if (fields->levels_6c4[5] >= 5)
            fields->levels_6c4[5] = 4;
        fields->levels_6c4[1] = -1;
        fields->levels_6c4[9] = -1;
        fields->levels_6c4[13] = -1;
        break;
    case 106:
        ++fields->levels_6c4[6];
        if (fields->levels_6c4[6] == 0)
            fields->levels_6c4[6] = 1;
        if (fields->levels_6c4[6] >= 5)
            fields->levels_6c4[6] = 4;
        fields->levels_6c4[2] = -1;
        fields->levels_6c4[10] = -1;
        fields->levels_6c4[14] = -1;
        break;
    case 107:
        ++fields->levels_6c4[7];
        if (fields->levels_6c4[7] == 0)
            fields->levels_6c4[7] = 1;
        if (fields->levels_6c4[7] >= 5)
            fields->levels_6c4[7] = 4;
        fields->levels_6c4[3] = -1;
        fields->levels_6c4[11] = -1;
        fields->levels_6c4[15] = -1;
        break;
    case 108:
        ++fields->levels_6c4[8];
        if (fields->levels_6c4[8] == 0)
            fields->levels_6c4[8] = 1;
        if (fields->levels_6c4[8] >= 5)
            fields->levels_6c4[8] = 4;
        fields->levels_6c4[0] = -1;
        fields->levels_6c4[4] = -1;
        fields->levels_6c4[12] = -1;
        break;
    case 109:
        ++fields->levels_6c4[9];
        if (fields->levels_6c4[9] == 0)
            fields->levels_6c4[9] = 1;
        if (fields->levels_6c4[9] >= 5)
            fields->levels_6c4[9] = 4;
        fields->levels_6c4[1] = -1;
        fields->levels_6c4[5] = -1;
        fields->levels_6c4[13] = -1;
        break;
    case 110:
        ++fields->levels_6c4[10];
        if (fields->levels_6c4[10] == 0)
            fields->levels_6c4[10] = 1;
        if (fields->levels_6c4[10] >= 5)
            fields->levels_6c4[10] = 4;
        fields->levels_6c4[2] = -1;
        fields->levels_6c4[6] = -1;
        fields->levels_6c4[14] = -1;
        break;
    case 111:
        ++fields->levels_6c4[11];
        if (fields->levels_6c4[11] == 0)
            fields->levels_6c4[11] = 1;
        if (fields->levels_6c4[11] >= 5)
            fields->levels_6c4[11] = 4;
        fields->levels_6c4[3] = -1;
        fields->levels_6c4[7] = -1;
        fields->levels_6c4[15] = -1;
        break;
    case 112:
        ++fields->levels_6c4[12];
        if (fields->levels_6c4[12] == 0)
            fields->levels_6c4[12] = 1;
        if (fields->levels_6c4[12] >= 5)
            fields->levels_6c4[12] = 4;
        fields->levels_6c4[0] = -1;
        fields->levels_6c4[4] = -1;
        fields->levels_6c4[8] = -1;
        break;
    case 113:
        ++fields->levels_6c4[13];
        if (fields->levels_6c4[13] == 0)
            fields->levels_6c4[13] = 1;
        if (fields->levels_6c4[13] >= 5)
            fields->levels_6c4[13] = 4;
        fields->levels_6c4[1] = -1;
        fields->levels_6c4[5] = -1;
        fields->levels_6c4[9] = -1;
        break;
    case 114:
        ++fields->levels_6c4[14];
        if (fields->levels_6c4[14] == 0)
            fields->levels_6c4[14] = 1;
        if (fields->levels_6c4[14] >= 5)
            fields->levels_6c4[14] = 4;
        fields->levels_6c4[2] = -1;
        fields->levels_6c4[6] = -1;
        fields->levels_6c4[10] = -1;
        break;
    case 115:
        ++fields->levels_6c4[15];
        if (fields->levels_6c4[15] == 0)
            fields->levels_6c4[15] = 1;
        if (fields->levels_6c4[15] >= 5)
            fields->levels_6c4[15] = 4;
        fields->levels_6c4[3] = -1;
        fields->levels_6c4[7] = -1;
        fields->levels_6c4[11] = -1;
        break;
    }
    CommonActionEntryView *action = reinterpret_cast<CommonActionEntryView *>(this);
    action->emit_effect(71, fields->x_ec, static_cast<float>(fields->y_f0 + 100.0), fields->facing_104, 1);
    action->emit_effect(static_cast<short>(fields->levels_6c4[sequence->entry_at_checked(0)->record_id_00-100]+130), fields->x_ec, fields->y_f0, 1, 1);
    call_469c70(0,0,60);
    action->call_483d60();
    reinterpret_cast<collision_phase::PhaseFighter *>(this)->refresh_scalar_modifiers();
}
void FighterInputPolicyView::consume_skill_card_5()
{
    SkillCardFields *fields = reinterpret_cast<SkillCardFields *>(this);
    FighterSequenceController *sequence = &fields->sequence_5e8;

    switch (sequence->entry_at_checked(0)->record_id_00) {
    case 100:
        ++fields->levels_6c4[0];
        if (fields->levels_6c4[0] == 0)
            fields->levels_6c4[0] = 1;
        if (fields->levels_6c4[0] >= 5)
            fields->levels_6c4[0] = 4;
        fields->levels_6c4[5] = -1;
        fields->levels_6c4[10] = -1;
        break;
    case 101:
        ++fields->levels_6c4[1];
        if (fields->levels_6c4[1] == 0)
            fields->levels_6c4[1] = 1;
        if (fields->levels_6c4[1] >= 5)
            fields->levels_6c4[1] = 4;
        fields->levels_6c4[6] = -1;
        fields->levels_6c4[11] = -1;
        break;
    case 102:
        ++fields->levels_6c4[2];
        if (fields->levels_6c4[2] == 0)
            fields->levels_6c4[2] = 1;
        if (fields->levels_6c4[2] >= 5)
            fields->levels_6c4[2] = 4;
        fields->levels_6c4[7] = -1;
        fields->levels_6c4[12] = -1;
        break;
    case 103:
        ++fields->levels_6c4[3];
        if (fields->levels_6c4[3] == 0)
            fields->levels_6c4[3] = 1;
        if (fields->levels_6c4[3] >= 5)
            fields->levels_6c4[3] = 4;
        fields->levels_6c4[8] = -1;
        fields->levels_6c4[13] = -1;
        break;
    case 104:
        ++fields->levels_6c4[4];
        if (fields->levels_6c4[4] == 0)
            fields->levels_6c4[4] = 1;
        if (fields->levels_6c4[4] >= 5)
            fields->levels_6c4[4] = 4;
        fields->levels_6c4[9] = -1;
        fields->levels_6c4[14] = -1;
        break;
    case 105:
        ++fields->levels_6c4[5];
        if (fields->levels_6c4[5] == 0)
            fields->levels_6c4[5] = 1;
        if (fields->levels_6c4[5] >= 5)
            fields->levels_6c4[5] = 4;
        fields->levels_6c4[0] = -1;
        fields->levels_6c4[10] = -1;
        break;
    case 106:
        ++fields->levels_6c4[6];
        if (fields->levels_6c4[6] == 0)
            fields->levels_6c4[6] = 1;
        if (fields->levels_6c4[6] >= 5)
            fields->levels_6c4[6] = 4;
        fields->levels_6c4[1] = -1;
        fields->levels_6c4[11] = -1;
        break;
    case 107:
        ++fields->levels_6c4[7];
        if (fields->levels_6c4[7] == 0)
            fields->levels_6c4[7] = 1;
        if (fields->levels_6c4[7] >= 5)
            fields->levels_6c4[7] = 4;
        fields->levels_6c4[2] = -1;
        fields->levels_6c4[12] = -1;
        break;
    case 108:
        ++fields->levels_6c4[8];
        if (fields->levels_6c4[8] == 0)
            fields->levels_6c4[8] = 1;
        if (fields->levels_6c4[8] >= 5)
            fields->levels_6c4[8] = 4;
        fields->levels_6c4[3] = -1;
        fields->levels_6c4[13] = -1;
        break;
    case 109:
        ++fields->levels_6c4[9];
        if (fields->levels_6c4[9] == 0)
            fields->levels_6c4[9] = 1;
        if (fields->levels_6c4[9] >= 5)
            fields->levels_6c4[9] = 4;
        fields->levels_6c4[4] = -1;
        fields->levels_6c4[14] = -1;
        break;
    case 110:
        ++fields->levels_6c4[10];
        if (fields->levels_6c4[10] == 0)
            fields->levels_6c4[10] = 1;
        if (fields->levels_6c4[10] >= 5)
            fields->levels_6c4[10] = 4;
        fields->levels_6c4[0] = -1;
        fields->levels_6c4[5] = -1;
        break;
    case 111:
        ++fields->levels_6c4[11];
        if (fields->levels_6c4[11] == 0)
            fields->levels_6c4[11] = 1;
        if (fields->levels_6c4[11] >= 5)
            fields->levels_6c4[11] = 4;
        fields->levels_6c4[1] = -1;
        fields->levels_6c4[6] = -1;
        break;
    case 112:
        ++fields->levels_6c4[12];
        if (fields->levels_6c4[12] == 0)
            fields->levels_6c4[12] = 1;
        if (fields->levels_6c4[12] >= 5)
            fields->levels_6c4[12] = 4;
        fields->levels_6c4[2] = -1;
        fields->levels_6c4[7] = -1;
        break;
    case 113:
        ++fields->levels_6c4[13];
        if (fields->levels_6c4[13] == 0)
            fields->levels_6c4[13] = 1;
        if (fields->levels_6c4[13] >= 5)
            fields->levels_6c4[13] = 4;
        fields->levels_6c4[3] = -1;
        fields->levels_6c4[8] = -1;
        break;
    case 114:
        ++fields->levels_6c4[14];
        if (fields->levels_6c4[14] == 0)
            fields->levels_6c4[14] = 1;
        if (fields->levels_6c4[14] >= 5)
            fields->levels_6c4[14] = 4;
        fields->levels_6c4[4] = -1;
        fields->levels_6c4[9] = -1;
        break;
    }
    CommonActionEntryView *action = reinterpret_cast<CommonActionEntryView *>(this);
    action->emit_effect(71, fields->x_ec, static_cast<float>(fields->y_f0 + 100.0), fields->facing_104, 1);
    action->emit_effect(static_cast<short>(fields->levels_6c4[sequence->entry_at_checked(0)->record_id_00-100]+130), fields->x_ec, fields->y_f0, 1, 1);
    call_469c70(0,0,60);
    action->call_483d60();
    reinterpret_cast<collision_phase::PhaseFighter *>(this)->refresh_scalar_modifiers();
}

} // namespace th123
