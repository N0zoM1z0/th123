#include "String28.hpp"
#include <deque>

// Real checked-string placement construction and deque operations from the SDK.
template void std::_Construct<std::string, std::string>(
    std::string *, const std::string &);
template void std::deque<std::string>::push_back(const std::string &);
template void std::deque<std::string>::push_front(const std::string &);
template void std::deque<std::string>::pop_front();
template void std::deque<std::string>::pop_back();
