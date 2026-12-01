#include "TObjectManagerBase.hpp"

class EffectObjectBase;
class SystemEffectObjectBase;
class CSelectObject;
class WeatherEffectObject;
class EffectObject;
class SystemEffectObject;
class InfoEffectObject;

#define TH123_INSTANTIATE_OBJ_MGR_BASE(ObjectName, BaseName) \
    template TObjectManagerBase<ObjectName, BaseName>::TObjectManagerBase(); \
    template TObjectManagerBase<ObjectName, BaseName>::~TObjectManagerBase()

TH123_INSTANTIATE_OBJ_MGR_BASE(ReimuObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(MarisaObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(SakuyaObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(AliceObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(PatchouliObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(YoumuObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(RemiliaObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(YuyukoObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(YukariObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(SuikaObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(UdongeObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(KomachiObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(AyaObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(IkuObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(TenshiObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(ChirnoObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(MeirinObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(SanaeObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(SuwakoObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(UtsuhoObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(NamazuObject, CharacterObject);
TH123_INSTANTIATE_OBJ_MGR_BASE(CSelectObject, EffectObjectBase);
TH123_INSTANTIATE_OBJ_MGR_BASE(WeatherEffectObject, EffectObjectBase);
TH123_INSTANTIATE_OBJ_MGR_BASE(EffectObject, EffectObjectBase);
TH123_INSTANTIATE_OBJ_MGR_BASE(InfoEffectObject, EffectObjectBase);
TH123_INSTANTIATE_OBJ_MGR_BASE(SystemEffectObject, SystemEffectObjectBase);

#undef TH123_INSTANTIATE_OBJ_MGR_BASE
