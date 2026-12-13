#include "engine/TextureHandleValue.hpp"
#include <vector>

typedef std::vector<th123::DesignTextureHandle> DesignTextureVector;

template DesignTextureVector::iterator DesignTextureVector::erase(
    DesignTextureVector::iterator, DesignTextureVector::iterator);
template void DesignTextureVector::_Insert_n(DesignTextureVector::iterator,
    DesignTextureVector::size_type, const th123::DesignTextureHandle &);
