#include "CollisionPhaseRuntime.hpp"

namespace th123 {
namespace collision_phase {

float PhaseObject::calculate_forwarded_quantity()
{
    float result = source_168->source_factor_530 *
        reflected_owner_170->target_factor_534;
    result = result * owner_16c->quantity_factor_4b0;

    if (scalar_table_index_18c >= 0 && scalar_table_index_18c < 0x20) {
        result =
            ((static_cast<float>(source_168->scalar_modifier_table_6a4[
                  scalar_table_index_18c]) / 10.0f) + 1.0f) * result;
    }

    const unsigned flags = frame_158->flags_50;
    if ((flags & 0x1000) != 0) {
        result = source_168->source_modifier_544 * result;
    }
    if ((flags & 0x800) != 0) {
        result = source_168->source_modifier_548 * result;
    }

    const unsigned char modifiers = owner_16c->flags_4ad;
    if ((modifiers & 1) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & 2) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & 4) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & 8) != 0) {
        result = result * 0.85f;
    }
    if ((modifiers & 0x10) != 0) {
        result = result * 0.925f;
    }
    if ((flags & 0x1000) != 0) {
        if (reflected_owner_170->health_184 < 0) {
            result = result * 0.7f;
        } else if (reflected_owner_170->max_health_186 > reflected_owner_170->health_184) {
            result =
                ((static_cast<float>(reflected_owner_170->health_184) /
                  static_cast<float>(reflected_owner_170->max_health_186)) * 0.3f + 0.7f) *
                result;
        }
    } else {
        if (reflected_owner_170->health_184 < 0) {
            result = result * 0.7f;
        } else if (reflected_owner_170->max_health_186 > reflected_owner_170->health_184) {
            result =
                ((static_cast<float>(reflected_owner_170->health_184) /
                  static_cast<float>(reflected_owner_170->max_health_186)) * 0.3f + 0.7f) *
                result;
        }
    }
    return result;
}

float PhaseObject::calculate_base_hit_quantity()
{
    float result = source_168->source_factor_530 *
        reflected_owner_170->target_factor_534;
    result = result * owner_16c->quantity_factor_4b0;

    if (reflected_owner_170->snapshot_health_1b4 < 0) {
        result = result * 0.7f;
    } else if (reflected_owner_170->max_health_186 > reflected_owner_170->snapshot_health_1b4) {
        result =
            ((static_cast<float>(reflected_owner_170->snapshot_health_1b4) /
              static_cast<float>(reflected_owner_170->max_health_186)) * 0.3f + 0.7f) *
            result;
    }

    if (scalar_table_index_18c >= 0 && scalar_table_index_18c < 0x20) {
        result =
            ((static_cast<float>(source_168->scalar_modifier_table_6a4[
                  scalar_table_index_18c]) / 10.0f) + 1.0f) * result;
    }

    const unsigned flags = prepared_frame_1c0->flags_50;
    if ((flags & 0x1000) != 0) {
        result = source_168->source_modifier_544 * result;
    }
    if ((flags & 0x800) != 0) {
        result = source_168->source_modifier_548 * result;
    }

    const unsigned char modifiers = owner_16c->flags_4ad;
    if ((modifiers & 1) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & 2) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & 4) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & 8) != 0) {
        result = result * 0.85f;
    }
    if ((modifiers & 0x10) != 0) {
        result = result * 0.925f;
    }
    return result;
}


} // namespace collision_phase
} // namespace th123
