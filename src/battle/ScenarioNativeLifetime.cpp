#include "ScenarioNativeLifetime.hpp"

namespace th123 {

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
