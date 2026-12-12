#include "BattleManagerArcade.hpp"
#include "config/ScoreData.hpp"
#include "assets/ReplayHeader.hpp"
#include <deque>

extern template void std::deque<int>::push_back(const int &);
extern template std::deque<int>::iterator std::deque<int>::erase(
    std::deque<int>::iterator, std::deque<int>::iterator);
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
// Complete native opponent-selection path. The remaining two codegen
// differences concern the checked deque erase return temporary; not exact yet.
void CBattleManagerArcade::prepare_battle_setup_472110(MatchSetup *setup)
{
    std::deque<int> available;
    opponents_908.clear();
    if (get_replay_header_variant()) {
        const int characters[]={0,1,3,4,15,16,17};
        available.clear();
        for (int i = 0; i < 7; ++i)
            available.push_back(characters[i]);
        for (int i = 0; i < 7; ++i) {
            unsigned index = selector_random_roll(available.size());
            opponents_908.push_back(*(available.begin() + index));
            available.erase(available.begin() + index);
        }
        opponents_908.push_back(18);
        opponents_908.push_back(19);
    } else {
        const int characters[]={0,1,2,3,4,5,6,7,10,11,12,15,16,17};
        available.clear();
        for (int i = 0; i < 14; ++i)
            available.push_back(characters[i]);
        for (int i = 0; i < 7; ++i) {
            unsigned index = selector_random_roll(available.size());
            opponents_908.push_back(*(available.begin() + index));
            available.erase(available.begin() + index);
        }
        const int last_characters[]={18,13,8,19,14,9};
        int index = selector_random_roll(3);
        opponents_908.push_back(last_characters[index]);
        opponents_908.push_back(last_characters[index+3]);
    }
    setup->sides_08[1].character_key_00=opponents_908.front();
    setup->sides_08[1].fighter_option_05=setup->sides_08[0].character_key_00==setup->sides_08[1].character_key_00;
    opponents_908.pop_front();
    reinterpret_cast<PlayerSlotDeckLoader *>(get_player_slot_record(1))->load_character_deck(
        reinterpret_cast<std::deque<unsigned short> *>(setup->sides_08[1].input_payload_08),setup->sides_08[1].character_key_00);
    setup->stage_04=get_stage_for_character(setup->sides_08[1].character_key_00);
    choose_compatible_stage(setup);
    setup->bgm_id_05=get_bgm_for_character(setup->sides_08[1].character_key_00);
    phase_counter_914=1;
    fade_pending_918=0;
    wins_91c=0;
    get_score_data()->clear_record_keys();
    CBattleManager::prepare_battle_setup_472110(setup);
}
}
