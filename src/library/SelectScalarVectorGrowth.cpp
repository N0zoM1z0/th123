#include "ScalarVectorAllocation.hpp"

// Ordinary input leaves the CIL caller's checked fill-insert boundary intact.
typedef std::vector<unsigned> SelectScalarValues;
template void SelectScalarValues::_Insert_n(SelectScalarValues::iterator,
    SelectScalarValues::size_type, const unsigned &);
template unsigned &SelectScalarValues::at(SelectScalarValues::size_type);
