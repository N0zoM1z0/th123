#define TH123_TOBJECT_MANAGER_BASE_DECLARATIONS_ONLY
#include "TObjectManagerBase.hpp"
#undef TH123_TOBJECT_MANAGER_BASE_DECLARATIONS_ONLY
#include "battle/EffectManagerTrackedState.hpp"

#include <stddef.h>

namespace {

struct CharacterTrackedObjectPrefix354 {
    unsigned char reserved_000[0x350];
    unsigned handle_token_350;
};

typedef char CheckCharTrackedHandleOffset[
    offsetof(CharacterTrackedObjectPrefix354, handle_token_350) == 0x350 ? 1 : -1];

template <typename ObjectType>
static ObjectType *acquire_char_for_tracked_object(
    CHandleManagerEx<ObjectType> *pool)
{
    unsigned handle_token = 0;
    ObjectType *object = pool->acquire(&handle_token);
    reinterpret_cast<CharacterTrackedObjectPrefix354 *>(object)
        ->handle_token_350 = handle_token;
    return object;
}

template <typename ObjectType, typename BaseObjectType>
static BaseObjectType *acquire_char_for_tracked_list(
    CHandleManagerEx<ObjectType> *pool)
{
    return reinterpret_cast<BaseObjectType *>(
        acquire_char_for_tracked_object(pool));
}

} // namespace

template <typename ObjectType, typename BaseObjectType>
ObjectType *TObjectManagerBase<ObjectType, BaseObjectType>::acquire_and_link_object()
{
    typedef EffectManagerTrackedState<ObjectType, BaseObjectType> ManagerView;
    ManagerView *const manager = reinterpret_cast<ManagerView *>(this);
    ObjectType *object = acquire_char_for_tracked_object(&handle_pool_04);
    manager->linked_objects_54.push_back(
        reinterpret_cast<BaseObjectType *>(object));
    return object;
}

template <typename ObjectType, typename BaseObjectType>
void TObjectManagerBase<ObjectType, BaseObjectType>::preallocate_object_pool(
    unsigned target_count)
{
    typedef EffectManagerTrackedState<ObjectType, BaseObjectType> ManagerView;
    ManagerView *const manager = reinterpret_cast<ManagerView *>(this);
    if (manager->linked_objects_54.size() < target_count) {
        do {
            manager->linked_objects_54.push_back(
                acquire_char_for_tracked_list<ObjectType, BaseObjectType>(
                    &handle_pool_04));
        } while (manager->linked_objects_54.size() < target_count);
    }
    release_all_tracked_objects();
}

#define TH123_INSTANTIATE_ROSTER_TRACKED(Name) \
    template Name##Object *TObjectManagerBase<Name##Object, CharacterObject>::acquire_and_link_object(); \
    template void TObjectManagerBase<Name##Object, CharacterObject>::preallocate_object_pool(unsigned)

TH123_INSTANTIATE_ROSTER_TRACKED(Reimu);
TH123_INSTANTIATE_ROSTER_TRACKED(Marisa);
TH123_INSTANTIATE_ROSTER_TRACKED(Sakuya);
TH123_INSTANTIATE_ROSTER_TRACKED(Alice);
TH123_INSTANTIATE_ROSTER_TRACKED(Patchouli);
TH123_INSTANTIATE_ROSTER_TRACKED(Youmu);
TH123_INSTANTIATE_ROSTER_TRACKED(Remilia);
TH123_INSTANTIATE_ROSTER_TRACKED(Yuyuko);
TH123_INSTANTIATE_ROSTER_TRACKED(Yukari);
TH123_INSTANTIATE_ROSTER_TRACKED(Suika);
TH123_INSTANTIATE_ROSTER_TRACKED(Udonge);
TH123_INSTANTIATE_ROSTER_TRACKED(Komachi);
TH123_INSTANTIATE_ROSTER_TRACKED(Aya);
TH123_INSTANTIATE_ROSTER_TRACKED(Iku);
TH123_INSTANTIATE_ROSTER_TRACKED(Tenshi);
TH123_INSTANTIATE_ROSTER_TRACKED(Chirno);
TH123_INSTANTIATE_ROSTER_TRACKED(Meirin);
TH123_INSTANTIATE_ROSTER_TRACKED(Sanae);
TH123_INSTANTIATE_ROSTER_TRACKED(Suwako);
TH123_INSTANTIATE_ROSTER_TRACKED(Utsuho);
TH123_INSTANTIATE_ROSTER_TRACKED(Namazu);

#undef TH123_INSTANTIATE_ROSTER_TRACKED
