#include "SpellData.hpp"
namespace th123 {
void SpellDataOwner::return_spell_record_id(short record_id)
{
    selection_ids_34.push_front(record_id);
}
}
