#include "CharacterObjectSpawnForward.hpp"

namespace th123 {

CharacterObjectSpawnForwardView *
CharacterObjectSpawnForwardView::spawn_unparented_related_object(
    int action_id,
    float x,
    float y,
    int facing_slot,
    int layer_slot,
    const unsigned *copied_words,
    int copied_word_count)
{
    return owner_398->owned_manager_6f8->spawn_object(
        0, related_16c, action_id, x, y, facing_slot, layer_slot,
        copied_words, copied_word_count);
}

CharacterObjectSpawnForwardView *
CharacterObjectSpawnForwardView::spawn_parented_related_object(
    int action_id,
    float x,
    float y,
    int facing_slot,
    int layer_slot,
    const unsigned *copied_words,
    int copied_word_count)
{
    return owner_398->owned_manager_6f8->spawn_object(
        this, related_16c, action_id, x, y, facing_slot, layer_slot,
        copied_words, copied_word_count);
}

} // namespace th123
