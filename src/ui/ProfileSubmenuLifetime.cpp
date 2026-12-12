#include "ui/ProfileSubmenus.hpp"

namespace th123 {

CProfileCharacterSelect::~CProfileCharacterSelect()
{
    for(int i=0;i<item_count_f0c;++i)
        g_title_resource_manager.release_title_resource_handle(icon_handles_13c[i]);
    g_title_resource_manager.release_title_resource_handle(texture_04);
    design_db4.virtual_cleanup();
}

CProfileKeyConfig::~CProfileKeyConfig()
{
    g_title_resource_manager.release_title_resource_handle(texture_3c);
    g_title_resource_manager.release_title_resource_handle(texture_e4);
    design_08.virtual_cleanup();
}

} // namespace th123
