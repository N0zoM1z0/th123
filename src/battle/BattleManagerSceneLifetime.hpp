#pragma once
#include "battle/ScenarioNativeLifetime.hpp"
#include <list>
#include <stddef.h>

namespace th123 {
// Narrow current-target lifetime view of the exact CBattleManagerBase prefix.
struct BattleManagerBaseDependency {
    virtual ~BattleManagerBaseDependency();
    unsigned char storage_004[0x70];
    BattleManagerBaseDependency();
};
typedef char BattleManagerBaseDependency_size[(sizeof(BattleManagerBaseDependency)==0x74)?1:-1];

struct NormalSceneManagerLifetime : BattleManagerBaseDependency {
    unsigned char gap_074[0x18];
    ScenarioNativeLifetime scenario_08c;
    unsigned char terminal_state_904;

    NormalSceneManagerLifetime();
    // Intentionally implicit virtual destructor. VC8's implicit destructor
    // omits a redundant derived-vptr publication that an explicit empty body
    // would introduce; current scalar-delete/vtable ownership proves this is
    // the shipped lifetime shape.
};
typedef char NormalSceneManager_scenario_off[(offsetof(NormalSceneManagerLifetime,scenario_08c)==0x8c)?1:-1];
typedef char NormalSceneManager_size[(sizeof(NormalSceneManagerLifetime)==0x908)?1:-1];
struct ArcadeSceneManagerLifetime : NormalSceneManagerLifetime {
    std::list<int> opponents_908;
    unsigned phase_counter_914;
    unsigned char fade_pending_918;
    int wins_91c;
    ArcadeSceneManagerLifetime();
};
typedef char ArcadeSceneManager_opponents_off[(offsetof(ArcadeSceneManagerLifetime,opponents_908)==0x908)?1:-1];
typedef char ArcadeSceneManager_size[(sizeof(ArcadeSceneManagerLifetime)==0x920)?1:-1];

}
