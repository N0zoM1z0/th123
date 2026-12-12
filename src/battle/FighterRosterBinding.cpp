#include "Collision.hpp"
#include "CollisionPhaseRuntime.hpp"

namespace th123 {
struct RosterManagerView {
    virtual void slot_00(); virtual void slot_04();
    virtual void slot_08(); virtual void slot_0c();
    virtual void slot_10(); virtual void slot_14();
    virtual void slot_18(); virtual void slot_1c();
    virtual void rebind_opponent(Fighter *old_opponent, Fighter *new_opponent);
};

void Fighter::reset_for_roster_45e040(Fighter *other)
{
    if (other_fighter_170)
        reinterpret_cast<RosterManagerView *>(reinterpret_cast<collision_phase::PhaseFighter *>(this)->manager_6f8)
            ->rebind_opponent(other_fighter_170, other);
    other_fighter_170 = other;
}
}
