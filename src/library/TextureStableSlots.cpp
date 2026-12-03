#include <vector>

// Stable cells are pointers into the texture manager's owning deque.
// Instantiating checked access emits the SDK's vector range-error owner.
typedef std::vector<void **> TextureStableSlots;
template void **&TextureStableSlots::at(TextureStableSlots::size_type);
