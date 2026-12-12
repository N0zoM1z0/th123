#include "ResultMenu.hpp"

extern template void std::deque<std::string>::_Tidy();
extern template void std::deque<int>::_Tidy();
extern template void std::deque<short>::_Tidy();

namespace th123 {

ResultList::ResultList()
{
    field_ac = 0;
    field_a8 = 0;
}

} // namespace th123
