#include "PlayerSlotDeckAccess.hpp"
extern template std::deque<short> &std::deque<short>::operator=(const std::deque<short> &);
namespace th123 {
std::deque<short> *PlayerSlotDeckAccess::get_deck(std::deque<short> *destination,int character,signed char index)
{
    if(destination)
        *destination=decks_1ac[character][index];
    return &decks_1ac[character][index];
}
}
