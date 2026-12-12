#pragma once
#include "Menu.hpp"
#include <string>

namespace th123 {
class CMenuConnect : public Menu {
public:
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
};
}
