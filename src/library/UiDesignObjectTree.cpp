// Ordinary SDK instantiation preserves the checked iterator/key boundary
// for the genuine CIL caller. The linked member is the verified owner.
#include "ui/DesignBaseLifetime.hpp"

typedef std::_Tree<std::_Tmap_traits<unsigned int, th123::UiDesignObject *,
    std::less<unsigned int>, std::allocator<std::pair<const unsigned int, th123::UiDesignObject *> >,
    false> > DesignObjectTree;
template DesignObjectTree::iterator DesignObjectTree::find(const unsigned int &);
