#pragma once

#include "engine/TextureHandleValue.hpp"

#include <deque>
#include <map>
#include <vector>

namespace th123 {

struct PatGroup;
typedef DesignTextureHandle PatTextureHandle;

void __cdecl load_fighter_pat(const char *character, signed char palette,
                             std::map<int, PatGroup *> &lookup,
                             std::deque<PatGroup> &groups,
                             std::vector<PatTextureHandle> &textures);

void __cdecl load_common_fighter_pat();

} // namespace th123
