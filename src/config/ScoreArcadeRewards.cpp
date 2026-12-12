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
}
