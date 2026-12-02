#include "CollisionPhaseRuntime.hpp"

namespace th123 {
namespace collision_phase {

int PhaseFighter::is_positive_y_and_state_window()
{
    return y_f0 > 0.0f && window_4ba == 0 && action_13c >= 50 && action_13c < 150;
}

bool CollisionPhase::try_resolve_attack(PhaseObject *candidate, PhaseFighter *fighter)
{
    const unsigned flags = candidate->prepared_frame_1c0->flags_50;
    if ((flags & 0x400000) != 0) {
        if ((flags & 0x40000) == 0) {
            if (fighter->gate_520 != 0 || (fighter->frame_158->flags_4c & 0x4000) != 0)
                return false;
        }
    } else if (fighter->gate_51c != 0 || (fighter->frame_158->flags_4c & 0x2000) != 0) {
        return false;
    }

    int overlap;
    if ((flags & 0x80) != 0) {
        if (fighter->gate_51e != 0)
            return false;
        const unsigned target_flags = fighter->frame_158->flags_4c;
        if ((target_flags & 0x800) != 0)
            return false;
        if ((target_flags & 0x1000) != 0)
            return false;
        overlap = test_group_a_against_primary_box(candidate, fighter);
    } else {
        overlap = test_group_a_against_group_b(candidate, fighter);
    }
    if (overlap == 0)
        return false;
    fighter->outcome_4ac = static_cast<unsigned char>(~(candidate->prepared_frame_1c0->flags_50 >> 22) & 1);
    if (!try_frame_flag_pair_outcome(candidate, fighter) &&
        !try_candidate_flag_outcome(candidate, fighter) &&
        !dispatch_outcome_path(candidate, fighter))
        resolve_general_attack_hit(candidate, fighter);
    return true;
}

bool CollisionPhase::resolve_group_b_object_clash(void *raw_first, void *raw_second)
{
    PhaseObject *first = static_cast<PhaseObject *>(raw_first);
    PhaseObject *second = static_cast<PhaseObject *>(raw_second);
    if (!test_group_b_against_group_b(first, second))
        return false;
    const short first_12 = first->sequence_1c4->value_12;
    if (first_12 != 0) {
        const short second_12 = second->sequence_1c4->value_12;
        if (first_12 == second_12) {
            first->set_compound_clash_result(4);
            second->set_compound_clash_result(4);
        } else if (first_12 < second_12) {
            first->set_compound_clash_result(4);
            second->set_compound_clash_result(8);
        } else if (second_12 != 0) {
            first->set_compound_clash_result(8);
            second->set_compound_clash_result(4);
        } else if (first_12 < second->sequence_1c4->value_10) {
            first->set_compound_clash_result(4);
        } else {
            first->set_compound_clash_result(8);
            second->set_compound_clash_result(5);
        }
    } else {
        PhaseSequence *second_sequence = second->sequence_1c4;
        if (second_sequence->value_12 != 0) {
            if (second_sequence->value_10 < 0) {
                second->set_compound_clash_result(4);
            } else {
                first->set_compound_clash_result(5);
                second->set_compound_clash_result(8);
            }
        } else {
            const short first_10 = first->sequence_1c4->value_10;
            if (first_10 > second_sequence->value_10) {
                second->set_compound_clash_result(4);
            } else if (first_10 < second_sequence->value_10) {
                first->set_compound_clash_result(4);
            } else {
                first->set_compound_clash_result(8);
                second->set_compound_clash_result(8);
            }
        }
    }
    reset_collision_extents();
    return true;
}

bool CollisionPhase::try_group_a_vs_group_b_interaction(void *raw_first, void *raw_second)
{
    PhaseObject *source = static_cast<PhaseObject *>(raw_first);
    PhaseObject *other = static_cast<PhaseObject *>(raw_second);
    if ((other->frame_158->flags_4c & 0x40) == 0)
        return false;
    if (other->gate_1ac == 0)
        return false;
    if (source->children_178.empty())
        return try_group_a_response(source, other);
    if (try_group_a_response(source, other)) {
        source->propagate_hit_result(source);
        return true;
    }
    for (std::list<PhaseObject *>::iterator child = source->children_178.begin();
         child != source->children_178.end(); ++child) {
        if (try_group_a_response(*child, other)) {
            source->propagate_hit_result(*child);
            return true;
        }
    }
    return false;
}

bool CollisionPhase::try_group_b_pair_response(void *raw_first, void *raw_second)
{
    PhaseObject *source = static_cast<PhaseObject *>(raw_first);
    PhaseObject *other = static_cast<PhaseObject *>(raw_second);
    if ((other->frame_158->flags_50 & 0x20000) != 0 || other->gate_1a1 != 0 ||
        (other->prepared_frame_1c0->flags_50 & 0x400000) == 0)
        return false;
    if (source->children_178.empty())
        return try_group_b_response(source, other);
    if (try_group_b_response(source, other))
        return true;
    for (std::list<PhaseObject *>::iterator child = source->children_178.begin();
         child != source->children_178.end(); child++) {
        if (try_group_b_response(*child, other))
            return true;
    }
    return false;
}

} // namespace collision_phase
} // namespace th123
