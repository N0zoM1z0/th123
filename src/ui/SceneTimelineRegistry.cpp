#include "battle/ScriptCommandRegistry.hpp"

namespace th123 {

void SceneTimelineRegistry::register_builtin_commands()
{
    script_18.register_command<TCommand2<int,int> >(0, "bpm");
    script_18.register_command<TCommand1<std::string> >(3, "bgm");
    script_18.register_command<TCommand1<int> >(4, "play");
    script_18.register_command<TCommand5<int,std::string,int,int,int> >(1, "pic");
    script_18.register_command<TCommand6<int,int,int,int,int,int> >(2, "rect");
    script_18.register_command<TCommand5<int,float,float,float,int> >(5, "x");
    script_18.register_command<TCommand5<int,float,float,float,int> >(6, "y");
    script_18.register_command<TCommand5<int,float,float,float,int> >(7, "u");
    script_18.register_command<TCommand5<int,float,float,float,int> >(8, "v");
    script_18.register_command<TCommand5<int,float,float,int,int> >(9, "r");
    script_18.register_command<TCommand5<int,float,float,int,int> >(10, "g");
    script_18.register_command<TCommand5<int,float,float,int,int> >(11, "b");
    script_18.register_command<TCommand5<int,float,float,int,int> >(12, "alpha");
    script_18.register_command<TCommand5<int,float,float,float,int> >(13, "sx");
    script_18.register_command<TCommand5<int,float,float,float,int> >(14, "sy");
    script_18.register_command<TCommand5<int,float,float,float,int> >(15, "angle");
    script_18.register_command<TCommand2<int,int> >(16, "interval");
    script_18.register_command<TCommand1<int> >(17, "notify");
    script_18.register_command<TCommand1<int> >(18, "end");
}

} // namespace th123
