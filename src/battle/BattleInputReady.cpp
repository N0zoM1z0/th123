#include "BattleController.hpp"
#include "BattleInputReady.hpp"

#include <stddef.h>

namespace th123 {

namespace {
class BattleInputReadyLock {
public:
    explicit BattleInputReadyLock(CriticalSectionWrapper *lock) : lock_(lock)
    {
        lock_->enter();
    }
    ~BattleInputReadyLock()
    {
        lock_->leave();
    }
private:
    CriticalSectionWrapper *lock_;
};
}

unsigned char BattleInputReadyView::is_ready_4712b0()
{
    BattleInputReadyLock guard(&lock_124);
    return static_cast<unsigned char>(
        static_cast<unsigned char>(published_140 == consumed_141) &
        input_104->is_input_available_427680());
}

} // namespace th123
