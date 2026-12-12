#include "battle/CollisionPhaseRuntime.hpp"
#include "battle/FighterCardRuntime.hpp"

extern template th123::FighterSequenceSlot &std::deque<th123::FighterSequenceSlot>::operator[](std::deque<th123::FighterSequenceSlot>::size_type);

namespace th123 { namespace collision_phase {

// Native 0x468D10 candidate. Pop the actual card owner and update the
// remaining level and health limit. The original checked access sequence
// and final register allocation have not yet been reproduced exactly.
void PhaseFighter::advance_resource_sequence()
{
    FighterCardRuntimeView *card = reinterpret_cast<FighterCardRuntimeView *>(this);
    if (card->cards_5e8.empty())
        return;
    card->cards_5e8.pop_front();
    card->resource_level_5e6 = static_cast<signed char>(card->cards_5e8.size());
    if (card->resource_level_5e6 != 0 &&
        card->spell_data_57c.find_local_then_common_spell_record(
            card->cards_5e8[0].record_id_00)->selector_1c == -1) {
        card->max_health_186 = card->spell_data_57c.find_local_then_common_spell_record(
            card->cards_5e8[0].record_id_00)->value_1e.value;
    }
}

}} // namespace th123::collision_phase
