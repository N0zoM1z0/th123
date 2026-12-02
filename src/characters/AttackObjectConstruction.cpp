#include "CharacterObjectConstruction.hpp"

#include <cstring>

namespace th123 {
namespace construction {

AttackObject::AttackObject()
{
    std::memset(reset_words_320, 0, sizeof(reset_words_320));
    flag_1cb = 0;
    flag_1cc = 0;
    field_348 = 0;
    pointer_1c0 = 0;
    owned_1b0 = 0;
    field_190 = 0;
    field_194 = 0;
    field_196 = 0;
    flag_1a0 = 0;
    flag_1a1 = 0;
    field_188 = 0;
    index_18c = -1;
    flag_1ac = 1;
    owner_168 = 0;
    related_16c = 0;
    related_170 = 0;
    parent_174 = 0;
}

} // namespace construction
} // namespace th123
