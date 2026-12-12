#include <vector>

// Native weather table rows are checked VC8 vectors of bytes.
typedef std::vector<unsigned char> WeatherRow;
template WeatherRow::vector(const WeatherRow &);
template void WeatherRow::_Insert_n(WeatherRow::iterator, WeatherRow::size_type, const unsigned char &);
