#include "BattleObjectManagerRuntime.hpp"
#include "EventEffectState.hpp"
#include "config/ScoreStageAvailability.hpp"

extern template void std::list<th123::BattleRenderRequest>::push_back(const th123::BattleRenderRequest &);

namespace th123 {

void BattleObjectManager::publish_stage(int stage, int count, bool notify)
{
    g_battle_transition_mode = static_cast<unsigned char>(stage);
    float scale = count ? 1.0f / count : 0.0f;
    reinterpret_cast<ScoreStageAvailabilityView *>(get_score_data())->mark_stage_available(stage);
    if (notify && !renderers_28.empty() && count > 0) {
        BattleRenderRequest request = {static_cast<unsigned>(stage), scale};
        render_requests_00.push_back(request);
        SetEvent(event_a_20);
        return;
    }
    dispatch_request_467380(static_cast<unsigned>(stage), scale);
}

}
