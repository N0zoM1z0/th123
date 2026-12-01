#define TH123_TOBJECT_MANAGER_BASE_DECLARATIONS_ONLY
#include "TObjectManagerBase.hpp"
#undef TH123_TOBJECT_MANAGER_BASE_DECLARATIONS_ONLY

class Reimu;
class Marisa;
class Sakuya;
class Alice;
class Patchouli;
class Youmu;
class Remilia;
class Yuyuko;
class Yukari;
class Suika;
class Udonge;
class Komachi;
class Aya;
class Iku;
class Tenshi;
class Chirno;
class Meirin;
class Sanae;
class Suwako;
class Utsuho;
class Namazu;

class ICharacterObjectManager {
public:
    virtual ~ICharacterObjectManager() {}
};

template <typename FighterType, typename ObjectType>
class CharacterObjectManager
    : public ICharacterObjectManager,
      public TObjectManagerBase<ObjectType, CharacterObject> {
public:
    CharacterObjectManager(FighterType *owner);

private:
    FighterType *owner_64;
};

template <typename FighterType, typename ObjectType>
CharacterObjectManager<FighterType, ObjectType>::CharacterObjectManager(
    FighterType *owner)
    : TObjectManagerBase<ObjectType, CharacterObject>(), owner_64(owner)
{
    this->preallocate_object_pool(256);
}

typedef char CharacterObjectManagerAlice_size_must_be_0x68[
    sizeof(CharacterObjectManager<Alice, AliceObject>) == 0x68 ? 1 : -1];

#define TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(FighterName) \
    template CharacterObjectManager<FighterName, FighterName##Object>:: \
        CharacterObjectManager(FighterName *owner)

TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Reimu);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Marisa);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Sakuya);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Alice);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Patchouli);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Youmu);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Remilia);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Yuyuko);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Yukari);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Suika);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Udonge);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Komachi);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Aya);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Iku);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Tenshi);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Chirno);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Meirin);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Sanae);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Suwako);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Utsuho);
TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Namazu);

#undef TH123_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR
