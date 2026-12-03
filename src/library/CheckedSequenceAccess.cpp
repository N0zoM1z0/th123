#include <deque>
#include <vector>

// These are the VC8 SDK's checked iterator and element accessors. The
// iterator setup is also folded across deque specializations of this layout.
template std::deque<short>::iterator std::deque<short>::begin();
template std::deque<short>::iterator std::deque<short>::end();
template short &std::deque<short>::front();

// ScoreData removes ranges from its vector of unlocked music IDs.
template std::vector<unsigned>::iterator std::vector<unsigned>::erase(
    std::vector<unsigned>::iterator, std::vector<unsigned>::iterator);
