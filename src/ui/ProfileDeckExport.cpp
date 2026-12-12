#include "ProfileDeckEdit.hpp"
namespace th123 {
void CProfileDeckEdit::export_deck_counts(ProfileDeckKeyDeque *destination, ProfileDeckCountMap *counts)
{
    destination->clear();
    for (ProfileDeckCountMap::iterator it=counts->begin();it!=counts->end();++it)
        for(int i=0;i<it->second && i<4;++i)
            destination->push_back(it->first);
}
void CProfileDeckEdit::select_deck(int index)
{
    active_counts_468=&counts_46c[index];
    total_4b1=count_cards(active_counts_468);
    select_filter(0);
}
}
