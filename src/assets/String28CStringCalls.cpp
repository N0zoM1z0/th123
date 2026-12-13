#include "String28.hpp"

// The scene color command uses the unsized SDK overloads. Each measures
// the C-string length, then calls the shared, length-taking member.
extern template std::string &std::string::append(
    const char *, std::string::size_type);
extern template std::string &std::string::assign(
    const char *, std::string::size_type);

template std::string &std::string::append(const char *);
template std::string &std::string::assign(const char *);
