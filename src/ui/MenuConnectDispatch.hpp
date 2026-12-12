#pragma once
#include "Menu.hpp"
#include "CNumberRuntime.hpp"
#include "GuideOverlay.hpp"
#include "MenuSelect.hpp"
#include "Title.hpp"
#include "UiPrimitives.hpp"
#include "config/GameConfig.hpp"
#include <deque>
#include <string>

namespace th123 {
struct CNetworkBase;
class CMenuConnect : public Menu {
public:
    CMenuConnect();
    virtual ~CMenuConnect();
    virtual void unknown_menu_method();
    virtual bool update();
    virtual void render();

private:
    template <typename T> T &field(unsigned offset)
    {
        return *reinterpret_cast<T *>(
            reinterpret_cast<unsigned char *>(this) + offset);
    }

    bool update_state_zero();
    bool update_state_one();
    bool update_state_middle();
    bool update_state_six();
    unsigned reset_host_editor();
    void begin_endpoint_edit();
    bool load_address_list();
    bool load_history_list();
    void parse_endpoint(const std::string &);
    char finalize_message_4425d0();
    void update_endpoint_digits();
    void update_endpoint_history();
    void update_endpoint_clipboard();
    void finish_transition();
    void hide_profile_message_43f8d0();
    void render_footer();
    unsigned int reset_state_4422f0();
    int finalize_state_442530();
    int update_address_441bd0();

    CNetworkBase *network_004;
    signed char state_008;
    unsigned char substate_009;
    unsigned char reserved_00a[2];
    TitleDesignResource design_00c;
    UiDesignObject *items_040[7];
    unsigned char reserved_05c[4];
    DesignTextureHandle texture_060;
    CTile tile_064;
    CNumber number_108;
    CSprite sprite_1d4;
    CSprite sprite_268;
    DesignTextureHandle texture_2fc;
    CTile tile_300;
    std::deque<std::string> rows_3a4;
    unsigned int reserved_3b8;
    MenuCursorState cursor_3bc;
    unsigned char reserved_3d0[0x14];
    MenuCursorState cursor_3e4;
    MenuCursorState cursor_3f8;
    MenuCursorState cursor_40c;
    unsigned short address_parts_420[4];
    unsigned int port_428;
    MenuString28 endpoint_42c;
    wchar_t endpoint_wide_448[260];
    unsigned char reserved_650[0x5F8];
    GameConfig *config_c48;
    GuideOverlay guides_c4c[8];
};
typedef char CMenuConnect_size_must_be_0x118c[sizeof(CMenuConnect)==0x118c?1:-1];
}
