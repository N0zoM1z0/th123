#include <list>

// The native token allocator and recycler retain these checked SDK calls.
typedef std::list<unsigned> ResourceFreeSlots;
template void ResourceFreeSlots::_Incsize(ResourceFreeSlots::size_type);
template ResourceFreeSlots::_Nodeptr ResourceFreeSlots::_Buynode(
    ResourceFreeSlots::_Nodeptr, ResourceFreeSlots::_Nodeptr, const unsigned &);
template ResourceFreeSlots::iterator ResourceFreeSlots::erase(ResourceFreeSlots::iterator);
