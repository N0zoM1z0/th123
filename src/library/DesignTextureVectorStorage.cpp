#include "engine/TextureHandleValue.hpp"
#include <vector>

typedef th123::DesignTextureHandle Handle;
typedef std::allocator<Handle> Allocator;
typedef std::vector<Handle> DesignTextureVector;

// These checked allocator algorithms are called out of line by vector fill
// insertion, both directly and through the vector's storage helpers.
extern template Handle *std::_Uninit_copy(Handle *, Handle *, Handle *, Allocator &,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
extern template void std::_Uninit_fill_n(Handle *, unsigned, const Handle &, Allocator &,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

template Handle *DesignTextureVector::_Umove<Handle *>(Handle *, Handle *, Handle *);
template Handle *DesignTextureVector::_Ufill(Handle *, unsigned, const Handle &);

