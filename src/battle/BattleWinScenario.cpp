#include "battle/BattleManagerVirtuals.hpp"
#include "battle/ScenarioNativeLifetime.hpp"
#include <windows.h>

namespace th123 {
const char *__cdecl character_key_to_name(int);
int __cdecl selector_random_roll(int);

struct WinScenarioFighter {
    unsigned char fields_000[0x170];
    WinScenarioFighter *opponent_170;
    unsigned char fields_174[0x1d8];
    int character_key_34c;
    signed char player_index_350;
    unsigned char fields_351[0x225];
    unsigned char terminal_finalize_576;
};
typedef char WinScenarioOpponentOffset[offsetof(WinScenarioFighter,opponent_170)==0x170?1:-1];
typedef char WinScenarioKeyOffset[offsetof(WinScenarioFighter,character_key_34c)==0x34c?1:-1];
typedef char WinScenarioTerminalOffset[offsetof(WinScenarioFighter,terminal_finalize_576)==0x576?1:-1];

struct WinScenarioOwner {
    unsigned char fields_00[0xc];
    WinScenarioFighter *fighters_0c[2];
};

void CBattleManager::run_transition_phase_5_4724e0()
{
    char label[32];
    char path[32];
    char formats[4][64];
    // A terminal fighter is guaranteed by the native phase transition.
    int loser_key;
    int i = 0;
    WinScenarioFighter **cursor = reinterpret_cast<WinScenarioOwner *>(this)->fighters_0c;
    for (; i < 2; ++i, ++cursor) {
        if ((*cursor)->terminal_finalize_576) {
            int winner_key = reinterpret_cast<WinScenarioOwner *>(this)->fighters_0c[i]->opponent_170->character_key_34c;
            loser_key = reinterpret_cast<WinScenarioOwner *>(this)->fighters_0c[i]->character_key_34c;
            wsprintfA(path,"data/scenario/%s/win.txt",character_key_to_name(winner_key));
            ScenarioNativeLifetime *scenario = reinterpret_cast<ScenarioNativeLifetime *>(&phase_object_8c);
            scenario->load_page(path);
            scenario->install_character("win",character_key_to_name(winner_key),
                reinterpret_cast<WinScenarioOwner *>(this)->fighters_0c[i]->opponent_170->player_index_350,160,0,160,160,255);
            scenario->install_character("lose",character_key_to_name(loser_key),
                reinterpret_cast<WinScenarioOwner *>(this)->fighters_0c[i]->player_index_350,160,0,160,160,255);
            break;
        }
    }
    wsprintfA(formats[0],"%sR%%d",character_key_to_name(loser_key));
    wsprintfA(formats[1],"%sU%%d",character_key_to_name(loser_key));
    wsprintfA(formats[2],"%s%%d",character_key_to_name(loser_key));
    wsprintfA(formats[3],"common%%d");
    const int weights[4] = {1, 6, 3, 10};
    int budget = 10;
    for (int group = 0; group < 4; ++group) {
        if (budget > 0 && selector_random_roll(budget) >= weights[group]) {
            budget -= weights[group];
            continue;
        }
        for (int count = 0; count < 128; ++count) {
            wsprintfA(label,formats[group],count);
            if (!reinterpret_cast<ScenarioNativeLifetime *>(&phase_object_8c)->select_label(label)) {
                if (count != 0) {
                    wsprintfA(label,formats[group],selector_random_roll(count));
                    reinterpret_cast<ScenarioNativeLifetime *>(&phase_object_8c)->select_label(label);
                    return;
                }
                break;
            }
        }
    }
}
}
