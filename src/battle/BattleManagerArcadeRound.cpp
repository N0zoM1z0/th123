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
void CBattleManagerArcade::choose_compatible_stage(MatchSetup *setup)
{
    if(setup->sides_08[0].character_key_00!=6) return;
    // MatchSetup::Side stores the native checked card deque at +8.
    struct SideView {
        int key;
        unsigned char options[4];
        std::deque<short> deck;
        void *tail;
    };
    SideView &side=*reinterpret_cast<SideView *>(&setup->sides_08[0]);
    std::deque<short> &cards=side.deck;
    for (std::deque<short>::iterator it=cards.begin();
         it!=reinterpret_cast<SideView *>(&setup->sides_08[0])->deck.end(); ++it)
        if(*it==6) return;
    if(setup->stage_04==14 || setup->stage_04==16 || setup->stage_04==34)
        return;
    switch(selector_random_roll(3)) {
    case 0:setup->stage_04=14;break;
    case 1:setup->stage_04=16;break;
    case 2:setup->stage_04=34;break;
    }
}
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
