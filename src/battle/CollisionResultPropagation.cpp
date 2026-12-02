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

void PhaseObject::set_compound_clash_result(int result)
{
    if (parent_174) {
        parent_174->set_compound_clash_result(result);
        return;
    }
    result_190 = result;
    result_194 = static_cast<signed char>(snapshot_result_slot_1bc - 1);
    for (std::list<PhaseObject *>::iterator child = children_178.begin();
         child != children_178.end(); ++child) {
        (*child)->result_190 = result;
        (*child)->result_194 = static_cast<signed char>((*child)->snapshot_result_slot_1bc - 1);
    }
}

void PhaseObject::adopt_collision_owner(PhaseObject *source)
{
    if (parent_174) {
        parent_174->adopt_collision_owner(source);
        return;
    }
    facing_104 = -facing_104;
    owner_16c = source->owner_16c;
    reflected_owner_170 = source->reflected_owner_170;
    ++response_count_1a0;
    for (std::list<PhaseObject *>::iterator child = children_178.begin();
         child != children_178.end(); ++child) {
        (*child)->facing_104 = -(*child)->facing_104;
        (*child)->owner_16c = source->owner_16c;
        (*child)->reflected_owner_170 = source->reflected_owner_170;
        ++(*child)->response_count_1a0;
    }
}

} // namespace collision_phase
} // namespace th123
