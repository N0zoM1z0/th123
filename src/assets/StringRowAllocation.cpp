#include "String28.hpp"

// Deque blocks store strings; the deque map stores pointers to those blocks.
// The SDK instantiations also emit the bad_alloc exception support they use.
template std::string *std::_Allocate<std::string>(
    std::size_t, std::string *);
template std::string **std::_Allocate<std::string *>(
    std::size_t, std::string **);
