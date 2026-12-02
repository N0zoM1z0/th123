#include "CharacterObjectConstruction.hpp"

namespace th123 {
namespace construction {

CharacterObject::CharacterObject()
    : CObjectBase(), AttackObject()
{
    copied_words_35c = 0;
    renderer_354 = 0;
    field_360 = 0;
    field_362 = 0;
    health_184 = 0;
    health_186 = 0;
}

CharacterObjectExBase::~CharacterObjectExBase() throw()
{
}

// The scalar deleting destructor is emitted by VC8 for the real virtual
// destructor/vtable above. No hand-written destroy thunk or ABI substitute.

} // namespace construction
} // namespace th123
