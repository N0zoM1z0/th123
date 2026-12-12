#include <map>
#include <vector>

// The native sky table maps a signed stage key to a byte-vector weather row.
// Instantiate the actual VC8 tree insertion, including allocation and balancing.
typedef std::map<signed char, std::vector<unsigned char> > WeatherMap;
typedef WeatherMap::_Mybase WeatherTree;
template std::pair<WeatherMap::iterator, bool> WeatherTree::insert(const WeatherMap::value_type &);
