#include "String28.hpp"

// Strings allocate characters, deque blocks store strings, and the deque map
// stores pointers to those blocks. The SDK also emits their bad_alloc support.
template char *std::_Allocate<char>(std::size_t, char *);
template std::string *std::_Allocate<std::string>(
    std::size_t, std::string *);
template std::string **std::_Allocate<std::string *>(
    std::size_t, std::string **);
