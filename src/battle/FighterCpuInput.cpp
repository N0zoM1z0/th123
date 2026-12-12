#include "FighterNativeInput.hpp"
#include "battle/GameMode.hpp"
#include "ui/MenuPractice.hpp"
namespace th123 {
extern PracticeBattleSettingsView *g_practice_settings;
struct NativeBoundaryFighterView {
    signed char classify_fighter_x_boundary();
};
void NativeScriptedInputView::update_cpu_input()
{
    PracticeInputState *settings = reinterpret_cast<PracticeInputState *>(g_practice_settings);
    switch (settings->practice_mode_34) {
    case 0: vertical_758=0;break;
    case 1: vertical_758=1;break;
    case 2: vertical_758=-1;break;
    case 3: return;
    }
    const int position = reinterpret_cast<PracticeInputState *>(g_practice_settings)->unknown_38;
    if (position==16) {
        horizontal_754=0;
    } else if (position==0) {
        if (reinterpret_cast<NativeBoundaryFighterView *>(this)->classify_fighter_x_boundary() > 0)
            horizontal_754=0;
        else horizontal_754=-1;
    } else if (position==15) {
        if (reinterpret_cast<NativeBoundaryFighterView *>(this)->classify_fighter_x_boundary() < 0)
            horizontal_754=0;
        else horizontal_754=1;
    } else {
        float target = static_cast<float>(position*1200/15+40);
        if (x_ec+8.0<target) horizontal_754=1;
        else if (x_ec-8.0>target) horizontal_754=-1;
        else horizontal_754=0;
    }
    if (horizontal_754!=0 && vertical_758>0)
        vertical_758=0;
}
}
