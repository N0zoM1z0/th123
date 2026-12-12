#include "NativeFighterSlotContext.hpp"

extern template void std::list<th123::FighterPhaseObjectView *>::push_back(th123::FighterPhaseObjectView * const &);

namespace th123 {
FighterPhaseObjectView *NativeFighterSlotContext::get_slot(unsigned slot)
{
    return owned_28[slot];
}
unsigned char NativeFighterSlotContext::slot_active(unsigned slot)
{
    return active_38[slot];
}
void NativeFighterSlotContext::swap_slots(unsigned first, unsigned second)
{
    FighterPhaseObjectView *old = owned_28[first];
    owned_28[first] = owned_28[second];
    owned_28[second] = old;
    unsigned char other_active = active_38[second];
    unsigned char old_active = active_38[first];
    active_38[first] = other_active;
    active_38[second] = old_active;
}
void NativeFighterSlotContext::release_slot(unsigned slot)
{
    if(slot<=3 && owned_28[slot]!=0) {
        FighterPhaseObjectView *&owned=owned_28[slot];
        active_38[slot]=0;
        rebuild_active_slots();
        released_4c.push_back(owned);
        owned=0;
        SetEvent(done_24);
    }
}
bool NativeFighterSlotContext::activate_slot(unsigned slot)
{
    if (active_38[slot])
        return true;
    if (owned_28[slot]) {
        active_38[slot]=1;
        rebuild_active_slots();
        return true;
    }
    return false;
}
}
