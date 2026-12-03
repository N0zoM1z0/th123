#pragma once

#include "TextureManagerLifetime.hpp"

// The native unwind action passes the saved address of a guard containing
// the polymorphic lock pointer, not a bare Win32 critical-section pointer.
class TextureHandleLock {
public:
    explicit TextureHandleLock(CCriticalSection &lock) : lock_(&lock)
    {
        th123::EnterCriticalSection(&lock_->section);
    }

    ~TextureHandleLock();

private:
    TextureHandleLock(const TextureHandleLock &);
    TextureHandleLock &operator=(const TextureHandleLock &);

    CCriticalSection *lock_;
};

typedef char TextureHandleLockSize[sizeof(TextureHandleLock) == 4 ? 1 : -1];
