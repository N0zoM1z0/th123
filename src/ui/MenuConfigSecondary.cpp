#include "MenuConfig.hpp"
#include "ui/UiPrimitives.hpp"
#include "input/InputManager.hpp"
#define TH123_MIN(a,b) ((b)<(a)?(b):(a))
#define TH123_MAX(a,b) ((a)<(b)?(b):(a))
#define TH123_CLAMP(v,a,b) TH123_MAX(TH123_MIN((v),(b)),(a))

extern "C" th123::CInputManager *g_active_menu_input;

namespace th123 {
void CMenuConfig::update_secondary_for_primary(int primary)
{
    switch (primary) {
    case 0: {
        secondary_29c.bind_horizontal(g_active_menu_input, 4, 0);
        secondary_29c.selection = TH123_CLAMP(config_004->option_64, 0, 3);
        return;
    }
    case 1: {
        secondary_29c.bind_horizontal(g_active_menu_input, 21, 0);
        secondary_29c.selection = TH123_CLAMP(config_004->bgm_percent_68 / 5, 0, 20);
        sprites_b8[0].set_texture(
            texture_b4, 0, 0,
            static_cast<int>(grid_width_1e0 *
                static_cast<unsigned>(config_004->bgm_percent_68) / 100),
            grid_height_1e4);
        return;
    }
    case 2: {
        secondary_29c.bind_horizontal(g_active_menu_input, 21, 0);
        secondary_29c.selection = TH123_CLAMP(config_004->se_percent_6c / 5, 0, 20);
        sprites_b8[1].set_texture(
            texture_b4, 0, 0,
            static_cast<int>(grid_width_1e0 *
                static_cast<unsigned>(config_004->se_percent_6c) / 100),
            grid_height_1e4);
        return;
    }
    case 3:
        secondary_29c.bind_horizontal(g_active_menu_input, 2, 0);
        secondary_29c.selection = config_004->windowed_70;
        return;
    case 4:
        secondary_29c.bind_horizontal(g_active_menu_input, 2, 0);
        secondary_29c.selection = config_004->option_71;
        return;
    case 5:
        secondary_29c.bind_horizontal(g_active_menu_input,2,0);
        secondary_29c.selection=config_004->option_72;
        return;
    case 6:
        secondary_29c.bind_horizontal(g_active_menu_input,5,0);
        secondary_29c.selection=config_004->replay_save_73;
        return;
    default:
        return;
    }
}
}
