#include "FighterPatLoading.hpp"
#include "PatResourceContracts.hpp"

namespace th123 {

extern std::vector<PatTextureHandle> g_common_fighter_pat_textures;
extern std::deque<PatGroup> g_common_fighter_pat_groups;
extern std::map<int, PatGroup *> g_common_fighter_pat_lookup;

void __cdecl load_common_fighter_pat()
{
    load_fighter_pat("common", 0, g_common_fighter_pat_lookup,
                     g_common_fighter_pat_groups, g_common_fighter_pat_textures);
}

} // namespace th123
