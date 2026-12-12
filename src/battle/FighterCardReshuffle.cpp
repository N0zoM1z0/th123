#include "FighterCardRuntime.hpp"

namespace th123 {
void FighterCardRuntimeView::reshuffle_hand()
{
    const int count = cards_5e8.size();
    for (int i = 0; i < count; ++i)
        spell_data_57c.return_spell_record_id((cards_5e8.begin() + i)->record_id_00);
    cards_5e8.clear();
    spell_data_57c.shuffle_selection();
    for (int i = 0; i < count; ++i)
        draw_card();
}
}
