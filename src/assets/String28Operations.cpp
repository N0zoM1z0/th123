#include "String28.hpp"

// VC8 requires the provider TU to omit the consumer's suppression declarations.

template std::basic_string<char> &std::basic_string<char>::assign(
    const char *, std::basic_string<char>::size_type);
template std::basic_string<char> &std::basic_string<char>::append(
    const char *, std::basic_string<char>::size_type);
template std::basic_string<char>::~basic_string();
template const char *std::string::c_str() const;
template int std::basic_string<char>::compare(
    std::basic_string<char>::size_type, std::basic_string<char>::size_type,
    const char *, std::basic_string<char>::size_type) const;
template std::string &std::string::assign(
    const std::string &, std::string::size_type, std::string::size_type);
template std::string &std::string::append(
    const std::string &, std::string::size_type, std::string::size_type);

template std::string std::operator+(const char *,const std::string &);
