#include "ui/ProfileDeckEdit.hpp"
#include "ui/UiPrimitives.hpp"
#include "ui/ProfileUiInfrastructure.hpp"
#include "ui/ProfileMenu.hpp"
#include "engine/RenderModeManager.hpp"
#include <map>
#include <deque>

namespace th123 {
extern unsigned g_spell_texture_upload_state;
extern unsigned g_spell_texture_load_state;
struct ProfileFooterMemberView { void render_profile_menu_footer(); };
void __cdecl render_menu_cursor(float,float,float);
template<class T> static T &deck_render_field(void *object, unsigned offset)
{
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(object) + offset);
}
#define DECK_INDEX(index) filtered_49c[index]

void CProfileDeckEdit::render()
{
    CSprite sprite;
    // Narrow the name length to float before the double-precision scale calculation.
    deck_render_field<float>(objects_44[0], 8) = static_cast<float>(
        (cursor_4b4.selection - cursor_4b4.window_start) * 16.0);
    objects_44[18]->enabled = total_4b1 != 20;
    objects_44[19]->enabled = !objects_44[18]->enabled;
    stand_0c->render(-64.0f,0.0f);
    if(flags_4f0[4])
        render_menu_cursor(32.0f,114.0f,384.0f);
    else
        render_menu_cursor(static_cast<float>(objects_44[0]->x+8.0),
            static_cast<float>(objects_44[0]->y+deck_render_field<float>(objects_44[0],8)),384.0f);
    render_profile_player_slot(player_04,0.0f,0.0f);
    mood_tile_39c.render(246.0f,106.0f,cursor_4dc.selection,0);
    float grid_x = static_cast<float>(objects_44[2]->x + 304.0 - 128.0);
    float grid_y = static_cast<float>(objects_44[2]->y + 64.0 + 2.0);
    ProfileDeckCountMap::iterator count;
    count = active_counts_468->begin();
    int pending = 0;
    int drawn = 0;
    while ((count != active_counts_468->end() || pending > 0) && drawn < 40) {
        if (pending == 0) {
            pending = count->second;
            if (pending != 0) {
                sprite.set_texture(
                    reinterpret_cast<SpellDataOwner *>(&resources_440)->find_local_then_common_spell_record(count->first)->card_texture_handle_58,
                    0, 0, g_spell_texture_upload_state, g_spell_texture_load_state);
                sprite.scale_x_88 = 0.5f;
                sprite.scale_y_8c = 0.5f;
            }
            ++count;
            if (pending == 0)
                continue;
        }
        float x = static_cast<float>(static_cast<float>(drawn % 10) *
            static_cast<float>((g_spell_texture_upload_state >> 1) + 4) + grid_x);
        float y = static_cast<float>(static_cast<float>((g_spell_texture_load_state >> 1) + 6) *
            (drawn / 10) + grid_y + 128.0 + 2.0);
        if (drawn >= 33) {
            unsigned color = (static_cast<unsigned>(39 - drawn) * 0x28000000u) | 0x00FFFFFFu;
            CSpriteBase &base = sprite;
            base.vertices_08[0].color = base.vertices_08[1].color =
                base.vertices_08[2].color = base.vertices_08[3].color = color;
        }
        sprite.render(x, y);
        ++drawn;
        --pending;
    }
    design_10.render();
    if (common_tree_464 == 0)
        _invalid_parameter_noinfo();
    for (int row = 0; row < 15 && row + cursor_4b4.window_start < static_cast<int>(filtered_49c.size()); ++row) {
        float x = static_cast<float>(objects_44[0]->x + 16.0);
        float y = static_cast<float>(static_cast<float>(row) * 16.0 + objects_44[0]->y);
        int available = available_count_for_index_448df0(cursor_4b4.window_start + row);
        if (available != 0) {
            sprite.set_texture(
                DECK_INDEX(cursor_4b4.window_start + row)->second.batch_texture_handle_54,
                0, DECK_INDEX(cursor_4b4.window_start + row)->second.value_5c,300,16);
            const double scale=__min(1.0,189.0/(static_cast<float>(DECK_INDEX(cursor_4b4.window_start+row)->second.name_00.size())*7.0));
            g_render_mode_manager.set_mode(2);
            sprite.scale_x_88=static_cast<float>(scale);
            sprite.scale_y_8c=1.0f;
            sprite.render(x,y);
            g_render_mode_manager.set_mode(1);
        } else {
            sprite.set_texture(texture_258,0,160,160,16);
            sprite.scale_x_88=1.0f;
            sprite.scale_y_8c=1.0f;
            sprite.render(x,y);
        }
        int owned = 0;
        count = active_counts_468->find(
            static_cast<short>(static_cast<unsigned short>(DECK_INDEX(cursor_4b4.window_start + row)->first)));
        if (count != active_counts_468->end())
            owned = count->second;
        const int highlight = cursor_4b4.window_start + row == cursor_4b4.selection && flags_4f0[3] != 0;
        tile_25c.render(
            static_cast<float>(objects_44[1]->x + 40.0 + 21.0), y,
            highlight,
            available % 10);
        tile_25c.render(
            static_cast<float>(objects_44[1]->x + 40.0 + 14.0), y,
            (cursor_4b4.window_start + row == cursor_4b4.selection && flags_4f0[3] != 0),
            (available / 10)%10);
        tile_25c.render(static_cast<float>(objects_44[1]->x+40.0),y, (cursor_4b4.window_start+row==cursor_4b4.selection && flags_4f0[3]!=0)+2,available/100);
        tile_25c.render(
            static_cast<float>(objects_44[1]->x + 40.0 - 7.0), y,
            cursor_4b4.window_start + row == cursor_4b4.selection && flags_4f0[3] != 0,
            owned);
    }
    if (available_count_for_index_448df0(cursor_4b4.selection) != 0) {
        sprite.set_texture(
            DECK_INDEX(cursor_4b4.selection)->second.batch_texture_handle_54,
            0,DECK_INDEX(cursor_4b4.selection)->second.value_5c,300,16);
        const double scale=__min(1.0,231.0/(static_cast<float>(DECK_INDEX(cursor_4b4.selection)->second.name_00.size())*7.0));
        g_render_mode_manager.set_mode(2);
        sprite.scale_x_88=static_cast<float>(scale);
        sprite.scale_y_8c=1.0f;
        sprite.render(static_cast<float>(grid_x+56.0),static_cast<float>(grid_y+4.0));
        g_render_mode_manager.set_mode(1);
        if (DECK_INDEX(cursor_4b4.selection)->second.card_texture_handle_58 != 0)
            sprite_1c4.render(grid_x, grid_y);
        sprite_98.render(grid_x, grid_y);
    }
    sprite_304.render(0.0f, 0.0f);
    reinterpret_cast<ProfileFooterMemberView *>(this)->render_profile_menu_footer();
    for (int index = 0; index < 5; ++index)
        guides_4f8[index].render();
}
#undef DECK_INDEX
} // namespace th123
