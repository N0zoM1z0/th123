#include "TObjectManagerBase.hpp"

#include <new>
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

template <typename FighterType, typename ObjectType>
class CharacterObjectExBaseView {
public:
    CharacterObjectExBaseView();
    virtual ~CharacterObjectExBaseView();
    unsigned char storage_004[0x3a8];
};

typedef char CharacterObjectExBaseView_size[
    sizeof(CharacterObjectExBaseView<Reimu, ReimuObject>) == 0x3ac ? 1 : -1];

#define TH123_DEFINE_POOL_OBJECT(Name) \
    class Name##Object : public CharacterObjectExBaseView<Name, Name##Object> { \
    public: \
        __forceinline Name##Object() {} \
    }

TH123_DEFINE_POOL_OBJECT(Reimu);
TH123_DEFINE_POOL_OBJECT(Marisa);
TH123_DEFINE_POOL_OBJECT(Sakuya);
TH123_DEFINE_POOL_OBJECT(Patchouli);
TH123_DEFINE_POOL_OBJECT(Youmu);
TH123_DEFINE_POOL_OBJECT(Remilia);
TH123_DEFINE_POOL_OBJECT(Yuyuko);
TH123_DEFINE_POOL_OBJECT(Yukari);
TH123_DEFINE_POOL_OBJECT(Suika);
TH123_DEFINE_POOL_OBJECT(Udonge);
TH123_DEFINE_POOL_OBJECT(Komachi);
TH123_DEFINE_POOL_OBJECT(Aya);
TH123_DEFINE_POOL_OBJECT(Iku);
TH123_DEFINE_POOL_OBJECT(Tenshi);
TH123_DEFINE_POOL_OBJECT(Chirno);
TH123_DEFINE_POOL_OBJECT(Meirin);
TH123_DEFINE_POOL_OBJECT(Sanae);
TH123_DEFINE_POOL_OBJECT(Suwako);
TH123_DEFINE_POOL_OBJECT(Utsuho);
TH123_DEFINE_POOL_OBJECT(Namazu);

class AliceObject : public CharacterObjectExBaseView<Alice, AliceObject> {
public:
    __forceinline AliceObject() {}
    unsigned int extra_3ac;
};

typedef char AliceObject_size_must_be_0x3b0[
    sizeof(AliceObject) == 0x3b0 ? 1 : -1];

#undef TH123_DEFINE_POOL_OBJECT

namespace {

struct RosterObjectHandle {
    unsigned short slot;
    unsigned short generation;
};

class PoolLockGuard {
public:
    __forceinline PoolLockGuard(th123::CriticalSectionWrapper *lock) : lock_(lock)
    {
        lock_->enter();
    }

    __forceinline ~PoolLockGuard()
    {
        lock_->leave();
    }

private:
    th123::CriticalSectionWrapper *lock_;
};

} // namespace

template <typename ObjectType>
ObjectType *CHandleManagerEx<ObjectType>::acquire(unsigned *handle_token)
{
    PoolLockGuard guard(&lock_34);
    RosterObjectHandle *handle =
        reinterpret_cast<RosterObjectHandle *>(handle_token);
    unsigned slot;

    if (free_slots_24.empty()) {
        slot = slots_04.size();
        if (++generation_counter_30 > 0xffff) {
            generation_counter_30 = 1;
        }
        handle->slot = static_cast<unsigned short>(slot);
        handle->generation =
            static_cast<unsigned short>(generation_counter_30);

        ObjectType *object = new ObjectType;
        slots_04.push_back(object);
        generations_14.push_back(handle->generation);
    } else {
        slot = free_slots_24.back();
        if (++generation_counter_30 > 0xffff) {
            generation_counter_30 = 1;
        }
        handle->slot = static_cast<unsigned short>(slot);
        handle->generation =
            static_cast<unsigned short>(generation_counter_30);

        free_slots_24.erase(--free_slots_24.end());
        unsigned generation = handle->generation;
        generations_14[slot] = generation;
        new (slots_04.at(slot)) ObjectType;
    }

    return slots_04.at(slot);
}

#define TH123_INSTANTIATE_POOL_ACQUIRE(Name) \
    template Name##Object *CHandleManagerEx<Name##Object>::acquire(unsigned *)

TH123_INSTANTIATE_POOL_ACQUIRE(Reimu);
TH123_INSTANTIATE_POOL_ACQUIRE(Marisa);
TH123_INSTANTIATE_POOL_ACQUIRE(Sakuya);
TH123_INSTANTIATE_POOL_ACQUIRE(Alice);
TH123_INSTANTIATE_POOL_ACQUIRE(Patchouli);
TH123_INSTANTIATE_POOL_ACQUIRE(Youmu);
TH123_INSTANTIATE_POOL_ACQUIRE(Remilia);
TH123_INSTANTIATE_POOL_ACQUIRE(Yuyuko);
TH123_INSTANTIATE_POOL_ACQUIRE(Yukari);
TH123_INSTANTIATE_POOL_ACQUIRE(Suika);
TH123_INSTANTIATE_POOL_ACQUIRE(Udonge);
TH123_INSTANTIATE_POOL_ACQUIRE(Komachi);
TH123_INSTANTIATE_POOL_ACQUIRE(Aya);
TH123_INSTANTIATE_POOL_ACQUIRE(Iku);
TH123_INSTANTIATE_POOL_ACQUIRE(Tenshi);
TH123_INSTANTIATE_POOL_ACQUIRE(Chirno);
TH123_INSTANTIATE_POOL_ACQUIRE(Meirin);
TH123_INSTANTIATE_POOL_ACQUIRE(Sanae);
TH123_INSTANTIATE_POOL_ACQUIRE(Suwako);
TH123_INSTANTIATE_POOL_ACQUIRE(Utsuho);
TH123_INSTANTIATE_POOL_ACQUIRE(Namazu);

#undef TH123_INSTANTIATE_POOL_ACQUIRE
