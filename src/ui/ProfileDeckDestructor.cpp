#include "ProfileDeckEdit.hpp"
namespace th123 {
CProfileDeckEdit::~CProfileDeckEdit()
{
    g_title_resource_manager.release_title_resource_handle(texture_94);
    g_title_resource_manager.release_title_resource_handle(texture_258);
    g_title_resource_manager.release_title_resource_handle(texture_300);
    g_title_resource_manager.release_title_resource_handle(mood_texture_398);
    design_10.virtual_cleanup();
    reinterpret_cast<SpellDataOwner *>(&resources_440)->clear_spell_entries();
    ProfileDeckRefreshFacade refresh;
    refresh.clear_common_resources();
    refresh.reload_common_resources(255,96,96);
}
}
