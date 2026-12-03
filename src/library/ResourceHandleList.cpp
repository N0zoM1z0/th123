#include <list>

// Checked SDK list operations for resource-handle lists.
template std::list<unsigned>::_Nodeptr std::list<unsigned>::_Buynode();
template std::list<unsigned>::_Nodeptr std::list<unsigned>::_Buynode(
    std::list<unsigned>::_Nodeptr, std::list<unsigned>::_Nodeptr, const unsigned &);
template std::list<unsigned>::iterator std::list<unsigned>::erase(
    std::list<unsigned>::iterator);
template void std::list<unsigned>::_Tidy();
