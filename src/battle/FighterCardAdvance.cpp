#include "battle/CollisionPhaseRuntime.hpp"
#include "battle/FighterCardRuntime.hpp"

extern template th123::FighterSequenceSlot &std::deque<th123::FighterSequenceSlot>::operator[](std::deque<th123::FighterSequenceSlot>::size_type);

namespace th123 { namespace collision_phase {
// Native 0x468D10 candidate. Validate the front of the actual checked
// queue before removing the card. The emitted clear/store schedule is
// still nonexact (190-byte candidate versus the 198-byte native owner).
void PhaseFighter::advance_resource_sequence()
{
    FighterCardRuntimeView *card = reinterpret_cast<FighterCardRuntimeView *>(this);
    if (card->cards_5e8.size() > 0) {
        card->cards_5e8.front();
        card->cards_5e8.pop_front();
        card->resource_level_5e6 = static_cast<signed char>(card->cards_5e8.size());
        if (card->resource_level_5e6 == 0)
            return;
        int record_id = card->cards_5e8[0].record_id_00;
        if (card->spell_data_57c.find_local_then_common_spell_record(record_id)->selector_1c == -1) {
            max_health_186 = card->spell_data_57c.find_local_then_common_spell_record(
                card->cards_5e8[0].record_id_00)->value_1e.value;
        }
    }
}
}}
