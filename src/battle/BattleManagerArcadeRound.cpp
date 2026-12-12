#include "BattleManagerArcade.hpp"
#include <deque>
namespace th123 {
int __cdecl selector_random_roll(int limit);
unsigned char get_stage_for_character(int key);
unsigned char get_bgm_for_character(int key);
unsigned char start_async_engine_scene_load(int scene);
struct PlayerSlotRecord;
PlayerSlotRecord *get_player_slot_record(unsigned);
struct PlayerSlotDeckLoader {
    std::deque<unsigned short> *load_character_deck(std::deque<unsigned short> *,int);
};
void CBattleManagerArcade::finalize_arcade_round()
{
    if(opponents_908.empty()) return;
    const int character=opponents_908.front();
    MatchSetup *setup=get_match_setup();
    setup->sides_08[1].character_key_00=character;
    setup->sides_08[1].fighter_option_05=(setup->sides_08[0].character_key_00==character);
    setup->stage_04=get_stage_for_character(character);
    choose_compatible_stage(setup);
    setup->bgm_id_05=get_bgm_for_character(character);
    reinterpret_cast<PlayerSlotDeckLoader *>(get_player_slot_record(1))->load_character_deck(
        reinterpret_cast<std::deque<unsigned short> *>(setup->sides_08[1].input_payload_08),character);
    start_async_engine_scene_load(4);
}
}
