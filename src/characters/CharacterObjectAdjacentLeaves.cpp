#include "CharacterObjectAdjacentLeaves.hpp"

namespace th123 {

unsigned char CharacterObjectAdjacentView::advance_state_six_counter_conditional(
    int limit)
{
    if (phase_state_190 != 6) {
        goto return_zero;
    }
    ++state_six_counter_394;
    if (limit <= 0 || state_six_counter_394 < limit) {
        ++phase_index_194;
        phase_state_190 = 0;
        goto return_zero;
    }
    return 1;

return_zero:
    return 0;
}

unsigned char CharacterObjectAdjacentView::advance_phase_counter_conditional(
    int limit)
{
    if (phase_state_190 == 8) {
        ++phase_counter_396;
        if (limit > 0 && phase_counter_396 >= limit) {
            return 1;
        }
        ++phase_index_194;
        phase_state_190 = 0;
    }
    if (phase_state_190 == 4) {
        phase_index_194 = 0;
        return 1;
    }
    return 0;
}

unsigned char CharacterObjectAdjacentView::emit_repeated_effects_for_owner_state(
    int mode,
    int effect_200_count,
    int effect_201_count)
{
    if (mode == 0) {
        short const owner_state = owner_364->action_id_13c;
        if (owner_state <= 49 || owner_state >= 150) {
            return 0;
        }
    } else {
        if (mode != 1) {
            return 0;
        }
        short const owner_state = owner_364->action_id_13c;
        if (owner_state > 70) {
            if (owner_state < 150) {
                // This mode accepts owner actions71..149.
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    }

    if (effect_200_count > 0) {
        int count = effect_200_count;
        do {
            emit_effect(200, x_ec, y_f0,
                        static_cast<unsigned char>(facing_104), 1);
        } while (--count != 0);
    }
    if (effect_201_count > 0) {
        int count = effect_201_count;
        do {
            emit_effect(201, x_ec, y_f0,
                        static_cast<unsigned char>(facing_104), 1);
        } while (--count != 0);
    }
    return 1;
}

CharacterObjectLeafOwnerView *
CharacterObjectAdjacentView::position_relative_to_owner_offsets(
    int x_offset, int y_offset)
{
    CharacterObjectLeafOwnerView *const owner = owner_364;
    facing_104 = owner->facing_104;
    x_ec = (velocity_x_f4 + x_offset) *
        static_cast<signed char>(owner->facing_104) + owner->x_ec;
    y_f0 = owner->y_f0 + y_offset + velocity_y_f8;
    return owner;
}

} // namespace th123
