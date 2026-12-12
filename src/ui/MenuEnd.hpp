#pragma once

#include "DesignBaseLifetime.hpp"
#include "Menu.hpp"

namespace th123 {

class CMenuEnd : public Menu {
public:
    explicit CMenuEnd(void *owner);
    virtual ~CMenuEnd();
    virtual void unknown_menu_method();
    virtual bool update();
    virtual void render();

private:
    void initialize_runtime_4404f0();
    void hide_profile_message_43f8d0();

    unsigned char state_04;
    CDesignBase design_08;
    void *owner_3c;
    // Both native allocation sites request 0x44 bytes. The last word
    // is not accessed by the recovered constructor, destructor or renderer.
    // Its semantics remain unknown.
    unsigned int unknown_40;
};

typedef char CMenuEndSize[sizeof(CMenuEnd) == 0x44 ? 1 : -1];

} // namespace th123
