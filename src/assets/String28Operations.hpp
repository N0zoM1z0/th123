#pragma once

#include "String28.hpp"

// These owning-string members are supplied by String28Operations.cpp. VC8's
// extern-template extension preserves the real member-call boundaries.
extern template std::basic_string<char> &std::basic_string<char>::assign(
    const char *, std::basic_string<char>::size_type);
extern template std::basic_string<char> &std::basic_string<char>::append(
    const char *, std::basic_string<char>::size_type);
