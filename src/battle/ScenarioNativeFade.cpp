#include "ScenarioNativeLifetime.hpp"
extern template std::list<th123::ScenarioRenderEntry9C>::iterator std::list<th123::ScenarioRenderEntry9C>::erase(std::list<th123::ScenarioRenderEntry9C>::iterator);

namespace th123 {
void ScenarioNativeLifetime::update_list(std::list<ScenarioRenderEntry9C> *entries)
{
    std::list<ScenarioRenderEntry9C>::iterator it=entries->begin();
    while(it!=entries->end()) {
        if(it->delta_099>0) {
            if(it->delta_099+it->alpha_098<255)
                it->alpha_098+=it->delta_099;
            else {
                it->alpha_098=255;
                it->delta_099=0;
            }
            if(it->resource_handle_000!=0)
                it->sprite_004.set_color((static_cast<unsigned>(it->alpha_098)<<24)|0x00ffffffu);
            else
                it->sprite_004.set_color(static_cast<unsigned>(it->alpha_098)<<24);
        } else if(it->delta_099<0) {
            if(it->alpha_098 < -it->delta_099)
                { it=entries->erase(it); continue; }
            else {
                it->alpha_098+=it->delta_099;
                if(it->resource_handle_000!=0)
                    it->sprite_004.set_color((static_cast<unsigned>(it->alpha_098)<<24)|0x00ffffffu);
                else
                    it->sprite_004.set_color(static_cast<unsigned>(it->alpha_098)<<24);
            }
        }
        ++it;
    }
}
}
