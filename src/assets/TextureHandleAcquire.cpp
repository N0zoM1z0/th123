#include "TextureTokenManager.hpp"

// Preserve the shared checked-list erase entry used by the allocator.
extern template std::list<unsigned>::iterator std::list<unsigned>::erase(
    std::list<unsigned>::iterator);

namespace th123 {

struct ScopedTokenSection {
    CriticalSectionWrapper *section;
    explicit ScopedTokenSection(CriticalSectionWrapper &lock) : section(&lock)
    {
        EnterCriticalSection(&section->critical_section_04);
    }
    ~ScopedTokenSection() { LeaveCriticalSection(&section->critical_section_04); }
};

void **TextureTokenManager::acquire(ResourceHandleToken &token)
{
    ScopedTokenSection guard(lock_48);
    unsigned slot;
    if (free_slots_38.empty()) {
        slot = cells_04.size();
        if (++generation_44 > 0xffff)
            generation_44 = 1;
        token.slot_00 = static_cast<unsigned short>(slot);
        token.generation_02 = static_cast<unsigned short>(generation_44);
        void *cell = 0;
        cells_04.push_back(cell);
        slots_18.push_back(&cells_04.back());
        generations_28.push_back(token.generation_02);
    } else {
        slot = free_slots_38.back();
        if (++generation_44 > 0xffff)
            generation_44 = 1;
        token.slot_00 = static_cast<unsigned short>(slot);
        token.generation_02 = static_cast<unsigned short>(generation_44);
        free_slots_38.pop_back();
        generations_28[slot] = token.generation_02;
    }
    return slots_18.at(slot);
}

} // namespace th123
