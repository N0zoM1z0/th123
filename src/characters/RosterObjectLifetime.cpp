#define TH123_TOBJECT_MANAGER_BASE_DECLARATIONS_ONLY
#include "TObjectManagerBase.hpp"
#undef TH123_TOBJECT_MANAGER_BASE_DECLARATIONS_ONLY

#include <list>
#include <stddef.h>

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

class CharacterObject {
public:
    CharacterObject();
    virtual ~CharacterObject();
    unsigned char storage_004[0x394];
};

typedef char CharacterObject_base_size[sizeof(CharacterObject) == 0x398 ? 1 : -1];

template <typename FighterType, typename ObjectType>
class CharacterObjectEx : public CharacterObject {
public:
    CharacterObjectEx() : CharacterObject(), child_refs_3a0()
    {
        parent_39c = 0;
    }
    virtual ~CharacterObjectEx();

    FighterType *owner_398;
    ObjectType *parent_39c;
    std::list<ObjectType *> child_refs_3a0;
};

typedef char CharacterObjectEx_size[
    sizeof(CharacterObjectEx<Reimu, ReimuObject>) == 0x3ac ? 1 : -1];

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
void instantiate_roster_lifetime(CharacterObjectManager<FighterType, ObjectType> *mgr)
{
    mgr->CharacterObjectManager<FighterType, ObjectType>::~CharacterObjectManager();
}

#define TH123_INSTANTIATE_ROSTER_LIFETIME(Name) \
    template CharacterObjectEx<Name, Name##Object>::CharacterObjectEx(); \
    template void instantiate_roster_lifetime<Name, Name##Object>( \
        CharacterObjectManager<Name, Name##Object> *)

TH123_INSTANTIATE_ROSTER_LIFETIME(Reimu);
TH123_INSTANTIATE_ROSTER_LIFETIME(Marisa);
TH123_INSTANTIATE_ROSTER_LIFETIME(Sakuya);
TH123_INSTANTIATE_ROSTER_LIFETIME(Alice);
TH123_INSTANTIATE_ROSTER_LIFETIME(Patchouli);
TH123_INSTANTIATE_ROSTER_LIFETIME(Youmu);
TH123_INSTANTIATE_ROSTER_LIFETIME(Remilia);
TH123_INSTANTIATE_ROSTER_LIFETIME(Yuyuko);
TH123_INSTANTIATE_ROSTER_LIFETIME(Yukari);
TH123_INSTANTIATE_ROSTER_LIFETIME(Suika);
TH123_INSTANTIATE_ROSTER_LIFETIME(Udonge);
TH123_INSTANTIATE_ROSTER_LIFETIME(Komachi);
TH123_INSTANTIATE_ROSTER_LIFETIME(Aya);
TH123_INSTANTIATE_ROSTER_LIFETIME(Iku);
TH123_INSTANTIATE_ROSTER_LIFETIME(Tenshi);
TH123_INSTANTIATE_ROSTER_LIFETIME(Chirno);
TH123_INSTANTIATE_ROSTER_LIFETIME(Meirin);
TH123_INSTANTIATE_ROSTER_LIFETIME(Sanae);
TH123_INSTANTIATE_ROSTER_LIFETIME(Suwako);
TH123_INSTANTIATE_ROSTER_LIFETIME(Utsuho);
TH123_INSTANTIATE_ROSTER_LIFETIME(Namazu);

#undef TH123_INSTANTIATE_ROSTER_LIFETIME
