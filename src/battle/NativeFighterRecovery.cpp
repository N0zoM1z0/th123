#include "NativeFighterPhaseObject.hpp"
#include "Collision.hpp"
#include "PracticeInputState.hpp"
#include "ui/MenuPractice.hpp"

namespace th123 {
extern PracticeBattleSettingsView *g_practice_settings;
int __cdecl selector_random_roll(int limit);

void FighterPhaseObjectView::update_recovery_window()
{
    Fighter *fighter = reinterpret_cast<Fighter *>(this);
    if ((frame_158->flags_4c & 0x100000) != 0 ||
        limit_4be >= 100 || health_184 <= 0 ||
        (static_cast<unsigned char>(is_y_at_or_below_stage_surface(fighter)) &
         static_cast<unsigned char>(surface_gate_4c4 == 0)))
        return;

    if (recovery_window_4ba) {
        --recovery_window_4ba;
        return;
    }

    if (!input_link_750 && mode_7cc == 3) {
        switch (reinterpret_cast<PracticeInputState *>(g_practice_settings)->option_44) {
        case 0:
            limit_4be = 0;
            update_fighter_facing_from_other_x(fighter);
            set_action(180);
            return;
        case 1:
            limit_4be = 0;
            update_fighter_facing_from_other_x(fighter);
            set_action(181);
            return;
        case 2:
            limit_4be = 0;
            update_fighter_facing_from_other_x(fighter);
            set_action(selector_random_roll(2) + 180);
            return;
        }
        return;
    }
    if (horizontal_754 && (buttons_75c[3] | buttons_75c[2] | buttons_75c[1] | buttons_75c[0])) {
        limit_4be = 0;
        update_fighter_facing_from_other_x(fighter);
        if (facing_104 * horizontal_754 > 0)
            set_action(180);
        else
            set_action(181);
    }
}

} // namespace th123
