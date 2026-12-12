#include "FighterCardRuntime.hpp"

namespace th123 {
extern unsigned g_spell_texture_upload_state;
extern unsigned g_spell_texture_load_state;

void FighterCardRuntimeView::draw_card()
{
    if (static_cast<signed char>(cards_5e8.size()) < resource_limit_5e7) {
        const unsigned count = spell_data_57c.selection_ids_34.size();
        if (count == 0)
            return;
        resource_charge_5e4 = 0;
        FighterSequenceSlot card;
        card.record_id_00 = spell_data_57c.select_spell_record_id();
        SpellRecordView *record = spell_data_57c.find_local_then_common_spell_record(card.record_id_00);
        if (record != 0) {
            card.field_02 = record->value_1e;
            if (record->selector_1c == 1)
                card.field_02 = 1;
            if (record->card_texture_handle_58.value != 0)
                card.sprite_04.CSprite::set_texture(record->card_texture_handle_58, 0, 0,
                    g_spell_texture_load_state, g_spell_texture_upload_state);
            cards_5e8.push_back(card);
            resource_level_5e6 = static_cast<signed char>(cards_5e8.size());
        }
    }
}

void FighterCardRuntimeView::rotate_card()
{
    const unsigned count = cards_5e8.size();
    if (count > 0) {
        FighterSequenceSlot card = cards_5e8.front();
        cards_5e8.pop_front();
        cards_5e8.push_back(card);
        resource_level_5e6 = static_cast<signed char>(cards_5e8.size());
    }
}
}
