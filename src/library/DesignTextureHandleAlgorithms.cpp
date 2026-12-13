#include "engine/TextureHandleValue.hpp"
#include <vector>

typedef th123::DesignTextureHandle Handle;
typedef std::allocator<Handle> Allocator;

template Handle *std::_Uninit_copy(Handle *, Handle *, Handle *, Allocator &,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
template void std::_Uninit_fill_n(Handle *, unsigned, const Handle &, Allocator &,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
template Handle *stdext::_Unchecked_move_backward(Handle *, Handle *, Handle *);
