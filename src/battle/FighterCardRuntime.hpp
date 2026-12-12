#pragma once

#include "SpellRuntime.hpp"
#include "FighterSequenceEffect.hpp"
#include <stddef.h>

namespace th123 {

// Pointer-only fighter prefix; this view is never allocated.
struct FighterCardRuntimeView {
    unsigned char unknown_000[0x170];
    FighterCardRuntimeView *other_170;
    unsigned char unknown_174[0x10];
    short health_184, max_health_186;
    unsigned char unknown_188[0x1c4];
    int record_key_34c;
    signed char player_350;
    unsigned char unknown_351[0x9b];
    FighterSequenceEffectView sequence_effect_3ec;
    unsigned char unknown_498[0x94];
    int weather_52c;
    unsigned char unknown_530[0x4c];
    SpellDataOwner spell_data_57c;
    short resource_charge_5e4;
    signed char resource_level_5e6;
    signed char resource_limit_5e7;
    std::deque<FighterSequenceSlot> cards_5e8;
    std::deque<short> history_5fc;
    unsigned char unknown_610[0xdc];
    int statistic_candidate_6ec;
    int post_advance_value_6f0;
    unsigned char unknown_6f4;
    unsigned char story_statistic_pending_6f5;

    bool is_card_entry_ready(signed char index);
    void select_front_card(int source_token);
    void consume_card(signed char index, signed char count, int source_token);
    void draw_card();
    void rotate_card();
    void reshuffle_hand();
    bool advance_story_card();
};

typedef char CheckCardOther[offsetof(FighterCardRuntimeView, other_170) == 0x170 ? 1 : -1];
typedef char CheckCardHealth[offsetof(FighterCardRuntimeView, max_health_186) == 0x186 ? 1 : -1];
typedef char CheckCardKey[offsetof(FighterCardRuntimeView, record_key_34c) == 0x34c ? 1 : -1];
typedef char CheckCardPlayer[offsetof(FighterCardRuntimeView, player_350) == 0x350 ? 1 : -1];
typedef char CheckCardEffect[offsetof(FighterCardRuntimeView, sequence_effect_3ec) == 0x3ec ? 1 : -1];
typedef char CheckCardWeather[offsetof(FighterCardRuntimeView, weather_52c) == 0x52c ? 1 : -1];
typedef char CheckCardSpellData[offsetof(FighterCardRuntimeView, spell_data_57c) == 0x57c ? 1 : -1];
typedef char CheckCardCharge[offsetof(FighterCardRuntimeView, resource_charge_5e4) == 0x5e4 ? 1 : -1];
typedef char CheckCardLevel[offsetof(FighterCardRuntimeView, resource_level_5e6) == 0x5e6 ? 1 : -1];
typedef char CheckCardDeque[offsetof(FighterCardRuntimeView, cards_5e8) == 0x5e8 ? 1 : -1];
typedef char CheckCardHistory[offsetof(FighterCardRuntimeView, history_5fc) == 0x5fc ? 1 : -1];
typedef char CheckCardStatistic[offsetof(FighterCardRuntimeView, statistic_candidate_6ec) == 0x6ec ? 1 : -1];
typedef char CheckCardStoryFlag[offsetof(FighterCardRuntimeView, story_statistic_pending_6f5) == 0x6f5 ? 1 : -1];
typedef char CheckCardPostAdvance[offsetof(FighterCardRuntimeView, post_advance_value_6f0) == 0x6f0 ? 1 : -1];

} // namespace th123
