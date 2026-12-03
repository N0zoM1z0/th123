#include "String28.hpp"
#include <deque>

// Real checked-string placement construction and row insertion from the SDK.
template void std::_Construct<std::string, std::string>(
    std::string *, const std::string &);
template void std::deque<std::string>::push_back(const std::string &);
