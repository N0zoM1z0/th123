#include "ui/ProfileSubmenus.hpp"

namespace th123 {
void __cdecl render_menu_cursor(float,float,float);
void CProfileCharacterSelect::render()
{
    if (texture_04 != 0)
        stand_08.render(-64.0f, 0.0f);
    if (row_e50.selection > last_full_row_f10) {
        render_menu_cursor(items_de8[20]->x,
            static_cast<float>(items_de8[20]->y + 5.0), 256.0f);
    } else {
        render_menu_cursor(items_de8[3 * row_e50.selection + column_e3c.selection]->x,
            static_cast<float>(items_de8[3 * row_e50.selection + column_e3c.selection]->y + 5.0), 256.0f);
    }
    for(int i=0;i<item_count_f0c;++i)
        icons_190[i].render(items_de8[i]->x,items_de8[i]->y);
    design_db4.render();
    render_profile_player_slot(player_9c,0.0f,0.0f);
    guide_e64.render();
}
}
