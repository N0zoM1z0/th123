#include "CharacterObjectConstruction.hpp"

namespace th123 {
namespace construction {

void AttackObject::adopt_parent(AttackObject *parent)
{
    parent_174 = parent;
    parent->children_178.push_back(this);
}

} // namespace construction
} // namespace th123
