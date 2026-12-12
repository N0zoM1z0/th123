#include "battle/ScenarioData.hpp"
#include <utility>
#include <map>

typedef std::pair<std::string, th123::ScenarioTextEntryDC> MutableTextPair;
typedef std::pair<const std::string, th123::ScenarioTextEntryDC> TextPair;
typedef std::map<std::string, th123::ScenarioTextEntryDC> TextMap;

template MutableTextPair::pair(const std::string &, const th123::ScenarioTextEntryDC &);
template TextPair::pair(const TextPair &);
typedef TextMap::_Mybase TextTree;
template std::pair<TextMap::iterator, bool> TextTree::insert(const TextMap::value_type &);
