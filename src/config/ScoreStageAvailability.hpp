#pragma once

#include "config/ScoreData.hpp"

namespace th123 {
struct ScoreStageAvailabilityView : ScoreData {
    void mark_stage_available(int stage);
};
}
