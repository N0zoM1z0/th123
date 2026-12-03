#include <list>

// Use the real VC8 list size check. Its native exception frame is produced
// by LTCG, unlike the ordinary COFF list node and iterator operations.
template void std::list<unsigned>::_Incsize(std::list<unsigned>::size_type);
