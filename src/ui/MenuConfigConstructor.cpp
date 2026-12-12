// Native TH123 configuration menu and owned design resources.
#include "ui/Menu.hpp"
#include "MenuConfig.hpp"
#include "ui/DesignBaseLifetime.hpp"
#include "ui/Title.hpp"
#include "input/InputManager.hpp"
#include "assets/TextureManagerLifetime.hpp"
#include "config/GameConfig.hpp"
#define TH123_MIN(a,b) ((b)<(a)?(b):(a))
#define TH123_MAX(a,b) ((a)<(b)?(b):(a))
#define TH123_CLAMP(v,a,b) TH123_MAX(TH123_MIN((v),(b)),(a))
namespace th123 {
extern "C" CInputManager *g_active_menu_input;
static inline void bind_config_cursor(MenuCursorState &c,CInputManager *input,int count,bool vertical)
{
    if(input) c.input_counter=vertical ? &input->hold.vertical : &input->hold.horizontal;
    else c.input_counter=0;
    c.selection=0;c.window_start=0;c.item_count=count;c.page_size=0;
}
static inline void lookup_config_object(CDesignBase &design,UiDesignObject **object,int id)
{
    std::map<unsigned,UiDesignObject *>::iterator it=design.object_tree_20.find(id);
    if(it==design.object_tree_20.end()) *object=0;
    else *object=it->second;
}
CMenuConfig::CMenuConfig() : texture_b4(0)
{
    config_004 = reinterpret_cast<ConfigStateView *>(get_game_config());
    design_1e8.load("data/menu/config/config.dat");
    bind_config_cursor(primary_288,g_active_menu_input,8,true);
    for(int i=0;i<8;++i) {
        design_1e8.bind_object_alt(&items_224[i],i+100);
        items_224[i]->enabled=true;
    }
    for(int i=0;i<4;++i) {
        design_1e8.bind_object_alt(&option_objects_244[i],i+200);
        option_objects_244[i]->enabled=true;
    }
    for(int i=0;i<2;++i) {
        design_1e8.bind_object_alt(&window_objects_254[i+2],i+500);
        window_objects_254[i+2]->enabled=true;
    }
    for(int i=0;i<2;++i) {
        design_1e8.bind_object_alt(&option_toggle_objects_264[i],i+600);
        option_toggle_objects_264[i]->enabled=true;
    }
    for(int i=0;i<2;++i) {
        design_1e8.bind_object_alt(&option_toggle_objects_26c[i],i+700);
        option_toggle_objects_26c[i]->enabled=true;
    }
    for(int i=0;i<5;++i) {
        design_1e8.bind_object_alt(&replay_options_274[i],i+800);
        replay_options_274[i]->enabled=true;
    }
    lookup_config_object(design_1e8,&window_objects_254[0],300);
    window_objects_254[0]->enabled=true;
    lookup_config_object(design_1e8,&window_objects_254[1],400);
    window_objects_254[1]->enabled=true;
    texture_b4=g_texture_manager.load_texture(
        "data/menu/config/mater.bmp",&grid_width_1e0,&grid_height_1e4);
    sprites_b8[0].set_texture(texture_b4,0,0,
        grid_width_1e0*config_004->bgm_percent_68/100,grid_height_1e4);
    sprites_b8[1].set_texture(texture_b4,0,0,
        grid_width_1e0*config_004->se_percent_6c/100,grid_height_1e4);
    guide_008.load(20);
    guide_008.visible=true;
    option_b0=false;
    bind_config_cursor(secondary_29c,g_active_menu_input,4,false);
    secondary_29c.selection=TH123_CLAMP(config_004->option_64,0,3);
}
}
