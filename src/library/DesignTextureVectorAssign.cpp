#include "engine/TextureHandleValue.hpp"
#include <vector>

typedef std::vector<th123::DesignTextureHandle> DesignTextureVector;

// Preserve the real checked erase and fill boundaries in the CIL caller.
extern template DesignTextureVector::iterator DesignTextureVector::erase(
    DesignTextureVector::iterator, DesignTextureVector::iterator);
extern template void DesignTextureVector::_Insert_n(DesignTextureVector::iterator,
    DesignTextureVector::size_type, const th123::DesignTextureHandle &);

template void DesignTextureVector::_Assign_n(DesignTextureVector::size_type,
    const th123::DesignTextureHandle &);
