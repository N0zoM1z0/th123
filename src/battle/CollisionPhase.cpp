// Complete TH123 collision phase. Receiver/frame views cover only consumed fields.
#include <list>
#include <vector>
#include <stddef.h>
#include <windows.h>

namespace th123 {
void __fastcall prepare_collision_geometry_from_frame(void *object);
namespace collision_phase {
// Pointer-only frame prefix. These views never allocate frames or owners.
struct PhaseBox { int coordinates[4]; };
struct PhaseFrame {
    unsigned char unknown_00[0x4c];
    unsigned flags_4c;
    unsigned flags_50;
    void *primary_54;
    std::vector<PhaseBox> group_b_collision_boxes_58;
    std::vector<PhaseBox> group_a_collision_boxes_68;
    std::vector<void *> group_a_descriptors_78;
    unsigned char unknown_88[0x20];
};

struct PhaseFighter;
struct PhaseObject {
    unsigned char unknown_000[0x158];
    PhaseFrame *frame_158;
    unsigned char unknown_15c[0x10];
    PhaseFighter *owner_16c;
    unsigned char unknown_170[4];
    void *parent_174;
    unsigned char unknown_178[0x18];
    int result_190;
    signed char result_194;
    unsigned char unknown_195[0x1b];
    void *extension_1b0;
    unsigned char unknown_1b4[0x0c];
    PhaseFrame *prepared_frame_1c0;
};
struct PhaseManager {
    virtual void slot_00(); virtual void slot_04();
    virtual void slot_08(); virtual void slot_0c();
    virtual void slot_10(); virtual void slot_14();
    virtual void slot_18(); virtual void slot_1c();
    virtual void slot_20();
    virtual std::list<PhaseObject *> *collision_objects_24();
};
struct PhaseFighter {
    unsigned char unknown_000[0x170];
    PhaseFighter *other_170;
    unsigned char unknown_174[0x10];
    short health_184, max_health_186;
    unsigned char unknown_188[8];
    int result_190;
    signed char result_194;
    unsigned char unknown_195[0x36];
    unsigned char active_1cb;
    unsigned char unknown_1cc[0x184];
    signed char player_350;
    unsigned char unknown_351[0x223];
    unsigned char state_574, state_575;
    unsigned char unknown_576[0x182];
    PhaseManager *manager_6f8;
    // The native provider compares CX and stores only AX from its arithmetic.
    // This view preserves the caller's word negation and four-byte stack slot.
    void apply_guard_crush_damage(short amount);
    void add_health(short amount);
};
struct CollisionPhase {
    unsigned char unknown_00[0x0c];
    PhaseFighter *fighters[2];
    unsigned char unknown_14[0x18];
    std::list<void *> family_0[2], family_1[2], family_2[2];
    int deferred_74[2], deferred_7c[2];
    void run_attack_projectile_collision_phase();
    void dispatch_family1_object_clashes();
    void dispatch_family2_against_family1();
    void resolve_attack_candidate_against_fighter(void *candidate, PhaseFighter *fighter);
};
typedef char CheckPhaseBoxSize[sizeof(PhaseBox) == 0x10 ? 1 : -1];
typedef char CheckPhaseFrameSize[sizeof(PhaseFrame) == 0xa8 ? 1 : -1];
typedef char CheckPhaseFrameGroupA[offsetof(PhaseFrame, group_a_collision_boxes_68) == 0x68 ? 1 : -1];
typedef char CheckParentLink[offsetof(PhaseObject, parent_174) == 0x174 ? 1 : -1];
typedef char CheckFighterHealth[offsetof(PhaseFighter, health_184) == 0x184 ? 1 : -1];
typedef char CheckFighterPreparedCount[offsetof(PhaseFighter, active_1cb) == 0x1cb ? 1 : -1];

typedef char CheckCollisionPhaseSize[sizeof(CollisionPhase) == 0x84 ? 1 : -1];
typedef char CheckCollisionFamily0Offset[offsetof(CollisionPhase, family_0) == 0x2c ? 1 : -1];
typedef char CheckCollisionFamily1Offset[offsetof(CollisionPhase, family_1) == 0x44 ? 1 : -1];
typedef char CheckCollisionFamily2Offset[offsetof(CollisionPhase, family_2) == 0x5c ? 1 : -1];
typedef char CheckDeferredOffset[offsetof(CollisionPhase, deferred_74) == 0x74 ? 1 : -1];
typedef char CheckManagerOffset[offsetof(PhaseFighter, manager_6f8) == 0x6f8 ? 1 : -1];
typedef char CheckFighterPlayerOffset[offsetof(PhaseFighter, player_350) == 0x350 ? 1 : -1];
typedef char CheckFighterStateOffset[offsetof(PhaseFighter, state_574) == 0x574 ? 1 : -1];
typedef char CheckActorOwnerOffset[offsetof(PhaseObject, owner_16c) == 0x16c ? 1 : -1];
typedef char CheckActorExtensionOffset[offsetof(PhaseObject, extension_1b0) == 0x1b0 ? 1 : -1];
typedef char CheckPreparedFrameOffset[offsetof(PhaseObject, prepared_frame_1c0) == 0x1c0 ? 1 : -1];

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
} // namespace collision_phase
} // namespace th123
