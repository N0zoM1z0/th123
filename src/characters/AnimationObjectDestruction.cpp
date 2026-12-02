#include "CharacterObjectConstruction.hpp"
#include "battle/AnimationAuxiliarySprite.hpp"

namespace th123 {
namespace construction {

AnimationObject::~AnimationObject()
{
    if (auxiliary_154) {
        delete auxiliary_154;
        auxiliary_154 = 0;
    }
}

} // namespace construction
} // namespace th123
