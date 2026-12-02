#include "CollisionPhaseRuntime.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"
#include "battle/CommonFighterActionInitialization.hpp"

namespace th123 {
namespace collision_phase {

namespace {

void set_fighter_action(PhaseFighter *fighter, short action)
{
    reinterpret_cast<AnimationSequenceObjectView *>(fighter)->set_action_and_finalize(action);
}

void reset_fighter_action_scratch_after_outcome(PhaseFighter *fighter)
{
    reinterpret_cast<FighterActionScratchView *>(reinterpret_cast<unsigned char *>(fighter) + 4)->reset();
}

} // namespace

bool CollisionPhase::dispatch_outcome_path(
    PhaseObject *candidate,
    PhaseFighter *fighter)
{
    switch (fighter->select_outcome_path_from_frame_flags(
        candidate->prepared_frame_1c0->flags_50)) {
    case 0:
        return false;
    case 1:
        if (try_outcome_path_a(candidate, fighter)) {
            set_fighter_action(fighter, 0x8f);
            reset_fighter_action_scratch_after_outcome(fighter);
            return true;
        }
        set_fighter_action(
            fighter,
            static_cast<short>(candidate->prepared_frame_1c0->action_offset_48 + 0x96));
        // The common non-case cleanup is the physical fallthrough here.
    default:
        reset_fighter_action_scratch_after_outcome(fighter);
        return true;
    case 3:
        if (try_outcome_path_a(candidate, fighter))
            set_fighter_action(fighter, 0x8f);
        else
            set_fighter_action(
                fighter,
                static_cast<short>(candidate->prepared_frame_1c0->action_offset_48 + 0x9a));
        reset_fighter_action_scratch_after_outcome(fighter);
        return true;
    case 5:
        if (try_outcome_path_a(candidate, fighter))
            set_fighter_action(fighter, 0x91);
        else
            set_fighter_action(fighter, 0x9e);
        reset_fighter_action_scratch_after_outcome(fighter);
        return true;
    case 2:
        if (try_outcome_path_b(candidate, fighter))
            set_fighter_action(fighter, 0x8f);
        else
            set_fighter_action(
                fighter,
                static_cast<short>(candidate->prepared_frame_1c0->action_offset_48 + 0x9f));
        reset_fighter_action_scratch_after_outcome(fighter);
        return true;
    case 4:
        if (try_outcome_path_b(candidate, fighter))
            set_fighter_action(fighter, 0x8f);
        else
            set_fighter_action(
                fighter,
                static_cast<short>(candidate->prepared_frame_1c0->action_offset_48 + 0xa3));
        reset_fighter_action_scratch_after_outcome(fighter);
        return true;
    case 6:
        if (!try_outcome_path_a(candidate, fighter))
            return true;
        if (static_cast<signed char>(fighter->is_grounded_input()) != 0)
            set_fighter_action(fighter, 0x8f);
        else
            set_fighter_action(fighter, 0x91);
        return true;
    }
}

} // namespace collision_phase
} // namespace th123
