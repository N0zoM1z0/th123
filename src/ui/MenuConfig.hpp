#pragma once
#include "Menu.hpp"
#include "GuideOverlay.hpp"
#include "MenuCursor.hpp"
#include "DesignBaseLifetime.hpp"
#include "UiPrimitives.hpp"
#include "engine/Sprite.hpp"
namespace th123 {
struct ConfigStateView {
    unsigned char reserved_00[0x64];
    int option_64,bgm_percent_68,se_percent_6c;
    unsigned char windowed_70;
    signed char option_71;
    unsigned char option_72;
    signed char replay_save_73;
};
class CMenuConfig : public Menu {
public:
    CMenuConfig();
    virtual ~CMenuConfig();
    virtual void unknown_menu_method();
    virtual bool update();
    virtual void render();
private:
    void update_secondary_for_primary(int);
    ConfigStateView *config_004;
    GuideOverlay guide_008;
    bool option_b0;
    DesignTextureHandle texture_b4;
    CSprite sprites_b8[2];
    unsigned grid_width_1e0;
    unsigned grid_height_1e4;
    CDesignBase design_1e8;
    unsigned char unknown_21c[8];
    UiDesignObject *items_224[8];
    UiDesignObject *option_objects_244[4];
    UiDesignObject *window_objects_254[4];
    UiDesignObject *option_toggle_objects_264[2];
    UiDesignObject *option_toggle_objects_26c[2];
    UiDesignObject *replay_options_274[5];
    MenuCursorState primary_288, secondary_29c;
};
typedef char CMenuConfigSize[sizeof(CMenuConfig)==0x2b0?1:-1];
}
