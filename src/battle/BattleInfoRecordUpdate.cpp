#include "battle/Collision.hpp"
#include "battle/SpellRuntime.hpp"
#include "battle/InfoManagerResources.hpp"
#include "ui/UiPrimitives.hpp"
#include <deque>

namespace th123 {

// Pointer-only views of the native TH123 fighter and HUD effect.
struct HudEffectReference {
    unsigned char unknown_000[0x158];
    int reference_count_158;
};

static inline void release_effect(void *&effect)
{
    if (effect != 0) {
        --static_cast<HudEffectReference *>(effect)->reference_count_158;
        effect = 0;
    }
}

struct HudFighterView {
    unsigned char unknown_000[0x184];
    short health_184;
    short max_health_186;
    unsigned char unknown_188[0x350 - 0x188];
    signed char player_index_350;
    unsigned char unknown_351[0x498 - 0x351];
    short lower_health_498;
    unsigned char unknown_49a[4];
    short spirit_49e;
    short spirit_limit_4a0;
    unsigned char unknown_4a2[0x52c - 0x4a2];
    int state_52c;
    unsigned char unknown_530[0x570 - 0x530];
    unsigned char disabled_570;
    unsigned char unknown_571[2];
    signed char terminal_delay_573;
    unsigned char unknown_574[0x5c0 - 0x574];
    int deck_count_5c0;
    unsigned char unknown_5c4[0x5e6 - 0x5c4];
    signed char sequence_state_5e6;
    unsigned char unknown_5e7;
    std::deque<FighterSequenceSlot> sequence_5e8;
};
typedef char HudFighterView_sequence_offset[offsetof(HudFighterView, sequence_5e8) == 0x5e8 ? 1 : -1];

#define HUD_FIGHTER (reinterpret_cast<HudFighterView *>(fighter_18))
void BattleInfoRecordF8::update_runtime_46ff30()
{
    HudFighterView *fighter = HUD_FIGHTER;
    const signed char direction = fighter->player_index_350 == 0 ? 1 : -1;

    const int upper_target = fighter->health_184;
    if (gauge_0c < upper_target) {
        int value = gauge_0c + fighter->max_health_186 / 120;
        if (value >= upper_target)
            value = upper_target;
        gauge_0c = value;
    } else {
        gauge_0c = upper_target;
    }

    const int lower_target = fighter->lower_health_498;
    if (gauge_10 > lower_target) {
        gauge_10 = gauge_10 - fighter->max_health_186 / 120 > lower_target
            ? gauge_10 - fighter->max_health_186 / 120 : lower_target;
    } else {
        gauge_10 = lower_target;
    }

    if (fighter->terminal_delay_573 > 0)
        tail_ec->enabled = true;
    else if (tail_ec != 0)
        tail_ec->enabled = false;

    if (HUD_FIGHTER->terminal_delay_573 > 1)
        tail_f0->enabled = true;
    else if (tail_f0 != 0)
        tail_f0->enabled = false;

    if (HUD_FIGHTER->terminal_delay_573 > 2)
        tail_f4->enabled = true;
    else if (tail_f4 != 0)
        tail_f4->enabled = false;

#define UPDATE_GAUGE_ROW(I, UPPER, LOWER)                                    \
    group_24[I]->enabled = HUD_FIGHTER->spirit_49e < (UPPER);                \
    group_4c[I]->enabled = !group_24[I]->enabled;                            \
    group_60[I]->enabled = HUD_FIGHTER->spirit_limit_4a0 > (LOWER);                \
    group_74[I]->enabled = !group_60[I]->enabled;                            \
    group_38[I]->enabled = HUD_FIGHTER->spirit_limit_4a0 == (LOWER)

    UPDATE_GAUGE_ROW(0, 200, 0);
    UPDATE_GAUGE_ROW(1, 400, 200);
    UPDATE_GAUGE_ROW(2, 600, 400);
    UPDATE_GAUGE_ROW(3, 800, 600);
    UPDATE_GAUGE_ROW(4, 1000, 800);
#undef UPDATE_GAUGE_ROW

    HudFighterView *status_fighter = HUD_FIGHTER;
    const int state_index = status_fighter->sequence_state_5e6;
    const int total = state_index +
        status_fighter->deck_count_5c0;

    if (status_fighter->disabled_570 != 0) {
#define RESET_ACTIVE_ROW(I)                                                  \
        group_9c[I]->enabled = true;                                         \
        group_b0[I]->enabled = true;                                         \
        group_c4[I]->enabled = false;                                        \
        release_effect(owned_effect_d8[I])
        RESET_ACTIVE_ROW(0);
        RESET_ACTIVE_ROW(1);
        RESET_ACTIVE_ROW(2);
        RESET_ACTIVE_ROW(3);
        RESET_ACTIVE_ROW(4);
#undef RESET_ACTIVE_ROW
        return;
    }

#define UPDATE_CURRENT_ROW(I)                                                \
    group_88[I]->enabled = HUD_FIGHTER->sequence_state_5e6 == (I) && total > (I)
    group_88[0]->enabled = state_index == 0 && total > 0;
    UPDATE_CURRENT_ROW(1);
    UPDATE_CURRENT_ROW(2);
    UPDATE_CURRENT_ROW(3);
    UPDATE_CURRENT_ROW(4);
#undef UPDATE_CURRENT_ROW

    int visible_count = 0;
    HudFighterView *const sequence_fighter = HUD_FIGHTER;
    if (sequence_fighter->sequence_state_5e6 != 0) {
        const std::deque<FighterSequenceSlot> &sequence = sequence_fighter->sequence_5e8;
        // Indexed iterator access retains the native offset-range validation.
        visible_count = (sequence.begin() + 0)->field_02;
        if (HUD_FIGHTER->state_52c == 2 && visible_count > 1)
            --visible_count;
    }
    if (visible_count > total)
        visible_count = 15;

#define UPDATE_EFFECT_ROW(I)                                                 \
    group_9c[I]->enabled = false;                                            \
    group_b0[I]->enabled = visible_count > (I) && total > (I);               \
    group_c4[I]->enabled = visible_count <= (I) && total > (I);              \
    if (visible_count <= (I))                                                \
        release_effect(owned_effect_d8[I])
    UPDATE_EFFECT_ROW(0);
    UPDATE_EFFECT_ROW(1);
    UPDATE_EFFECT_ROW(2);
    UPDATE_EFFECT_ROW(3);
    UPDATE_EFFECT_ROW(4);
#undef UPDATE_EFFECT_ROW

    if (visible_count > HUD_FIGHTER->sequence_state_5e6 || visible_count <= 0) {
        release_effect(owned_effect_d8[0]);
        release_effect(owned_effect_d8[1]);
        release_effect(owned_effect_d8[2]);
        release_effect(owned_effect_d8[3]);
        release_effect(owned_effect_d8[4]);
        return;
    }

    for (int i = 0; i < visible_count; ++i) {
        if (owned_effect_d8[i] == 0) {
            const unsigned short effect_id = static_cast<unsigned short>(
                (i > 0) + 32);
            owned_effect_d8[i] = effect_manager_14->spawn_effect(
                    effect_id,
                    group_88[i]->x,
                    group_88[i]->y,
                    direction,
                    1,
                    0);
        }
    }
}

#undef HUD_FIGHTER

} // namespace th123
