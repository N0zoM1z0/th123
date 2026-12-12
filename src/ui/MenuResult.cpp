#include "ResultMenu.hpp"

#include "config/ScoreData.hpp"
#include "input/InputManager.hpp"

#include <cstring>

extern "C" const char menu_result_design_path[];
extern "C" th123::CInputManager *g_active_menu_input;

namespace th123 {
void render_menu_cursor(float,float,float);

CMenuResult::CMenuResult()
    : texture_004(0)
{
    g_scene_mode = 22;
    design_157c.load(menu_result_design_path);
    design_157c.bind_object_alt(&selection_15b0, 100);
    selection_15b0->enabled = true;

    available_characters_09c.clear();
    int character=15;
    available_characters_09c.append(character);
    if(get_score_data()->primary_available_1c[16]) {
        character=16;
        available_characters_09c.append(character);
    }
    if(get_score_data()->primary_available_1c[17]) {
        character=17;
        available_characters_09c.append(character);
    }

    character_count_0ac = available_characters_09c.size();
    if (available_characters_09c.begin == 0 ||
        available_characters_09c.size() == 0)
        _invalid_parameter_noinfo();
    selected_character_0c4 = available_characters_09c.begin[0];

    if(g_active_menu_input)
        character_cursor_0b0.input_counter=&g_active_menu_input->hold.horizontal;
    else
        character_cursor_0b0.input_counter=0;
    character_cursor_0b0.item_count = character_count_0ac;
    character_cursor_0b0.selection = 0;
    character_cursor_0b0.window_start = 0;
    character_cursor_0b0.page_size = 0;

    std::memset(initialized_1568, 0, sizeof(initialized_1568));
    guide_15cc.load(11);
    guide_15cc.visible = true;
    refresh_selected_character();
}

CMenuResult::~CMenuResult()
{
    g_title_resource_manager.release_title_resource_handle(texture_004);

    ResultList *list = results_0c8;
    int count = 20;
    do {
        list->clear_entries();
        ++list;
        --count;
    } while (count != 0);

    design_157c.virtual_cleanup();
}

bool CMenuResult::update()
{
    if (results_0c8[selected_character_0c4].entry_count() == 0)
        return false;
    return update_active();
}

void CMenuResult::render()
{
    if (texture_004 != 0)
        character_sprite_008.render(-64.0f, 0.0f);

    const float x = selection_15b0->x + 64.0;
    const float y = selection_15b0->y;
    render_menu_cursor(
        x,
        y + static_cast<float>(
                result_cursor_15b8.selection - result_cursor_15b8.window_start) *
                16.0,
        512.0f);

    unsigned int row = 0;
    do {
        unsigned int index = result_cursor_15b8.window_start + row;
        results_0c8[selected_character_0c4].render_row(
            x,
            static_cast<float>(y + static_cast<float>(row) * 16.0),
            index);
        ++row;
    } while (row < 16);

    design_157c.render();
    guide_15cc.render();
}

} // namespace th123
