#include <list>

// The native token recycler calls these two SDK members out of line.
typedef std::list<unsigned> ResourceFreeSlots;
template void ResourceFreeSlots::_Incsize(ResourceFreeSlots::size_type);
template ResourceFreeSlots::_Nodeptr ResourceFreeSlots::_Buynode(
    ResourceFreeSlots::_Nodeptr, ResourceFreeSlots::_Nodeptr, const unsigned &);
