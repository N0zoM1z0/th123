#pragma once

#include "assets/CsvReader.hpp"
#include "battle/ScenarioNativeLifetime.hpp"
#include <list>

namespace th123 {

// The standalone Story phase block owns its CSV and scenario lifetimes.
struct NativeBattlePhaseBlock {
    std::string character_name_000;
    std::string secondary_name_01c;
    CsvReader reader_038;
    ScenarioNativeLifetime scenario_068;
    void *selected_input_8e0;
    int selected_column_8e4;
    signed char page_index_8e8;
    signed char story_character_8e9;
    unsigned char reserved_8ea[2];
    std::list<int> source_values_8ec;
    std::list<int> destination_values_8f8;
    NativeBattlePhaseBlock();
    ~NativeBattlePhaseBlock();
    void finish_story();
    inline void reset_round_runtime();
};

inline void NativeBattlePhaseBlock::reset_round_runtime()
{
    std::list<int> &source = source_values_8ec;
    if (&destination_values_8f8 != &source) {
        std::list<int>::iterator first = source.begin();
        std::list<int>::iterator last = source.end();
        destination_values_8f8.assign(first,last);
    }
    scenario_068.reset_runtime();
}

typedef char NativeBlockReaderOffset[offsetof(NativeBattlePhaseBlock,reader_038)==0x38?1:-1];
typedef char NativeBlockScenarioOffset[offsetof(NativeBattlePhaseBlock,scenario_068)==0x68?1:-1];
typedef char NativeBlockColumnOffset[offsetof(NativeBattlePhaseBlock,selected_column_8e4)==0x8e4?1:-1];
typedef char NativeBlockSize[sizeof(NativeBattlePhaseBlock)==0x904?1:-1];

} // namespace th123
