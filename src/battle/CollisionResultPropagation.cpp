#include "CollisionPhaseRuntime.hpp"

namespace th123 {
namespace collision_phase {

void PhaseObject::propagate_hit_result(PhaseObject *source)
{
    const int consumed = source->snapshot_result_slot_1bc - source->result_194;
    result_190 = source->result_190;
    counter_196 = source->counter_196;
    result_194 = static_cast<signed char>(snapshot_result_slot_1bc - consumed);

    for (std::list<PhaseObject *>::iterator child = children_178.begin();
         child != children_178.end(); ++child) {
        (*child)->result_190 = source->result_190;
        (*child)->counter_196 = source->counter_196;
        (*child)->result_194 = static_cast<signed char>(
            (*child)->snapshot_result_slot_1bc - consumed);
    }
}

} // namespace collision_phase
} // namespace th123
