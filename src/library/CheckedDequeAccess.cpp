#include "assets/String28.hpp"
#include "characters/CpuActionPolicies.hpp"
#include <deque>

// Instantiate the SDK's checked subscript for the one-element deque blocks
// used by file-list strings and fighter sequence slots.
template std::string &std::deque<std::string>::operator[](
    std::deque<std::string>::size_type);
template th123::FighterSequenceSlot &std::deque<th123::FighterSequenceSlot>::operator[](
    std::deque<th123::FighterSequenceSlot>::size_type);
