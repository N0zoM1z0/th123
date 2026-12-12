#pragma once
#include "Menu.hpp"
#include "DesignBaseLifetime.hpp"
namespace th123 {
class CMenuContinue : public Menu {
public:
    explicit CMenuContinue(void *owner);
    virtual ~CMenuContinue();
    virtual void unknown_menu_method();
    virtual bool update();
    virtual void render();

private:
    unsigned char state_04;
    CDesignBase design_08;
    void *owner_3c;
};

typedef char MenuContinueSize[sizeof(CMenuContinue)==0x40?1:-1];
}
