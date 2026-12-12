#include "battle/BattleObjectManagerRuntime.hpp"
#include "battle/BackgroundDerived.hpp"

namespace th123 {

void BattleObjectManager::dispatch_request_467380(unsigned kind, float value)
{
    BackgroundBase *created;
    switch (kind) {
    case 0:  created = new BGCommon(0, 0, 0); break;
    case 1:  created = new BGCommon(1, 0, 0); break;
    case 2:  created = new BG02(); break;
    case 3:  created = new BGCommon(3, 0, 0); break;
    case 4:  created = new BG04(); break;
    case 5:  created = new BGCommon(5, 0, 0); break;
    case 6:  created = new BGCommon(6, 0, 0); break;
    case 10: created = new BGCommon(10, 86, 0); break;
    case 11: created = new BGCommon(11, 86, 0); break;
    case 12: created = new BG12(); break;
    case 13: created = new BGCommon(13, 86, 0); break;
    case 14: created = new BGCommon(14, 0, 0); break;
    case 15: created = new BGCommon(15, 86, 0); break;
    case 16: created = new BG16(); break;
    case 17: created = new BGCommon(17, 86, 0); break;
    case 18: created = new BGCommon(18, 0, 0); break;
    case 30: created = new BGCommon(30, 86, 1); break;
    case 31: created = new BGCommon(31, 86, 1); break;
    case 32: created = new BGCommon(32, 86, 1); break;
    case 33: created = new BG33(); break;
    case 34: created = new BG34(); break;
    case 35: created = new BGCommon(35, 86, 1); break;
    case 36: created = new BG36(); break;
    case 37: created = new BG37(); break;
    case 38: created = new BG38(); break;
    default: created = new BGCommon(0, 0, 0); break;
    }

    if (!renderers_28.empty()) {
        if (value != 0.0f)
            created->set_transition_4654f0(0, value);
        else
            created->set_transition_4654f0(1, 0.0f);

        for (std::list<BackgroundBase *>::iterator it = renderers_28.begin();
             it != renderers_28.end(); ++it)
            (*it)->set_transition_4654f0(2, -0.01f);
    } else {
        created->set_transition_4654f0(1, 0.0f);
    }

    renderers_28.push_back(created);
}

} // namespace th123
