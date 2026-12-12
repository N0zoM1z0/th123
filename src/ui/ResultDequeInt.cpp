#include <deque>
template int &std::deque<int>::operator[](std::deque<int>::size_type);
template void std::deque<int>::push_back(const int &);
template void std::deque<int>::_Growmap(std::deque<int>::size_type);
