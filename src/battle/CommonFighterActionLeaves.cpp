#include "CommonFighterActionInitialization.hpp"

namespace th123 {

void __cdecl dispatch_indexed_event(unsigned index);

void CommonActionEntryView::dispatch_event(unsigned index)
{
    dispatch_indexed_event(index);
}

void CommonActionEntryView::copy_action_word_176_to_174()
{
    field_184 = field_186;
}

} // namespace th123
