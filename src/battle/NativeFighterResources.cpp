#include "NativeFighterPhaseObject.hpp"
#include "Collision.hpp"

namespace th123 {
extern unsigned g_frame_counter;

namespace {
struct InfoManagerResourceSlots {
    virtual void slot_00();
    virtual void slot_04();
    virtual void slot_08();
    virtual void slot_0c();
    virtual void slot_10();
    virtual void slot_14();
    virtual void emit_effect(int mode, int player, int quantity);
};
}

void FighterPhaseObjectView::update_resources()
{
    if (freeze_4a8)
        return;

    if (resource_capacity_4a0 < 1000 && capacity_progress_4a4 < 4800) {
        if (weather_52c == 8) {
            capacity_progress_4a4 += 50;
        } else {
            if (resource_capacity_4a0 <= 800) capacity_progress_4a4 += 5;
            if (resource_capacity_4a0 <= 600) capacity_progress_4a4 += 2;
            if (resource_capacity_4a0 <= 400) capacity_progress_4a4 += 3;
            if (resource_capacity_4a0 <= 200) capacity_progress_4a4 += 8;
            if (resource_capacity_4a0 <= 0) capacity_progress_4a4 += 10;
        }
        if (capacity_progress_4a4 >= 4800) {
            reinterpret_cast<InfoManagerResourceSlots *>(g_info_manager)->emit_effect(2,player_350,resource_capacity_4a0/200);
            resource_capacity_4a0 += 200;
            capacity_progress_4a4 = 0;
        }
    }
    if (recharge_delay_4a2) {
        --recharge_delay_4a2;
        return;
    }

    if (weather_52c == 4)
        resource_49e += 12;
    else
        resource_49e += 6;
    if (resource_tier_560 >= 1) {
        if (g_frame_counter % 2 == 0) ++resource_49e;
    }
    if (resource_tier_560 >= 2) {
        if (g_frame_counter % 2 == 0) ++resource_49e;
        if (g_frame_counter % 4 == 0) ++resource_49e;
    }
    if (resource_tier_560 >= 3) {
        if (g_frame_counter % 2 == 0) ++resource_49e;
        if (g_frame_counter % 4 == 0) ++resource_49e;
        if (g_frame_counter % 6 == 0) ++resource_49e;
    }
    if (resource_tier_560 >= 4) {
        if (g_frame_counter % 2 == 0) ++resource_49e;
        if (g_frame_counter % 4 == 0) ++resource_49e;
        if (g_frame_counter % 6 == 0) ++resource_49e;
        if (g_frame_counter % 6 == 3) ++resource_49e;
    }
    if (resource_capacity_4a0 < resource_49e)
        resource_49e = resource_capacity_4a0;
}

} // namespace th123
