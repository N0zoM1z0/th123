#include "ui/DesignBaseLifetime.hpp"

// The design loader inserts its ID-to-object pairs through this SDK family.
typedef std::_Tree<std::_Tmap_traits<unsigned int, th123::UiDesignObject *,
    std::less<unsigned int>, std::allocator<std::pair<const unsigned int, th123::UiDesignObject *> >,
    false> > DesignObjectTree;
template std::pair<DesignObjectTree::iterator, bool> DesignObjectTree::insert(
    const DesignObjectTree::value_type &);
