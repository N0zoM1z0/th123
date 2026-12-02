#pragma once
// Complete TH123 collision phase. Receiver/frame views cover only consumed fields.
#include <list>
#include <vector>
#include <stddef.h>

namespace th123 {
void __fastcall prepare_collision_geometry_from_frame(void *object);
namespace collision_phase {
// Pointer-only frame prefix. These views never allocate frames or owners.
struct PhaseBox { int coordinates[4]; };
struct PhaseFrame {
    unsigned char unknown_00[0x48];
    signed char action_offset_48;
    unsigned char unknown_49[3];
    unsigned flags_4c;
    unsigned flags_50;
    void *primary_54;
    std::vector<PhaseBox> group_b_collision_boxes_58;
    std::vector<PhaseBox> group_a_collision_boxes_68;
    std::vector<void *> group_a_descriptors_78;
    unsigned char unknown_88[0x20];
};

struct PhaseSequence {
    std::vector<PhaseFrame> frames_00;
    short value_10;
    short value_12;
    unsigned char unknown_14[0x0c];
};

struct PhaseFighter;
struct PhaseObject {
    unsigned char unknown_000[0x104];
    unsigned char facing_104;
    unsigned char unknown_105[0x53];
    PhaseFrame *frame_158;
    unsigned char unknown_15c[0x0c];
    PhaseFighter *source_168;
    PhaseFighter *owner_16c;
    PhaseFighter *reflected_owner_170;
    PhaseObject *parent_174;
    std::list<PhaseObject *> children_178;
    unsigned char unknown_184[0x0c];
    int result_190;
    signed char result_194;
    unsigned char unknown_195;
    short counter_196;
    unsigned char unknown_198[8];
    unsigned char response_count_1a0;
    unsigned char gate_1a1;
    unsigned char unknown_1a2[0x0a];
    unsigned char gate_1ac;
    unsigned char unknown_1ad[3];
    void *extension_1b0;
    unsigned char unknown_1b4[8];
    signed char snapshot_result_slot_1bc;
    unsigned char unknown_1bd[3];
    PhaseFrame *prepared_frame_1c0;
    PhaseSequence *sequence_1c4;
    float calculate_base_hit_quantity();
    int calculate_descriptor_scaled_quantity_1c();
    int calculate_descriptor_scaled_quantity_20();
    void adopt_collision_owner(PhaseObject *source);
    void set_compound_clash_result(int result);
    void propagate_hit_result(PhaseObject *source);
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
    unsigned char unknown_000[0xf0];
    float y_f0;
    unsigned char unknown_0f4[0x48];
    short action_13c;
    unsigned char unknown_13e[0x1a];
    PhaseFrame *frame_158;
    unsigned char unknown_15c[0x14];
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
    unsigned char unknown_351[0x14d];
    short resource_49e;
    unsigned char unknown_4a0[2];
    short recovery_4a2;
    unsigned char unknown_4a4[8];
    unsigned char outcome_4ac;
    unsigned char unknown_4ad[0x0d];
    short window_4ba;
    unsigned char unknown_4bc[2];
    short limit_4be;
    unsigned char unknown_4c0[8];
    int repeat_count_4c8;
    unsigned char unknown_4cc[0x50];
    short gate_51c;
    short gate_51e;
    short gate_520;
    unsigned char unknown_522[0x52];
    unsigned char state_574, state_575;
    unsigned char unknown_576[0x182];
    PhaseManager *manager_6f8;
    int select_outcome_path_from_frame_flags(unsigned flags);
    int is_grounded_input();
    void spend_response_resource(int amount, int recovery);
    // The native provider compares CX and stores only AX from its arithmetic.
    // This view preserves the caller's word negation and four-byte stack slot.
    void apply_guard_crush_damage(short amount);
    void add_health(short amount);
    int is_positive_y_and_state_window();
};
struct CollisionPhase {
    virtual void slot_00(); virtual void slot_04();
    virtual void slot_08(); virtual void slot_0c();
    virtual void slot_10(); virtual void slot_14();
    virtual void slot_18(); virtual void slot_1c();
    virtual void slot_20(); virtual void slot_24();
    virtual void slot_28(); virtual void mark_terminal_pending(PhaseFighter *fighter);
    unsigned char unknown_04[8];
    PhaseFighter *fighters[2];
    unsigned char unknown_14[0x18];
    std::list<void *> family_0[2], family_1[2], family_2[2];
    int deferred_74[2], deferred_7c[2];
    void run_attack_projectile_collision_phase();
    void dispatch_family1_object_clashes();
    bool resolve_group_b_object_clash(void *first, void *second);
    bool try_group_b_pair_response(void *first, void *second);
    bool try_resolve_attack(PhaseObject *candidate, PhaseFighter *fighter);
    bool try_group_a_vs_group_b_interaction(void *first, void *second);
    int test_group_a_against_primary_box(void *first, void *second);
    int test_group_a_against_group_b(void *first, void *second);
    int test_group_b_against_group_b(void *first, void *second);
    bool try_frame_flag_pair_outcome(PhaseObject *candidate, PhaseFighter *fighter);
    bool try_candidate_flag_outcome(PhaseObject *candidate, PhaseFighter *fighter);
    bool dispatch_outcome_path(PhaseObject *candidate, PhaseFighter *fighter);
    void resolve_general_attack_hit(PhaseObject *candidate, PhaseFighter *fighter);
    bool try_group_b_response(PhaseObject *source, PhaseObject *other);
    bool try_group_a_response(PhaseObject *source, PhaseObject *other);
    bool try_outcome_path_a(PhaseObject *candidate, PhaseFighter *fighter);
    bool try_outcome_path_b(PhaseObject *candidate, PhaseFighter *fighter);
    void reset_collision_extents();
    void dispatch_family2_against_family1();
    void resolve_attack_candidate_against_fighter(void *candidate, PhaseFighter *fighter);
};
typedef char CheckFrameActionOffset[offsetof(PhaseFrame, action_offset_48) == 0x48 ? 1 : -1];
typedef char CheckObjectFacing[offsetof(PhaseObject, facing_104) == 0x104 ? 1 : -1];
typedef char CheckReflectedOwner[offsetof(PhaseObject, reflected_owner_170) == 0x170 ? 1 : -1];
typedef char CheckResponseCount[offsetof(PhaseObject, response_count_1a0) == 0x1a0 ? 1 : -1];
typedef char CheckResponseResource[offsetof(PhaseFighter, resource_49e) == 0x49e ? 1 : -1];
typedef char CheckResponseRecovery[offsetof(PhaseFighter, recovery_4a2) == 0x4a2 ? 1 : -1];
typedef char CheckResponseRepeat[offsetof(PhaseFighter, repeat_count_4c8) == 0x4c8 ? 1 : -1];

typedef char CheckSequenceSize[sizeof(PhaseSequence) == 0x20 ? 1 : -1];
typedef char CheckSequenceValue[offsetof(PhaseSequence, value_12) == 0x12 ? 1 : -1];
typedef char CheckSequenceSnapshot[offsetof(PhaseObject, sequence_1c4) == 0x1c4 ? 1 : -1];
typedef char CheckObjectGateA[offsetof(PhaseObject, gate_1a1) == 0x1a1 ? 1 : -1];
typedef char CheckObjectGateB[offsetof(PhaseObject, gate_1ac) == 0x1ac ? 1 : -1];
typedef char CheckFighterY[offsetof(PhaseFighter, y_f0) == 0xf0 ? 1 : -1];
typedef char CheckFighterAction[offsetof(PhaseFighter, action_13c) == 0x13c ? 1 : -1];
typedef char CheckFighterFrame[offsetof(PhaseFighter, frame_158) == 0x158 ? 1 : -1];
typedef char CheckFighterOutcome[offsetof(PhaseFighter, outcome_4ac) == 0x4ac ? 1 : -1];
typedef char CheckFighterWindow[offsetof(PhaseFighter, window_4ba) == 0x4ba ? 1 : -1];
typedef char CheckFighterPrimaryGate[offsetof(PhaseFighter, gate_51c) == 0x51c ? 1 : -1];
typedef char CheckFighterSecondaryGate[offsetof(PhaseFighter, gate_520) == 0x520 ? 1 : -1];

typedef char CheckSourceFighter[offsetof(PhaseObject, source_168) == 0x168 ? 1 : -1];
typedef char CheckChildList[offsetof(PhaseObject, children_178) == 0x178 ? 1 : -1];
typedef char CheckLiveCounter[offsetof(PhaseObject, counter_196) == 0x196 ? 1 : -1];
typedef char CheckSnapshotSlot[offsetof(PhaseObject, snapshot_result_slot_1bc) == 0x1bc ? 1 : -1];
typedef char CheckTargetLimit[offsetof(PhaseFighter, limit_4be) == 0x4be ? 1 : -1];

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


} // namespace collision_phase
} // namespace th123
