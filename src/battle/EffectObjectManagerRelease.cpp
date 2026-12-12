#include "battle/EffectManager.hpp"
#include "battle/EffectManagerTrackedState.hpp"

#include "battle/EffectObjectHierarchy.hpp"

template <typename ObjectType, typename BaseObjectType>
void TObjectManagerBase<ObjectType, BaseObjectType>::release_all_tracked_objects()
{
    typedef EffectManagerTrackedState<ObjectType, BaseObjectType> ManagerView;
    typedef std::list<BaseObjectType *> ObjectList;
    ManagerView *manager = reinterpret_cast<ManagerView *>(this);
    for (typename ObjectList::iterator current = manager->linked_objects_54.begin();
         current != manager->linked_objects_54.end(); ++current) {
        const unsigned &token = (*current)->handle_token_004;
        handle_pool_04.release_handle(token);
    }
    manager->linked_objects_54.clear();
}

#define INSTANTIATE_RELEASE(ObjectType) \
    template void TObjectManagerBase<ObjectType, EffectObjectBase>::release_all_tracked_objects()
INSTANTIATE_RELEASE(CSelectObject);
INSTANTIATE_RELEASE(WeatherEffectObject);
INSTANTIATE_RELEASE(EffectObject);
INSTANTIATE_RELEASE(InfoEffectObject);
#undef INSTANTIATE_RELEASE
