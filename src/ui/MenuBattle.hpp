#pragma once
#include "Menu.hpp"
#include "MenuCursor.hpp"
#include "DesignBaseLifetime.hpp"
#include "UiPrimitives.hpp"
#include <vector>
namespace th123 {
struct BattleController;
class CMenuBattle : public Menu {
public:
    explicit CMenuBattle(BattleController *owner);
    virtual ~CMenuBattle();
    virtual void unknown_menu_method();
    virtual bool update();
    virtual void render();
private:
    signed char state_04;
    CDesignBase design_08;
    UiDesignObject *items_3c[5];
    MenuCursorState cursor_50;
    std::vector<unsigned> menu_entries_64;
    BattleController *owner_74;
    int message_result();
    int confirmation_result();
};
typedef char CMenuBattleSize[sizeof(CMenuBattle)==0x78?1:-1];
}
