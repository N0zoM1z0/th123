#include "FighterPatLoading.hpp"
#include "PatResourceContracts.hpp"
#include "assets/TextureManagerLifetime.hpp"

extern template void std::deque<th123::PatGroup>::_Tidy();

namespace th123 {
extern std::vector<PatTextureHandle> g_common_fighter_pat_textures;
extern std::deque<PatGroup> g_common_fighter_pat_groups;
extern std::map<int, PatGroup *> g_common_fighter_pat_lookup;

void __cdecl release_common_fighter_pat()
{
    for (unsigned i = 0; i < g_common_fighter_pat_textures.size(); ++i)
        g_texture_manager.release(g_common_fighter_pat_textures[i]);
    g_common_fighter_pat_textures.clear();
    g_common_fighter_pat_groups.clear();
    g_common_fighter_pat_lookup.clear();
}
}
