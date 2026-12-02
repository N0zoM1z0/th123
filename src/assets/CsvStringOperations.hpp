#pragma once

#include "CsvReader.hpp"

// These genuine VC8 members keep the public boundaries observed in the stream
// parser. The provider TU contains their ordinary SDK template definitions.
extern template std::string::iterator std::string::end();
extern template std::string::iterator std::string::insert(std::string::iterator, char);
extern template void std::deque<std::string>::push_back(const std::string &);
extern template void std::deque<std::string>::_Tidy();
extern template void std::deque<th123::CsvReader::Row>::_Tidy();
