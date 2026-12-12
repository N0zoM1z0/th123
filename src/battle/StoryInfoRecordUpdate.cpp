#include "battle/InfoManagerResources.hpp"
#include "ui/UiPrimitives.hpp"
#include "battle/FighterCardRuntime.hpp"
#include "battle/NativeTransitionFighter.hpp"
namespace th123 {
void BattleInfoRecordF8::update_story_471930()
{
    NativeTransitionFighter *fighter = reinterpret_cast<NativeTransitionFighter *>(story_fighter_1c);
    FighterCardRuntimeView *card = reinterpret_cast<FighterCardRuntimeView *>(story_fighter_1c);
    short &secondary = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(fighter)+0x498);
    if(story_health_08<fighter->health_184){
        story_health_08=(story_health_08+fighter->max_health_186/120<fighter->health_184)?(story_health_08+fighter->max_health_186/120):fighter->health_184;
    }else story_health_08=fighter->health_184;
    if(gauge_0c>secondary){
        gauge_0c=(gauge_0c-fighter->max_health_186/120>secondary)?(gauge_0c-fighter->max_health_186/120):secondary;
    }else gauge_0c=secondary;
    if(card->statistic_candidate_6ec>=0){
        story_progress_10=static_cast<float>(card->statistic_candidate_6ec/60.0);
        if(card->post_advance_value_6f0-card->statistic_candidate_6ec>60 && fade_alpha_14<255)fade_alpha_14+=15;
        group_60[4]->set_color((static_cast<unsigned>(fade_alpha_14)<<24)|0x00ffffff);
        group_74[1]->set_color((static_cast<unsigned>(fade_alpha_14)<<24)|0x00ffffff);
        group_60[4]->enabled=true;
        group_74[1]->enabled=true;
        return;
    }
    if(fade_alpha_14){
        fade_alpha_14-=15;
        group_60[4]->set_color((static_cast<unsigned>(fade_alpha_14)<<24)|0x00ffffff);
        group_74[1]->set_color((static_cast<unsigned>(fade_alpha_14)<<24)|0x00ffffff);
        if(!fade_alpha_14){
            group_60[4]->enabled=false;
            group_74[1]->enabled=false;
        }
    }
}
}
