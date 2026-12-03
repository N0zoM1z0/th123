#include <deque>

// The VC8 SDK emits the assignment and its checked iterator copy, erase and
// range-insertion helpers from this instantiation. Mutable and const iterator
// entry points can share a native address when their emitted bodies agree.
template std::deque<short> &std::deque<short>::operator=(const std::deque<short> &);
