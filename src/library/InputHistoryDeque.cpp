#include <deque>
// Native checked short history queue uses the SDK's count insertion and
// assignment operations, not a bespoke replacement container.
template void std::deque<short>::_Assign_n(std::deque<short>::size_type, const short &);
template void std::deque<short>::_Insert_n(std::deque<short>::iterator, std::deque<short>::size_type, const short &);
