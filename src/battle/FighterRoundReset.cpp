#include "FighterRoundReset.hpp"
#include "FighterCardRuntime.hpp"
#include "FighterNativeInput.hpp"
#include "Collision.hpp"
#include "CollisionPhaseRuntime.hpp"
#include "characters/FighterInputPolicy.hpp"
#include "input/InputManager.hpp"
#include <cstring>

namespace th123 {

extern int g_current_weather_id;

void FighterRoundResetView::reset_base_round()
{
    FighterInputPolicyView *input = reinterpret_cast<FighterInputPolicyView *>(this);
    if (input_750)
        input_750->input_00->reset_counters();
    manager_6f8->slot_08();

    field_1ac = 0;
    field_754 = 0;
    field_758 = 0;
    field_75c = 0;
    field_760 = 0;
    field_764 = 0;
    field_768 = 0;
    field_76c = 0;
    field_770 = 0;
    field_794 = 0;
    field_798 = 0;
    field_79c = 0;
    field_7a0 = 0;
    field_7a4 = 0;
    field_7a8 = 0;
    input->reset_input_snapshot();
    reinterpret_cast<NativeScriptedInputView *>(this)->reset_history();
    field_ec = (player_350 == 1) * 320.0 + 480.0;
    field_104 = 1 - 2 * (player_350 == 1);
    field_f0 = 0;
    field_f4 = 0;
    field_f8 = 0;
    field_744 = 0;
    field_748 = 0;
    field_74c = 0;
    field_1a4 = 0;
    field_1a8 = 0;
    field_fc = 0;
    field_100 = 0;
    reinterpret_cast<FighterActionScratch *>(animation_004)->reset_fighter_action_scratch();

    field_196 = 0;
    field_4a6 = 0;
    field_4a8 = 0;
    field_51c = 0;
    field_51e = 0;
    field_520 = 0;
    field_522 = 0;
    field_524 = 0;
    field_526 = 0;
    weather_52c = g_current_weather_id;
    field_19c = 0;
    field_4aa = 0;
    field_4ba = 0;
    field_4bc = 0;
    field_4be = 0;
    field_4c2 = 0;
    field_1a2 = 0;
    field_49d = 0;
    field_4c6 = 0;
    field_4c0 = 0;
    field_4ac = 0;
    field_49a = 0;
    field_49b = 0;
    field_49c = 0;
    field_528 = 0;
    field_4cc = 0;
    field_4cd = 0;
    field_4ce = 0;
    field_4d4 = 0;
    field_4d6 = 0;
    field_4d8 = 0;
    for (int i = 0; i < 8; ++i) {
        counters_4dc[i] = 0;
        counters_4fc[i] = 0;
    }
    field_4b0 = 1;
    field_530 = 1;
    field_5e4 = 0;
    field_534 = 1;
    field_4a2 = 0;
    field_538 = 1;
    field_4a4 = 0;
    field_544 = 1;
    field_740 = 0;
    field_548 = 1;
    field_4b4 = 0;
    field_54c = 1;
    field_4b6 = 0;
    field_53c = 1;
    field_4ad = 0;
    field_560 = 0;
    field_550 = 0;
    field_56c = 0;
    field_554 = 0;
    field_56d = 0;
    field_558 = 0;
    field_56e = 0;
    field_540 = 0;
    field_56f = 0;
    field_570 = 0;
    field_55c = 1;
    field_571 = 1;
    field_564 = 1;
    field_572 = 1;
    field_568 = 1;
    field_186 = 10000;
    field_184 = 10000;
    field_498 = 10000;
    field_4a0 = 1000;
    field_49e = 1000;
    field_4b8 = 0;

    memset(scalar_baseline_table_6c4, -1, sizeof(scalar_baseline_table_6c4));
    memset(scalar_modifier_table_6a4, 0, sizeof(scalar_modifier_table_6a4));
    field_194 = 0;
    field_190 = 0;
    input->set_action(0);
    field_575 = 0;
    field_574 = 0;
    field_576 = 0;
    field_577 = 0;
    field_573 = 0;
    field_578 = 0;
    field_7c4 = 0;
    field_7c8 = 0;
    field_135 = 1;
    field_728 = 0;
    field_710 = 0;
    field_6e8 = 0;
    field_6e4 = 0;
    field_6f4 = 0;
    field_6f5 = 0;
    statistic_candidate_6ec = -1;

    if (control_state_7cc == 2) {
        spell_data_57c.set_sequence_mode(0);
        resource_limit_5e7 = static_cast<signed char>(spell_data_57c.selection_ids_34.size());
        resource_level_5e6 = 0;
        cards_5e8.clear();
        for (int i = 0; i < resource_limit_5e7; ++i)
            reinterpret_cast<FighterCardRuntimeView *>(this)->draw_card();

        // Reacquire the opening card for each lookup through the checked iterator.
        typedef std::deque<FighterSequenceSlot>::const_iterator OpeningCard;
        OpeningCard card = cards_5e8.begin() + 0;
        int record_id = card->record_id_00;
        field_184 = field_186 =
            spell_data_57c.find_local_then_common_spell_record(record_id)->value_1e.value;
        field_742 = 0;
        card = cards_5e8.begin() + 0;
        if (card->record_id_00 < 200) {
            card = cards_5e8.begin() + 0;
            record_id = card->record_id_00;
            post_advance_value_6f0 =
                spell_data_57c.find_local_then_common_spell_record(record_id)->value_3c.value;
            input->set_action(700);
        } else {
            post_advance_value_6f0 = -1;
            input->set_action(700);
        }
    } else {
        spell_data_57c.set_sequence_mode(1);
        resource_limit_5e7 = 5;
        resource_level_5e6 = 0;
        cards_5e8.clear();
        field_742 = 0;
        statistic_candidate_6ec = -1;
        post_advance_value_6f0 = -1;
    }
}

} // namespace th123
