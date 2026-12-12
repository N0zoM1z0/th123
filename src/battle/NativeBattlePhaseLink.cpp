#include "BattleManagerVirtuals.hpp"
#include "NativeFighterSlotContext.hpp"

namespace th123 {

void CBattleManager::run_global_action_owned_phase_view()
{
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->run_action_callbacks();
}

void CBattleManager::run_global_position_status_timer_phase_view()
{
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->commit_physics_status_timers();
}

} // namespace th123
