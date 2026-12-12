#include "ProfileDeckEdit.hpp"
namespace th123 {
int CProfileDeckEdit::count_cards(ProfileDeckCountMap *counts)
{
    int total=0;
    for(ProfileDeckCountMap::iterator it=counts->begin();it!=counts->end();++it)
        total+=it->second;
    return total;
}
void CProfileDeckEdit::import_deck_counts(const ProfileDeckKeyDeque &source, ProfileDeckCountMap *destination)
{
    destination->clear();
    for(ProfileDeckKeyDeque::const_iterator it=source.begin();it!=source.end();++it) {
        ProfileDeckCountMap::iterator found=destination->find(*it);
        if(found==destination->end())
            destination->insert(std::make_pair(*it,static_cast<signed char>(1)));
        else if(found->second<4)
            ++found->second;
    }
}
}
