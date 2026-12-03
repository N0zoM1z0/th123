#include "TextureManagerLifetime.hpp"

template <class T> CHandleManager<T>::~CHandleManager()
{
}

template CHandleManager<IDirect3DTexture9 *>::~CHandleManager();
