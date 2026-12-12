#include "battle/FighterCardRuntime.hpp"
#include "battle/FighterNativeInput.hpp"
#include "battle/CollisionPhaseRuntime.hpp"
#include "config/ScoreData.hpp"

extern template th123::FighterSequenceSlot &std::deque<th123::FighterSequenceSlot>::operator[](std::deque<th123::FighterSequenceSlot>::size_type);

namespace th123 {
struct InfoManager;
extern InfoManager *g_info_manager;

// Advance the story opponent's sequence, publishing the outgoing
// card statistics and the next card's health and duration limits.
bool FighterCardRuntimeView::advance_story_card()
{
    if (reinterpret_cast<NativeScriptedInputView *>(this)->mode_7cc != 2)
        return false;
    if (resource_level_5e6 <= 0)
        return false;
    reinterpret_cast<PlayerIndexedCallbackView *>(
        reinterpret_cast<unsigned char *>(g_info_manager) +
        static_cast<int>(player_350) * 0x154 + 0x1d4)
        ->invoke_indexed_record(cards_5e8[0].record_id_00, 0);
    if (story_statistic_pending_6f5 && cards_5e8[0].record_id_00 < 200) {
        get_score_data()->update_observed_record_statistics(
            other_170->record_key_34c, record_key_34c, cards_5e8[0].record_id_00, statistic_candidate_6ec);
    }
    reinterpret_cast<collision_phase::PhaseFighter *>(this)->advance_resource_sequence();
    if (resource_level_5e6 > 0) {
        SpellRecordView *record = spell_data_57c.find_local_then_common_spell_record(cards_5e8[0].record_id_00);
        const SpellRecordCopyShort &health = SpellRecordCopyShort(record->value_1e.value);
        max_health_186 = health;
        if (cards_5e8[0].record_id_00 < 200) {
            const int id = cards_5e8[0].record_id_00;
            post_advance_value_6f0 = spell_data_57c.find_local_then_common_spell_record(id)->value_3c.value;
        } else {
            post_advance_value_6f0 = -1;
        }
        statistic_candidate_6ec = -1;
        story_statistic_pending_6f5 = 0;
        return true;
    }
    post_advance_value_6f0 = -1;
    statistic_candidate_6ec = -1;
    story_statistic_pending_6f5 = 0;
    return false;
}
}
