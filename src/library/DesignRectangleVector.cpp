#include "ui/DesignTextureRectangle.hpp"

using th123::DesignTextureRectangle;
using th123::DesignTextureRectangles;

template DesignTextureRectangle *std::_Allocate<DesignTextureRectangle>(
    std::size_t, DesignTextureRectangle *);
template void std::_Uninit_fill_n(DesignTextureRectangle *, unsigned,
    const DesignTextureRectangle &, std::allocator<DesignTextureRectangle> &,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
template void DesignTextureRectangles::_Tidy();
