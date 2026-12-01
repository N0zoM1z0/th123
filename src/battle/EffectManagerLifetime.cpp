#include "battle/EffectManager.hpp"

template <typename ObjectType>
CEffectManager<ObjectType>::CEffectManager()
{
}

template <typename ObjectType>
CEffectManager<ObjectType>::~CEffectManager()
{
}

#define TH123_INSTANTIATE_EFFECT_MANAGER_LIFETIME(ObjectType) \
    template CEffectManager<ObjectType>::CEffectManager(); \
    template CEffectManager<ObjectType>::~CEffectManager()

TH123_INSTANTIATE_EFFECT_MANAGER_LIFETIME(CSelectObject);
TH123_INSTANTIATE_EFFECT_MANAGER_LIFETIME(WeatherEffectObject);
TH123_INSTANTIATE_EFFECT_MANAGER_LIFETIME(EffectObject);
TH123_INSTANTIATE_EFFECT_MANAGER_LIFETIME(InfoEffectObject);

#undef TH123_INSTANTIATE_EFFECT_MANAGER_LIFETIME
