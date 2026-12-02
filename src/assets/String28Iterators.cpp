#include "String28.hpp"

// The real offset/count erase provider retains its observed public boundary.
extern template std::string &std::string::erase(
    std::string::size_type, std::string::size_type);

template std::string::iterator std::string::end();
template std::string::iterator std::string::erase(
    std::string::iterator, std::string::iterator);

// These normal SDK providers preserve the two real calls in iterator insert.
extern template std::string &std::string::insert(
    std::string::size_type, std::string::size_type, char);
extern template std::_String_const_iterator<char, std::char_traits<char>, std::allocator<char> > &
std::_String_const_iterator<char, std::char_traits<char>, std::allocator<char> >::operator+=(int);
template std::string::iterator std::string::insert(std::string::iterator, char);
