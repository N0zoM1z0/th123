#include <boost/regex.hpp>
// JP1.06a444830: complete connect main-state policy and owning regex lifetimes.
// Boost headers: see scripts/boost_regex_headers.py and config/boost-regex-source-lock.json.
#include "ui/MenuConnectDispatch.hpp"
#include "ui/MenuCursor.hpp"
#include "input/InputManager.hpp"
#include "platform/SystemUtilities.hpp"
#include <string>
#include <vector>
#include <stddef.h>
extern "C" th123::CInputManager *g_active_menu_input;
namespace th123 {
// Current4449AC prepares the existing path/text service receiver for40D160.
struct ClipboardModulePathView {void read_clipboard(char *,unsigned);};
void dispatch_indexed_event(unsigned);
bool is_menu_initial_press(unsigned char,bool,bool,bool);
typedef boost::regex EndpointRegex;
typedef boost::smatch EndpointMatches;
typedef boost::sub_match<std::string::const_iterator> RegexSubMatch;
typedef char CheckRegexSize[sizeof(EndpointRegex)==8?1:-1];
typedef char CheckSubMatchSize[sizeof(RegexSubMatch)==20?1:-1];
typedef char CheckMatchesSize[sizeof(EndpointMatches)==56?1:-1];
struct ConnectMainConfig {
    unsigned char unknown_00[0x38];
    unsigned server_port_38;
    unsigned short address_3c[4];
    unsigned remote_port_44;
};

bool CMenuConnect::update_state_zero()
{
    HoldCounters *input=&g_active_menu_input->hold;
    if(field<MenuCursorState>(0x3bc).update()) dispatch_indexed_event(39);
    if(input->buttons[0]==1) {
        dispatch_indexed_event(40);
        field<signed char>(9)=0;
        switch(field<MenuCursorState>(0x3bc).selection) {
        case 0:
            field<unsigned>(0x428)=field<ConnectMainConfig *>(0xc48)->server_port_38;
            field<signed char>(8)=1;
            reset_host_editor();
            break;
        case 1:
            for(int i=0;i<4;++i)
                field<unsigned short>(0x420+2*i)=field<ConnectMainConfig *>(0xc48)->address_3c[i];
            field<unsigned>(0x428)=field<ConnectMainConfig *>(0xc48)->remote_port_44;
            field<signed char>(8)=2;
            begin_endpoint_edit();
            break;
        case 2:
            if(load_address_list()) {
                show_profile_result("\x90\xda\x91\xb1\x90\xe6\x82\xf0\x91\x49\x91\xf0\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2");
                field<signed char>(8)=3;
            }
            break;
        case 3:
            if(load_history_list()) {
                show_profile_result("\x90\xda\x91\xb1\x90\xe6\x82\xf0\x91\x49\x91\xf0\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2");
                field<signed char>(8)=4;
            }
            break;
        case 4: {
            char clipboard[1024];
            reinterpret_cast<ClipboardModulePathView *>(&g_module_path_text)
                ->read_clipboard(clipboard,sizeof(clipboard));
            std::string text(clipboard);
            EndpointRegex pattern("(\\d{1,3})\\.(\\d{1,3})\\.(\\d{1,3})\\.(\\d{1,3})\\:(\\d{1,5})",boost::regex::normal);
            EndpointMatches matches((std::allocator<RegexSubMatch>()));
            if(boost::regex_search(text,matches,pattern,boost::match_default)) {
                field<signed char>(8)=5;
                std::string message;
                message=matches.str(0)+"\x20\x82\xd6\x90\xda\x91\xb1\x82\xb5\x82\xdc\x82\xb7";
                parse_endpoint(matches.str(0));
                show_profile_message(message.c_str(),true);
            }
            break;
        }
        case 5:field<signed char>(8)=6;break;
        case 6:return false;
        }
    } else if(input->buttons[1]==1) {
        dispatch_indexed_event(41);
        return false;
    }
    if(is_menu_initial_press(1,false,false,false)) {
        dispatch_indexed_event(41);
        return false;
    }
    return true;
}
}
