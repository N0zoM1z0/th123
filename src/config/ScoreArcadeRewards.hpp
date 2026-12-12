#pragma once
#include "config/ScoreData.hpp"
#include <deque>
namespace th123 {
struct ScoreArcadeView : ScoreData {
    bool unlock_common_character_card(unsigned character);
    bool unlock_deck_cards(int character, std::deque<short> *deck);
    bool award_random_card();
    bool roll_card_reward(signed char rarity);
};
}
