#include "SelectCharacterKey.hpp"
#include <vector>

// Retain the checked SDK family called by the character-select constructor.
typedef std::vector<th123::SelectCharacterKey> SelectCharacterVector;
template void SelectCharacterVector::push_back(const th123::SelectCharacterKey &);
template SelectCharacterVector::iterator SelectCharacterVector::insert(
    SelectCharacterVector::iterator, const th123::SelectCharacterKey &);
template void SelectCharacterVector::_Insert_n(SelectCharacterVector::iterator,
    SelectCharacterVector::size_type, const th123::SelectCharacterKey &);
