#include "ScoreArcadeRewards.hpp"
#include "ui/ProfileDeckResourceLifetime.hpp"
namespace th123 {
int selector_random_roll(int limit);
unsigned mt19937_next_u32();
typedef std::map<int, SpellRecordView> NativeSpellMap;
static inline NativeSpellMap &common_cards()
{
    return reinterpret_cast<NativeSpellMap &>(g_common_spell_tree);
}
bool ScoreArcadeView::roll_card_reward(signed char rarity)
{
    int roll=selector_random_roll(100);
    switch(rarity) {
    case 1:return roll<33;
    case 2:return roll<20;
    case 3:return roll<16;
    case 4:return roll<13;
    case 5:return roll<10;
    default:return false;
    }
}
bool ScoreArcadeView::unlock_common_character_card(unsigned character)
{
    ProfileDeckResourceGroupNative20 resources;
    for(NativeSpellMap::iterator it=common_cards().begin();it!=common_cards().end();++it) {
        if(it->second.value_4c==character) {
            character=it->first | 0x140000;
            record_keys_198.insert(character);
            return true;
        }
    }
    return false;
}
bool ScoreArcadeView::unlock_deck_cards(int character,std::deque<short> *deck)
{
    ProfileDeckResourceGroupNative20 resources;
    reinterpret_cast<SpellDataOwner *>(&resources)->load_spell_csv_via_32e20(character,0,0);
    for(std::deque<short>::iterator it=deck->begin();it!=deck->end();++it) {
        int key=*it;
        NativeSpellMap::iterator card=resources.tree_14.find(key);
        if(card!=resources.tree_14.end()) {
            if(mt19937_next_u32() & 1)
                record_keys_198.insert(static_cast<unsigned>(*it | (character<<16)));
            for(int i=0;i<3;++i) {
                if(roll_card_reward(card->second.values_46[i])) {
                    std::map<int,int>::iterator count=character_counts_a8[character].find(card->second.values_40[i]);
                    if(count!=character_counts_a8[character].end() && count->second==0) {
                        record_keys_198.insert(static_cast<unsigned>(card->second.values_40[i] | (character<<16)));
                        break;
                    }
                }
            }
        }
    }
    reinterpret_cast<SpellDataOwner *>(&resources)->clear_spell_entries();
    return true;
}
bool ScoreArcadeView::award_random_card()
{
    int roll=selector_random_roll(100);
    unsigned char rarity;
    if(roll>=50) rarity=1;
    else if(roll>=20) rarity=2;
    else if(roll>=6) rarity=3;
    else rarity=(roll<2)+4;
    std::deque<unsigned> candidates;
    ProfileDeckResourceGroupNative20 resources;
    NativeSpellMap::iterator it;
    for(it=common_cards().begin();it!=common_cards().end();++it)
        if(it->second.value_3e==rarity)
            candidates.push_back(it->first | 0x140000);
    for(unsigned i=0;i<get_score_data()->secondary_indices_6c.size();++i) {
        int character=get_score_data()->secondary_indices_6c[i];
        reinterpret_cast<SpellDataOwner *>(&resources)->load_spell_csv_via_32e20(character,0,0);
        for(it=resources.tree_14.begin();it!=resources.tree_14.end();++it)
            if(it->second.value_3e==rarity)
                candidates.push_back((character<<16)|it->first);
        reinterpret_cast<SpellDataOwner *>(&resources)->clear_spell_entries();
    }
    if(candidates.empty())return false;
    record_keys_198.insert(candidates[selector_random_roll(candidates.size())]);
    return true;
}
bool ScoreArcadeView::unlock_secondary_deck_cards(int character, std::deque<short> *deck)
{
    ProfileDeckResourceGroupNative20 resources;
    reinterpret_cast<SpellDataOwner *>(&resources)->load_spell_csv_via_32e20(character,0,0);
    for (std::deque<short>::iterator it=deck->begin();it!=deck->end();++it) {
        int key=*it;
        std::map<int,int> &counts=character_counts_a8[character];
        std::map<int,int>::iterator count=counts.find(key);
        if (count!=counts.end() && selector_random_roll(count->second+3)==0)
            record_keys_198.insert(static_cast<unsigned>(*it | (character<<16)));
    }
    reinterpret_cast<SpellDataOwner *>(&resources)->clear_spell_entries();
    return true;
}
}
