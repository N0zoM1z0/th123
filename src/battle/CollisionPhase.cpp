#include "CollisionPhaseRuntime.hpp"
#include <windows.h>
namespace th123 { namespace collision_phase {
void CollisionPhase::run_attack_projectile_collision_phase()
{
    int slot;
    for (slot=0;slot<2;++slot) {
        family_0[slot].clear();
        family_1[slot].clear();
        family_2[slot].clear();
        deferred_74[slot]=0;
        deferred_7c[slot]=0;
    }
    for (slot=0;slot<2;++slot) {
        prepare_collision_geometry_from_frame(fighters[slot]);
        fighters[slot]->state_575=fighters[slot]->state_574;
        std::list<PhaseObject *>::iterator it= fighters[slot]->manager_6f8->collision_objects_24()->begin();
        std::list<PhaseObject *>::iterator end=fighters[slot]->manager_6f8->collision_objects_24()->end();
        for (;it!=end;++it) {
            int player=(*it)->owner_16c->player_350;
            // Group A can produce fighter-hit candidates; Group B also
            // participates in the object collision passes.
            int group_a_count=(*it)->frame_158->group_a_collision_boxes_68.size();
            int group_b_count=(*it)->frame_158->group_b_collision_boxes_58.size();
            if ((*it)->extension_1b0!=0) {
                ++group_a_count;
                if (((*it)->frame_158->flags_4c & 0x1000000)!=0)
                    ++group_b_count;
            }
            if ((*it)->parent_174 != 0) {
                prepare_collision_geometry_from_frame(*it);
                if (group_b_count!=0) family_1[player].push_back(*it);
            } else if (group_a_count!=0 && (*it)->result_190==0 && (*it)->result_194>0) {
                prepare_collision_geometry_from_frame(*it);
                family_0[player].push_back(*it);
                if (group_b_count!=0) family_1[player].push_back(*it);
                family_2[player].push_back(*it);
            } else if (group_b_count!=0) {
                prepare_collision_geometry_from_frame(*it);
                family_1[player].push_back(*it);
                family_2[player].push_back(*it);
            }
        }
    }
    for (slot=0;slot<2;++slot) {
        if (fighters[slot]->active_1cb!=0 && fighters[slot]->result_190==0 && fighters[slot]->result_194>0) {
            family_0[slot].push_back(fighters[slot]);
            family_2[slot].push_back(fighters[slot]);
        }
    }
    dispatch_family1_object_clashes();
    dispatch_family2_against_family1();
    for (slot=0;slot<2;++slot) {
        PhaseFighter *other=fighters[slot]->other_170;
        std::list<void *>::iterator it=family_0[slot].begin();
        std::list<void *>::iterator end=family_0[slot].end();
        for (;it!=end;++it) {
            resolve_attack_candidate_against_fighter(*it,other);
            if ((static_cast<PhaseObject *>(*it)->prepared_frame_1c0->flags_50 & 0x100000)!=0)
                resolve_attack_candidate_against_fighter(*it,fighters[slot]);
        }
    }
    for (slot=0;slot<2;++slot) {
        if (fighters[slot]->state_574 == 0)
            fighters[slot]->add_health(static_cast<short>(deferred_74[slot]));
        if (deferred_7c[slot] < 0)
            fighters[slot]->apply_guard_crush_damage(-static_cast<short>(deferred_7c[slot]));
    }

}

void PhaseFighter::add_health(short amount)
{
    health_184 = static_cast<short>(
        max(min(health_184 + amount, max_health_186), 1));
}
void CollisionPhase::dispatch_family1_object_clashes()
{
    // Same-side pass: only an object with flags_50 bit 0x100000 can
    // initiate a clash. Ordered pairs are visited, except self-pairs.
    for (int slot=0;slot<2;++slot) {
        std::list<void *>::iterator outer=family_1[slot].begin();
        std::list<void *>::iterator end=family_1[slot].end();
        for (;outer!=end;++outer) {
            if ((static_cast<PhaseObject *>(*outer)->prepared_frame_1c0->flags_50&0x100000)!=0 &&
                (static_cast<PhaseObject *>(*outer)->prepared_frame_1c0->flags_4c&0x40)==0 &&
                static_cast<PhaseObject *>(*outer)->snapshot_result_slot_1bc>0 &&
                (static_cast<PhaseObject *>(*outer)->prepared_frame_1c0->flags_4c&0x80000)==0) {
                std::list<void *>::iterator inner=family_1[slot].begin();
                std::list<void *>::iterator inner_end=family_1[slot].end();
                for (;inner!=inner_end;++inner) {
                    if ((static_cast<PhaseObject *>(*inner)->prepared_frame_1c0->flags_4c&0x40)==0 &&
                        static_cast<PhaseObject *>(*inner)->snapshot_result_slot_1bc>0 &&
                        (static_cast<PhaseObject *>(*inner)->prepared_frame_1c0->flags_4c&0x80000)==0 &&
                        *inner!=*outer) {
                        resolve_group_b_object_clash(*outer,*inner);
                    }
                }
            }
        }
    }
    // Cross-side pass: visit family 1 slot 0 against slot 1 once.
    // Both sides use the same frame-flag and snapshot-slot gates as above;
    // this pass does not require the initiator bit used in the first pass.
    std::list<void *>::iterator outer=family_1[0].begin();
    std::list<void *>::iterator left_end=family_1[0].end();
    for (;outer!=left_end;++outer) {
        if ((static_cast<PhaseObject *>(*outer)->prepared_frame_1c0->flags_4c&0x40)==0 &&
            static_cast<PhaseObject *>(*outer)->snapshot_result_slot_1bc>0 &&
            (static_cast<PhaseObject *>(*outer)->prepared_frame_1c0->flags_4c&0x80000)==0) {
            std::list<void *>::iterator inner=family_1[1].begin();
            std::list<void *>::iterator right_end=family_1[1].end();
            for (;inner!=right_end;++inner) {
                if ((static_cast<PhaseObject *>(*inner)->prepared_frame_1c0->flags_4c&0x40)==0 &&
                    static_cast<PhaseObject *>(*inner)->snapshot_result_slot_1bc>0 &&
                    (static_cast<PhaseObject *>(*inner)->prepared_frame_1c0->flags_4c&0x80000)==0) {
                    resolve_group_b_object_clash(*outer,*inner);
                }
            }
        }
    }
}
void CollisionPhase::dispatch_family2_against_family1()
{
    for (int slot = 0; slot < 2; ++slot) {
        const int source_slot = fighters[slot]->player_350;
        std::list<void *>::iterator source = family_2[source_slot].begin();
        std::list<void *>::iterator source_end = family_2[source_slot].end();
        for (; source != source_end; ++source) {
            if (static_cast<PhaseObject *>(*source)->result_190 == 0 &&
                static_cast<PhaseObject *>(*source)->result_194 > 0) {
                const int other_slot = fighters[slot]->other_170->player_350;
                std::list<void *>::iterator other = family_1[other_slot].begin();
                std::list<void *>::iterator other_end = family_1[other_slot].end();
                for (; other != other_end; ++other) {
                    if (!try_group_b_pair_response(*source, *other))
                        try_group_a_vs_group_b_interaction(*source, *other);
                }
                if ((static_cast<PhaseObject *>(*source)->prepared_frame_1c0->flags_50 & 0x100000) != 0) {
                    std::list<void *>::iterator same = family_1[source_slot].begin();
                    std::list<void *>::iterator same_end = family_1[source_slot].end();
                    for (; same != same_end; ++same) {
                        if (*source != *same) {
                            if (!try_group_b_pair_response(*source, *same))
                                try_group_a_vs_group_b_interaction(*source, *same);
                        }
                    }
                }
            }
        }
    }
}

void CollisionPhase::resolve_attack_candidate_against_fighter(void *raw_candidate, PhaseFighter *fighter)
{
    PhaseObject *candidate = static_cast<PhaseObject *>(raw_candidate);
    if (candidate->source_168->state_575 != 0 || fighter->state_575 == 2 ||
        static_cast<signed char>(fighter->is_positive_y_and_state_window()) != 0 || fighter->limit_4be >= 100)
        return;
    if (candidate->source_168 == fighter &&
        (candidate->prepared_frame_1c0->flags_50 & 0x100000) != 0 &&
        candidate->source_168->other_170->state_575 != 0)
        return;
    if (candidate->children_178.empty()) {
        try_resolve_attack(candidate, fighter);
        return;
    }
    if (try_resolve_attack(candidate, fighter)) {
        candidate->propagate_hit_result(candidate);
        return;
    }
    for (std::list<PhaseObject *>::iterator child = candidate->children_178.begin();
         child != candidate->children_178.end(); child++) {
        if (try_resolve_attack(*child, fighter)) {
            candidate->propagate_hit_result(*child);
            return;
        }
    }
}

} // namespace collision_phase
} // namespace th123
