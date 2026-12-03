#include "TextureManagerLifetime.hpp"

// Constructor unwind calls the shared vector destructor with its normal
// receiver. The separate lifetime TU sees the SDK definition and inlines
// the same operation in the normal destructor.
extern template std::vector<unsigned>::~vector();

template <class T> CHandleManager<T>::CHandleManager()
{
    generation = 0;
}

TextureManager::TextureManager()
{
    for (unsigned stage = 0; stage != 8; ++stage)
        cached_handles[stage] = 0;
}

TextureManager g_texture_manager;
