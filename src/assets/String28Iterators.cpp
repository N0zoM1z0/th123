#include "String28.hpp"

// The real offset/count erase provider retains its observed public boundary.
extern template std::string &std::string::erase(
    std::string::size_type, std::string::size_type);

template std::string::iterator std::string::end();
template std::string::iterator std::string::erase(
    std::string::iterator, std::string::iterator);
