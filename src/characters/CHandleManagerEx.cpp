#include "RosterObjectPools.hpp"
#include "TObjectManagerBase.hpp"
#include "battle/EffectObjectHierarchy.hpp"


class WeatherEffectObject {
public:
    virtual ~WeatherEffectObject();
};

class EffectObject {
public:
    virtual ~EffectObject();
};

class SystemEffectObject {
public:
    virtual ~SystemEffectObject();
};


template <typename ObjectType>
CHandleManagerEx<ObjectType>::CHandleManagerEx()
    : slots_04(), generations_14(), free_slots_24(), lock_34()
{
    generation_counter_30 = 0;
}


template <typename ObjectType>
CHandleManagerEx<ObjectType>::~CHandleManagerEx()
{
    for (unsigned index = 0; index < slots_04.size(); ++index) {
        ObjectType *object = slots_04[index];
        if (object != 0)
            delete object;
    }
}


namespace {

struct CHandleManagerObjectHandle32 {
    unsigned short slot;
    unsigned short generation;
};

} // namespace


template <typename ObjectType>
void CHandleManagerEx<ObjectType>::release_handle(unsigned handle_token)
{
    lock_34.enter();
    const unsigned index =
        reinterpret_cast<CHandleManagerObjectHandle32 *>(&handle_token)->slot;
    if (generations_14[index] ==
        reinterpret_cast<CHandleManagerObjectHandle32 *>(
            &handle_token)->generation) {
        generations_14[index] = 0;
        slots_04.at(index)->~ObjectType();
        handle_token = index;
        free_slots_24.push_back(handle_token);
    }
    lock_34.leave();
}


#define TH123_INSTANTIATE_HANDLE_MANAGER(ObjectType) \
    template CHandleManagerEx<ObjectType>::CHandleManagerEx(); \
    template CHandleManagerEx<ObjectType>::~CHandleManagerEx()

TH123_INSTANTIATE_HANDLE_MANAGER(ReimuObject);
TH123_INSTANTIATE_HANDLE_MANAGER(MarisaObject);
TH123_INSTANTIATE_HANDLE_MANAGER(SakuyaObject);
TH123_INSTANTIATE_HANDLE_MANAGER(AliceObject);
TH123_INSTANTIATE_HANDLE_MANAGER(PatchouliObject);
TH123_INSTANTIATE_HANDLE_MANAGER(YoumuObject);
TH123_INSTANTIATE_HANDLE_MANAGER(RemiliaObject);
TH123_INSTANTIATE_HANDLE_MANAGER(YuyukoObject);
TH123_INSTANTIATE_HANDLE_MANAGER(YukariObject);
TH123_INSTANTIATE_HANDLE_MANAGER(SuikaObject);
TH123_INSTANTIATE_HANDLE_MANAGER(UdongeObject);
TH123_INSTANTIATE_HANDLE_MANAGER(KomachiObject);
TH123_INSTANTIATE_HANDLE_MANAGER(AyaObject);
TH123_INSTANTIATE_HANDLE_MANAGER(IkuObject);
TH123_INSTANTIATE_HANDLE_MANAGER(TenshiObject);
TH123_INSTANTIATE_HANDLE_MANAGER(InfoEffectObject);
TH123_INSTANTIATE_HANDLE_MANAGER(CSelectObject);
TH123_INSTANTIATE_HANDLE_MANAGER(WeatherEffectObject);
TH123_INSTANTIATE_HANDLE_MANAGER(EffectObject);
TH123_INSTANTIATE_HANDLE_MANAGER(SystemEffectObject);

template void CHandleManagerEx<SystemEffectObject>::release_handle(unsigned);

#undef TH123_INSTANTIATE_HANDLE_MANAGER
