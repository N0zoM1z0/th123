#pragma once
#include "BattleManagerVirtuals.hpp"
#include "GameMode.hpp"
#include <list>
namespace th123 {
// Native Arcade appends its state immediately after the 0x878-byte
// scenario owner at +0x8c. The inherited phase-object view exposes
// only that owner's virtual interface, not its full storage.
struct CBattleManagerArcade : CBattleManager {
    virtual void prepare_battle_setup_472110(MatchSetup *);
    virtual void post_pipeline_slot_30();
    virtual void transition_slot_34(int phase);
    virtual int run_info_phase_pipeline_472f10();

    void prepare_arcade_transition();
    void finalize_arcade_round();
    void choose_compatible_stage(MatchSetup *);

    unsigned char scenario_tail_90[0x874];
    unsigned char terminal_state_904;
    std::list<int> opponents_908;
    int phase_counter_914;
    unsigned char fade_pending_918;
    int wins_91c;
};
typedef char ArcadeQueueOffset[offsetof(CBattleManagerArcade,opponents_908)==0x908?1:-1];
typedef char ArcadeSize[sizeof(CBattleManagerArcade)==0x920?1:-1];
}
