#include "CollisionPhaseRuntime.hpp"
#include "battle/Collision.hpp"

namespace th123 {
namespace collision_phase {

namespace {
// Pointer-only virtual prefix; normal/story slot 18 emits the resource UI effect.
struct InfoManagerEffectSlots {
    virtual void slot_00(); virtual void slot_04();
    virtual void slot_08(); virtual void slot_0c();
    virtual void slot_10(); virtual void slot_14();
    virtual void emit_effect(int mode, int player, int quantity);
};
}
void PhaseFighter::consume_resource_steps(char count)
{
    const int requested_steps = count;
    int completed_steps = 0;
    if (requested_steps > 0) {
        do {
            if (remaining_resource_4a0 <= 0)
                return;
            remaining_resource_4a0 -= 200;
            if (remaining_resource_4a0 < 0)
                remaining_resource_4a0 = 0;
            resource_49e = remaining_resource_4a0;
            recovery_4a2 = 0;
            reinterpret_cast<InfoManagerEffectSlots *>(g_info_manager)->emit_effect(
                1, player_350, remaining_resource_4a0 / 200);
            ++completed_steps;
        } while (completed_steps < requested_steps);
    }
}

} // namespace collision_phase
} // namespace th123
