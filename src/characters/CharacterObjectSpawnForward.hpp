#ifndef TH123_CHARACTER_OBJECT_SPAWN_FORWARD_HPP
#define TH123_CHARACTER_OBJECT_SPAWN_FORWARD_HPP

#include <stddef.h>

namespace th123 {

struct CharacterObjectSpawnForwardView;

// Actual manager interface prefix: deleting destructor at slot00, spawn at04.
// The two int slot parameters model the observed complete DWORD forwarding
// contract. They do not establish the original source's nominal byte/int types.
class CharacterObjectSpawnManagerView {
public:
    virtual ~CharacterObjectSpawnManagerView();
    virtual CharacterObjectSpawnForwardView *spawn_object(
        CharacterObjectSpawnForwardView *parent,
        void *related,
        int action_id,
        float x,
        float y,
        int facing_slot,
        int layer_slot,
        const unsigned *copied_words,
        int copied_word_count);
};

struct CharacterObjectSpawnOwnerView {
    unsigned char unknown_000[0x6f8];
    CharacterObjectSpawnManagerView *owned_manager_6f8;
};

// Pointer-only entry-body view. The complete original Object vtable is not
// redeclared here; its actual primary slots44/48 are verified separately.
struct CharacterObjectSpawnForwardView {
    unsigned char unknown_000[0x16c];
    void *related_16c;
    unsigned char unknown_170[0x228];
    CharacterObjectSpawnOwnerView *owner_398;

    CharacterObjectSpawnForwardView *spawn_unparented_related_object(
        int action_id,
        float x,
        float y,
        int facing_slot,
        int layer_slot,
        const unsigned *copied_words,
        int copied_word_count);
    CharacterObjectSpawnForwardView *spawn_parented_related_object(
        int action_id,
        float x,
        float y,
        int facing_slot,
        int layer_slot,
        const unsigned *copied_words,
        int copied_word_count);
};

typedef char CheckSpawnOwnerManagerOffset[
    offsetof(CharacterObjectSpawnOwnerView, owned_manager_6f8) == 0x6f8 ? 1 : -1];
typedef char CheckSpawnForwardRelatedOffset[
    offsetof(CharacterObjectSpawnForwardView, related_16c) == 0x16c ? 1 : -1];
typedef char CheckSpawnForwardOwnerOffset[
    offsetof(CharacterObjectSpawnForwardView, owner_398) == 0x398 ? 1 : -1];

} // namespace th123

#endif
