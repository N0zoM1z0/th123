#include "battle/ScenarioData.hpp"
#include "assets/TextFontOwner.hpp"

namespace th123 {

// The TH123 native scene has an additional 0x320-byte sprite/list owner
// before its three strings, and its command registry starts at 0x36c.
struct ScenarioSpriteLayerOwner {
    unsigned char storage_000[0x320];
    ScenarioSpriteLayerOwner();
    ~ScenarioSpriteLayerOwner();
    void initialize();
};

struct ScenarioPendingOwner {
    unsigned char unknown_00[8];
    std::deque<short> pending_08;
    ~ScenarioPendingOwner();
};

// Constructor-facing TH123 layout. Older scene method views are not yet
// unified with this owner; do not use their 0x524 allocation size here.
struct ScenarioNativeLifetime {
    ScenarioNativeLifetime();
    virtual void configure(CInputManager *);
    virtual void clear_runtime();
    virtual signed char update();
    virtual void render();

    SystemEffectManager< ::SystemEffectObject> system_effects_004;
    CInputManager *input_064;
    TextFontOwner194 font_068;
    TextFontConfig128 config_1fc;
    int field_324;
    unsigned char unknown_328[0x14];
    std::map<std::string,ScenarioTextEntryDC> text_entries_33c;
    std::list<ScenarioRenderEntry9C> render_entries_348;
    std::list<ScenarioRenderEntry9C> render_entries_354;
    std::list<ScenarioRenderEntry9C> render_entries_360;
    CScript script_36c;
    ScenarioResultResource result_3a0;
    ScenarioSpriteLayerOwner layers_4c8;
    std::string string_7e8,string_804,string_820;
    unsigned char unknown_83c[0x1c];
    ScenarioPendingOwner pending_858;
};
typedef char CheckScenarioMap[offsetof(ScenarioNativeLifetime,text_entries_33c)==0x33c?1:-1];
typedef char CheckScenarioScript[offsetof(ScenarioNativeLifetime,script_36c)==0x36c?1:-1];
typedef char CheckScenarioResult[offsetof(ScenarioNativeLifetime,result_3a0)==0x3a0?1:-1];
typedef char CheckScenarioLayer[offsetof(ScenarioNativeLifetime,layers_4c8)==0x4c8?1:-1];
typedef char CheckScenarioString[offsetof(ScenarioNativeLifetime,string_7e8)==0x7e8?1:-1];
typedef char CheckScenarioPending[offsetof(ScenarioNativeLifetime,pending_858)==0x858?1:-1];

typedef char CheckScenarioExtent[sizeof(ScenarioNativeLifetime)==0x874?1:-1];

ScenarioNativeLifetime::ScenarioNativeLifetime() : field_324(0)
{
    script_36c.register_command<TCommand1<std::string> >(1, "");
    script_36c.register_command<TCommand1<std::string> >(0, "Label");
    script_36c.register_command<CComCharacter >(2, "Character");
    script_36c.register_command<TCommand2<std::string, std::string> >(3, "Face");
    script_36c.register_command<TCommand4<std::string,int,float,float> >(4, "Balloon");
    script_36c.register_command<TCommand2<std::string,int> >(5, "Action");
    script_36c.register_command<TCommand4<std::string,int,float,float> >(6, "Object");
    script_36c.register_command<TCommand2<int,int> >(7, "Stage");
    script_36c.register_command<TCommand1<std::string> >(10, "Bgm");
    script_36c.register_command<TCommand1<std::string> >(10, "PlayBgm");
    script_36c.register_command<CCommand0 >(12, "StopBgm");
    script_36c.register_command<TCommand2<int,int> >(14, "FadeBgm");
    script_36c.register_command<TCommand3<std::string,int,bool> >(16, "CrossFadeBgm");
    script_36c.register_command<TCommand2<std::string,int> >(15, "PlaySE");
    script_36c.register_command<TCommand1<std::string> >(8, "Background");
    script_36c.register_command<TCommand4<std::string,int,int,int> >(9, "CG");
    script_36c.register_command<TCommand1<int> >(17, "Sleep");
    script_36c.register_command<TCommand1<int> >(18, "Next");
    script_36c.register_command<TCommand4<std::string,int,int,int> >(19, "Font");
    script_36c.register_command<TCommand1<std::string> >(20, "Color");
    script_36c.register_command<TCommand4<unsigned char,unsigned char,unsigned char,unsigned char> >(21, "WindowColor");
    script_36c.register_command<TCommand2<int,int> >(22, "WindowPos");
    script_36c.register_command<TCommand1<int> >(23, "Hide");
    script_36c.register_command<CCommand0 >(24, "Result");
    script_36c.register_command<CCommand0 >(25, "StaffRoll");
    script_36c.register_command<CCommand0 >(26, "End");
    config_1fc.set_face("\x82l\x82r \x83S\x83V\x83" "b\x83N");
    config_1fc.height_108=24;
    config_1fc.set_colors(255,255,255,0,0,0);
    config_1fc.set_origin(0,8);
    config_1fc.set_spacing(0,8);
    config_1fc.outline_111=1;
    font_068.configure(&config_1fc);
    layers_4c8.initialize();
}
}
