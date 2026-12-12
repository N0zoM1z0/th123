#pragma once
#include "battle/ScenarioData.hpp"
#include "assets/TextFontOwner.hpp"
#include "ScenarioSpriteLayerOwner.hpp"

namespace th123 {

// The TH123 native scene has an additional 0x320-byte sprite/list owner
// before its three strings, and its command registry starts at 0x36c.
struct ScenarioPendingOwner {
    int character_key_00;
    unsigned char fighter_option_04, fighter_option_05, fighter_category_06, unknown_07;
    std::deque<short> pending_08;
    void *transition_link_1c;
    ~ScenarioPendingOwner();
};

// Constructor-facing TH123 layout. Older scene method views are not yet
// unified with this owner; do not use their 0x524 allocation size here.
struct ScenarioNativeLifetime {
    ScenarioNativeLifetime();
    ~ScenarioNativeLifetime();
    bool load_page(const char *path);
    void reset_runtime();
    signed char advance_until_ready_454f10();
    unsigned char select_label(std::string label);
    void trim_text_layers();
    void rebuild_text(std::string *text);
    void install_character(std::string name, std::string text, int slot, int x, int y, unsigned char red, unsigned char green, unsigned char blue);
    void update_list(std::list<ScenarioRenderEntry9C> *entries);
    virtual void configure(CInputManager *);
    virtual void clear_runtime();
    virtual signed char update();
    virtual void render();

    SystemEffectManager< ::SystemEffectObject> system_effects_004;
    CInputManager *input_064;
    TextFontOwner194 font_068;
    TextFontConfig128 config_1fc;
    int field_324;
    float window_x_328, window_y_32c;
    int window_width_330, window_state_334;
    unsigned window_color_338;
    std::map<std::string,ScenarioTextEntryDC> text_entries_33c;
    std::list<ScenarioRenderEntry9C> render_entries_348;
    std::list<ScenarioRenderEntry9C> render_entries_354;
    std::list<ScenarioRenderEntry9C> render_entries_360;
    CScript script_36c;
    ScenarioResultResource result_3a0;
    ScenarioSpriteLayerOwner layers_4c8;
    std::string string_7e8,string_804,string_820;
    int balloon_slot_83c;
    unsigned char state_840, state_841, state_842, state_843, state_844, state_845;
    unsigned char unknown_846[2];
    int field_848,field_84c,field_850,field_854;
    ScenarioPendingOwner pending_858;
};
typedef char CheckScenarioMap[offsetof(ScenarioNativeLifetime,text_entries_33c)==0x33c?1:-1];
typedef char CheckScenarioScript[offsetof(ScenarioNativeLifetime,script_36c)==0x36c?1:-1];
typedef char CheckScenarioResult[offsetof(ScenarioNativeLifetime,result_3a0)==0x3a0?1:-1];
typedef char CheckScenarioLayer[offsetof(ScenarioNativeLifetime,layers_4c8)==0x4c8?1:-1];
typedef char CheckScenarioString[offsetof(ScenarioNativeLifetime,string_7e8)==0x7e8?1:-1];
typedef char CheckScenarioPending[offsetof(ScenarioNativeLifetime,pending_858)==0x858?1:-1];

typedef char CheckScenarioExtent[sizeof(ScenarioNativeLifetime)==0x878?1:-1];

}
