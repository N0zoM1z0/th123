#include "library/ScalarVectorAllocation.hpp"

// The select constructor's variant/slot DWORD vectors use VC8's scalar path,
// separate from the element-wise character-key vector at +0x98.
typedef std::vector<unsigned int> SelectScalarValues;
template void SelectScalarValues::push_back(const unsigned int &);
template SelectScalarValues::iterator SelectScalarValues::insert(
    SelectScalarValues::iterator, const unsigned int &);
template void SelectScalarValues::_Insert_n(SelectScalarValues::iterator,
    SelectScalarValues::size_type, const unsigned int &);
template unsigned &SelectScalarValues::at(SelectScalarValues::size_type);
