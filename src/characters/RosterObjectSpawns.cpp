#define TH123_TOBJECT_MANAGER_BASE_DECLARATIONS_ONLY
#include "TObjectManagerBase.hpp"
#undef TH123_TOBJECT_MANAGER_BASE_DECLARATIONS_ONLY

#include <cstring>
#include <stddef.h>

namespace th123 {

struct SpawnObjectView {
    virtual void slot_00();
    virtual void slot_04();
    virtual void set_action(int action_id);

    unsigned char unknown_004[0xe8];
    float x_0ec;
    float y_0f0;
    unsigned char unknown_0f4[0x10];
    signed char facing_104;
    unsigned char unknown_105[0x2b];
    unsigned owner_field_130;
    unsigned char unknown_134[0x2c];
    unsigned owner_field_160;
    unsigned char unknown_164[4];
    void *owner_168;
    SpawnObjectView *related_16c;
    unsigned related_170;
    unsigned char unknown_174[0x1e4];
    unsigned char field_358;
    unsigned char unknown_359[3];
    unsigned *copied_words_35c;
    unsigned char unknown_360[4];
    void *owner_364;
    unsigned char unknown_368[0x30];
    void *owner_398;

    void attach_parent(SpawnObjectView *parent);
};

typedef char SpawnObjectView_x[offsetof(SpawnObjectView, x_0ec) == 0xec ? 1 : -1];
typedef char SpawnObjectView_f358[offsetof(SpawnObjectView, field_358) == 0x358 ? 1 : -1];
typedef char SpawnObjectView_cw35c[offsetof(SpawnObjectView, copied_words_35c) == 0x35c ? 1 : -1];
typedef char SpawnObjectView_o364[offsetof(SpawnObjectView, owner_364) == 0x364 ? 1 : -1];
typedef char SpawnObjectView_o398[offsetof(SpawnObjectView, owner_398) == 0x398 ? 1 : -1];

namespace {
__forceinline unsigned &owner_field(void *owner, unsigned offset)
{
    return *reinterpret_cast<unsigned *>(
        reinterpret_cast<unsigned char *>(owner) + offset);
}
} // namespace

template <typename ObjectType>
struct RosterSpawnManager {
    void *vtable_00;
    TObjectManagerBase<ObjectType, CharacterObject> base_04;
    void *owner_64;

    SpawnObjectView *spawn_object(
        SpawnObjectView *parent,
        SpawnObjectView *related,
        int action_id,
        float x,
        float y,
        signed char facing,
        unsigned char field_358,
        const unsigned *copied_words,
        int copied_word_count)
    {
        SpawnObjectView *object =
            reinterpret_cast<SpawnObjectView *>(base_04.acquire_and_link_object());

        void *owner = owner_64;
        object->owner_398 = owner;
        object->owner_364 = owner;
        object->owner_168 = owner;
        object->owner_field_130 = owner_field(owner, 0x130);
        object->owner_field_160 = owner_field(owner, 0x160);

        if (parent != 0) {
            object->attach_parent(parent);
        }

        if (copied_word_count > 0) {
            object->copied_words_35c = new unsigned[copied_word_count];
            if (copied_words != 0) {
                memcpy(
                    object->copied_words_35c,
                    copied_words,
                    copied_word_count * sizeof(unsigned));
            }
        }

        object->related_16c = related;
        object->related_170 = related->related_170;
        object->x_0ec = x;
        object->facing_104 = facing;
        object->y_0f0 = y;
        object->field_358 = field_358;
        object->set_action(action_id);
        return object;
    }
};

#define TH123_INSTANTIATE_ROSTER_SPAWN(Name) \
    template SpawnObjectView *RosterSpawnManager<Name##Object>::spawn_object( \
        SpawnObjectView *, SpawnObjectView *, int, float, float, signed char, \
        unsigned char, const unsigned *, int)

TH123_INSTANTIATE_ROSTER_SPAWN(Reimu);
TH123_INSTANTIATE_ROSTER_SPAWN(Marisa);
TH123_INSTANTIATE_ROSTER_SPAWN(Sakuya);
TH123_INSTANTIATE_ROSTER_SPAWN(Alice);
TH123_INSTANTIATE_ROSTER_SPAWN(Patchouli);
TH123_INSTANTIATE_ROSTER_SPAWN(Youmu);
TH123_INSTANTIATE_ROSTER_SPAWN(Remilia);
TH123_INSTANTIATE_ROSTER_SPAWN(Yuyuko);
TH123_INSTANTIATE_ROSTER_SPAWN(Yukari);
TH123_INSTANTIATE_ROSTER_SPAWN(Suika);
TH123_INSTANTIATE_ROSTER_SPAWN(Udonge);
TH123_INSTANTIATE_ROSTER_SPAWN(Komachi);
TH123_INSTANTIATE_ROSTER_SPAWN(Aya);
TH123_INSTANTIATE_ROSTER_SPAWN(Iku);
TH123_INSTANTIATE_ROSTER_SPAWN(Tenshi);
TH123_INSTANTIATE_ROSTER_SPAWN(Chirno);
TH123_INSTANTIATE_ROSTER_SPAWN(Meirin);
TH123_INSTANTIATE_ROSTER_SPAWN(Sanae);
TH123_INSTANTIATE_ROSTER_SPAWN(Suwako);
TH123_INSTANTIATE_ROSTER_SPAWN(Utsuho);
TH123_INSTANTIATE_ROSTER_SPAWN(Namazu);

#undef TH123_INSTANTIATE_ROSTER_SPAWN

} // namespace th123
