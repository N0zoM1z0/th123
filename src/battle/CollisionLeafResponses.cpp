#include "CollisionPhaseRuntime.hpp"

namespace th123 {
namespace collision_phase {

bool CollisionPhase::try_frame_flag_pair_outcome(PhaseObject *candidate, PhaseFighter *fighter)
{
    const unsigned flags = candidate->prepared_frame_1c0->flags_50;
    if (((flags & 0x2000) != 0 && (fighter->frame_158->flags_4c & 0x8000) != 0) ||
        ((flags & 0x4000) != 0 && (fighter->frame_158->flags_4c & 0x10000) != 0) ||
        ((flags & 0x8000) != 0 && (fighter->frame_158->flags_4c & 0x20000) != 0) ||
        ((flags & 0x10000) != 0 && (fighter->frame_158->flags_4c & 0x40000) != 0)) {
        candidate->result_190 = 3;
        fighter->result_190 = 3;
        reset_collision_extents();
        return true;
    }
    return false;
}

bool CollisionPhase::try_group_b_response(PhaseObject *source, PhaseObject *other)
{
    if (other->owner_16c == source->owner_16c)
        return true;
    if ((source->prepared_frame_1c0->flags_4c & 0x80000) == 0)
        return false;
    if (!test_group_b_against_group_b(source, other))
        return false;
    other->adopt_collision_owner(source);
    ++source->response_count_1a0;
    reset_collision_extents();
    return true;
}

} // namespace collision_phase
} // namespace th123
