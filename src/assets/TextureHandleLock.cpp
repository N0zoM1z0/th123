#include "TextureHandleLock.hpp"

TextureHandleLock::~TextureHandleLock()
{
    th123::LeaveCriticalSection(&lock_->section);
}
