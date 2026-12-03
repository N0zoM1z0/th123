#include "String28.hpp"

// VC8 requires the provider TU to omit the consumer's suppression declarations.

template std::basic_string<char> &std::basic_string<char>::assign(
    const char *, std::basic_string<char>::size_type);
template std::basic_string<char> &std::basic_string<char>::append(
    const char *, std::basic_string<char>::size_type);
template std::basic_string<char>::~basic_string();
template int std::basic_string<char>::compare(
    std::basic_string<char>::size_type, std::basic_string<char>::size_type,
    const char *, std::basic_string<char>::size_type) const;
