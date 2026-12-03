#include "Collision.hpp"
#include "CharacterWaveHandle.hpp"
#include "FighterResources.hpp"
#include "PatResourceContracts.hpp"
#include "SpellData.hpp"

#include "ui/Title.hpp"
#include <deque>
#include <map>

namespace th123 {

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *destination,
    const char *format,
    ...);
const char *__cdecl character_key_to_name(int character_key);
void __cdecl load_fighter_pat(const char *, signed char, std::map<int, PatGroup *> &,
                             std::deque<PatGroup> &, std::vector<unsigned> &);

template<class T> T &runtime_member(Fighter *fighter, unsigned offset)
{
    return *reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(fighter) + offset);
}

struct OpaqueWaveHandleService {
    unsigned char opaque_00[0x68];

    unsigned *__thiscall load_wave_handle(
        unsigned *out_handle,
        const char *path);
};

extern OpaqueWaveHandleService g_wave_handle_service;

void Fighter::load_indexed_character_wave_resources()
{
    unsigned loaded_handle;
    char path[260];
    const char *const character_name = character_key_to_name(record_key_330);

    for (int index = 0; index < 64; ++index) {
        wsprintfA(
            path,
            "data/se/%s/%03d.wav",
            character_name,
            index);
        (*reinterpret_cast<CharacterWaveHandle4 **>(
            reinterpret_cast<unsigned char *>(this) + 0x164))[index].value =
            *g_wave_handle_service.load_wave_handle(&loaded_handle, path);
    }
}

void FighterCutinResource::load_for_character(
    int character_key,
    int selector)
{
    unsigned first_loader_extent;
    unsigned second_loader_extent;
    unsigned loaded_handle;
    char path[260];

    selector_98 = selector;
    wsprintfA(
        path,
        "data/stand/cutin/%s.bmp",
        character_key_to_name(character_key));
    sprite_04.set_texture(
        handle_00 = *g_title_resource_manager.load_texture(
            &loaded_handle,
            path,
            &first_loader_extent,
            &second_loader_extent),
        0,
        0,
        first_loader_extent - 1,
        second_loader_extent);

    CSprite *const sprite = &sprite_04;
    if (selector_98 == 1) {
        sprite->scale_x_88 = -1.0f;
        sprite->scale_y_8c = 1.0f;
    }
    state_9c = -1;
}

void Fighter::initialize_fighter_spell_resources()
{
    unsigned first_loader_extent;
    unsigned second_loader_extent;
    unsigned loaded_handle;
    char path[260];

    load_fighter_pat(
        character_key_to_name(runtime_member<int>(this, 0x34c)),
        runtime_member<signed char>(this, 0x351),
        *runtime_member<std::map<int, PatGroup *> *>(this, 0x160),
        runtime_member<std::deque<PatGroup> >(this, 0x6fc),
        *runtime_member<std::vector<unsigned> *>(this, 0x130));
    load_indexed_character_wave_resources();

    reinterpret_cast<SpellDataOwner *>(
        reinterpret_cast<unsigned char *>(this) + 0x57c)->load_spell_data(
            runtime_member<int>(this, 0x34c),
            runtime_member<signed char>(this, 0x7cc) == 2,
            0);

    const char *const character_name = character_key_to_name(runtime_member<int>(this, 0x34c));
    wsprintfA(
        path,
        "data/character/%s/face/face%03d.bmp",
        character_name,
        0);

    FighterFaceResource *const face =
        reinterpret_cast<FighterFaceResource *>(
            reinterpret_cast<unsigned char *>(this) + 0x354);
    face->sprite_04.set_texture(
        face->handle_00 = *g_title_resource_manager.load_texture(
            &loaded_handle,
            path,
            &first_loader_extent,
            &second_loader_extent),
        0,
        0,
        first_loader_extent,
        second_loader_extent);

    CSprite *const sprite = &face->sprite_04;
    if (runtime_member<signed char>(this, 0x350) == 1) {
        sprite->scale_x_88 = -1.0f;
        sprite->scale_y_8c = 1.0f;
    }

    std::deque<unsigned> *const back_resources =
        reinterpret_cast<std::deque<unsigned> *>(
            reinterpret_cast<unsigned char *>(this) + 0x72c);
    for (int index = 0; index < 10; ++index) {
        wsprintfA(
            path,
            "data/character/%s/back/spell%03d.bmp",
            character_name,
            index);
        g_title_resource_manager.load_texture(
            &loaded_handle,
            path,
            0,
            0);
        if (loaded_handle == 0) {
            break;
        }
        back_resources->push_back(loaded_handle);
    }

    reinterpret_cast<FighterCutinResource *>(
        reinterpret_cast<unsigned char *>(this) + 0x3ec)->load_for_character(
            runtime_member<int>(this, 0x34c),
            runtime_member<signed char>(this, 0x350));
}

} // namespace th123
