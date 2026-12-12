#include "battle/BattleManagerVirtuals.hpp"
#include "battle/NativeFighterSlotContext.hpp"
#include "battle/GlobalBattlePairState.hpp"
#include "battle/EventEffectStateData.hpp"
#include "battle/PracticeInputState.hpp"
#include "ui/MenuPractice.hpp"
#include <string.h>
extern float stage_surface_heights[0x500];
namespace th123 {
struct ArcadePairSetupView {
    void initialize_battle_fighter_pair_46a490();
};
struct PairEmbeddedModeView {
    void select_pair_mode(int,int);
};
struct PairInfoView {
    virtual void slot_00();
    virtual void slot_04();
    virtual void slot_08();
    virtual void bind_fighters();
};
struct PairFighterView {
#define SLOT(n) virtual void slot_##n();
    SLOT(00) SLOT(04) SLOT(08) SLOT(0c) SLOT(10) SLOT(14) SLOT(18) SLOT(1c)
    SLOT(20) SLOT(24) SLOT(28) SLOT(2c) SLOT(30) SLOT(34) SLOT(38) SLOT(3c) SLOT(40)
#undef SLOT
    virtual void reset_round();
};
extern PracticeBattleSettingsView *g_practice_settings;
extern GlobalBattlePairState g_global_battle_setup_state;
extern unsigned g_frame_counter;
extern short g_info_mode_value_6fa88c;
void ArcadePairSetupView::initialize_battle_fighter_pair_46a490()
{
    CBattleManager *self=reinterpret_cast<CBattleManager *>(this);
    int zero=0;
    self->fighter_0c=reinterpret_cast<Fighter *>(reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->get_slot(zero));
    self->fighter_10=reinterpret_cast<Fighter *>(reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->get_slot(1));
    self->fighter_0c->reset_for_roster_45e040(self->fighter_10);
    self->fighter_10->reset_for_roster_45e040(self->fighter_0c);
    reinterpret_cast<PairFighterView *>(self->fighter_0c)->reset_round();
    reinterpret_cast<PairFighterView *>(self->fighter_10)->reset_round();
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->activate_slot(zero);
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->activate_slot(1);
    g_global_battle_setup_state.initialize_pair_metadata(
        &self->fighter_0c->x_ec,&self->fighter_0c->y_f0,
        &self->fighter_10->x_ec,&self->fighter_10->y_f0);
    g_effect_sink->unknown_10();
    reinterpret_cast<CollisionContext *>(this)->reset_collision_extents();
    reinterpret_cast<PracticeOwnerView *>(this)->menu_state_084=zero;
    g_frame_counter=zero;
    self->frame_counter_04=zero;
    self->pending_08=zero;
    memset(stage_surface_heights,zero,sizeof(stage_surface_heights));
    reinterpret_cast<PairInfoView *>(g_info_manager)->bind_fighters();
    g_event_effect_state->reset_runtime_state_469f40();
    g_info_mode_value_6fa88c=zero;
    reinterpret_cast<PairEmbeddedModeView *>(&self->frame_counter_04)->select_pair_mode(21,1);
    reinterpret_cast<PracticeInputState *>(g_practice_settings)->reset();
    reinterpret_cast<PracticeOwnerView *>(this)->menu_state_084=zero;
    self->transition_slot_34(zero);
}
}
