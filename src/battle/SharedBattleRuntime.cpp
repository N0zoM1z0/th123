#include "battle/NativeFighterSlotContext.hpp"
#include "battle/BattleObjectManagerRuntime.hpp"
#include "battle/EventEffectStateData.hpp"
#include "battle/PracticeInputState.hpp"
#include "battle/Collision.hpp"
#include "ui/MenuPractice.hpp"
#include <map>
#include <string.h>

namespace th123 {
void __cdecl load_common_fighter_pat();
unsigned __cdecl case_insensitive_crc32(const unsigned char *, int);
extern PracticeBattleSettingsView *g_practice_settings;
typedef std::map<unsigned, unsigned short> InfoEffectLookupMap;
extern InfoEffectLookupMap g_info_effect_lookup_map;

void __cdecl initialize_shared_battle_runtime()
{
    load_common_fighter_pat();
    g_fighter_phase_context = reinterpret_cast<FighterPhaseContext *>(new NativeFighterSlotContext);
    g_battle_object_manager = new BattleObjectManager;
    g_event_effect_state = new EventEffectStateData;
    g_effect_sink = reinterpret_cast<EffectSink *>(new CEffectManager<EffectObject>);
    g_practice_settings = reinterpret_cast<PracticeBattleSettingsView *>(new PracticeInputState);

    reinterpret_cast<CEffectManager<EffectObject> *>(g_effect_sink)->load_effect_resource_and_preallocate("data/effect/effect.pat",256);
    g_event_effect_state->initialize_effect_runtime();
    const signed char stages[] = {0,1,2,3,4,5,10,11,12,13,14,15,16,17,18,19,20,21,22,30,31,32,33,34,35,40,41,42,43};
    char path[260];
    for (unsigned index=0; index<sizeof(stages); ++index) {
        wsprintfA(path,"data/bgm/st%02d.ogg",stages[index]);
        unsigned hash=case_insensitive_crc32(reinterpret_cast<const unsigned char *>(path),static_cast<int>(strlen(path)));
        g_info_effect_lookup_map.insert(std::make_pair(hash,static_cast<unsigned short>(stages[index]+900)));
    }
}
}
