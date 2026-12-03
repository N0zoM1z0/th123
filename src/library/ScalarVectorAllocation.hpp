#pragma once
#include <vector>

// Keep the native shared four-byte allocation boundary visible to the VC8
// optimizer; the SDK allocator wrapper can still inline into insertion.
extern template unsigned *std::_Allocate<unsigned>(std::size_t, unsigned *);
