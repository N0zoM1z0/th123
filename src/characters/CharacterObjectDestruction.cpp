#include "CharacterObjectConstruction.hpp"
#include "battle/SecondaryAnimationRender.hpp"

namespace th123 {
namespace construction {

CharacterObject::~CharacterObject()
{
    if (copied_words_35c) {
        delete[] copied_words_35c;
        copied_words_35c = 0;
    }
    if (renderer_354) {
        delete renderer_354;
        renderer_354 = 0;
    }
}

} // namespace construction
} // namespace th123
