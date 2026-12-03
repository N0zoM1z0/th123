#include <deque>

// The checked VC8 copy constructor rolls back a partial range insertion.
template std::deque<short>::deque(const std::deque<short> &);
