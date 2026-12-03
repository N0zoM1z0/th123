#include <deque>

// Real checked deque teardown for short queues and resource-handle queues.
template void std::deque<short>::_Tidy();
template void std::deque<unsigned>::_Tidy();
