#include "ScenarioSpriteLayerOwner.hpp"
namespace th123 {
void ScenarioSpriteLayerOwner::render()
{
    for (std::list<ScenarioBalloonEntry>::iterator it=entries_308.begin();it!=entries_308.end();++it)
        render_entry(&*it);
}
}
