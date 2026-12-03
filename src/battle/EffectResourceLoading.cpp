#define TH123_FILE_READER_OWNER_CTOR_OUT_OF_LINE
#include "assets/FileReader.hpp"
#include "battle/EffectManager.hpp"
#include "battle/EffectResourceGroup.hpp"
#include "battle/FrameDataLifetime.inl"
#include "engine/TextureHandleValue.hpp"
#include "platform/SystemUtilities.hpp"
#include "ui/Title.hpp"

#include <deque>
#include <list>
#include <map>

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);

namespace th123 {
namespace {

inline bool read_file_buffer(CFileReader *file, void *buffer, FileSize size)
{
    return file->read(buffer, size);
}

struct EffectResourcesView {
    unsigned char reserved_00[0x64];
    std::vector<DesignTextureHandle> textures_64;
    std::deque<EffectResourceGroup> groups_74;
    std::map<int, EffectResourceGroup *> lookup_88;
};

typedef char EffectGroupsOffset[offsetof(EffectResourcesView, groups_74) == 0x74 ? 1 : -1];
typedef char EffectLookupOffset[offsetof(EffectResourcesView, lookup_88) == 0x88 ? 1 : -1];

} // namespace
} // namespace th123

using namespace th123;

void IEffectManager::load_effect_resource(const char *path)
{
    EffectResourcesView &resources = *reinterpret_cast<EffectResourcesView *>(this);
    FileReaderOwner file;
    if (!file.open(path))
        return;
    char directory[260];
    g_module_path_text.split_path_components(path, directory, 0);
    signed char version;
    short texture_count;
    read_file_buffer(file.reader, &version, 1);
    read_file_buffer(file.reader, &texture_count, 2);
    resources.textures_64.assign(texture_count, DesignTextureHandle());
    for (int index = 0; index < texture_count; ++index) {
        char filename[128];
        char resource_path[260];
        read_file_buffer(file.reader, filename, 128);
        wsprintfA(resource_path, "%s%s", directory, filename);
        unsigned handle;
        resources.textures_64.at(index).value =
            *g_title_resource_manager.load_texture(&handle, resource_path, 0, 0);
    }
    std::list<int> alias_keys;
    std::list<int> alias_targets;
    int entry_count;
    read_file_buffer(file.reader, &entry_count, 4);
    EffectResourceGroup *chain_root;
    EffectResourceGroup *current;
    for (int entry = 0; entry < entry_count; ++entry) {
        int key;
        read_file_buffer(file.reader, &key, 4);
        switch (key) {
        case -2: {
            EffectResourceGroup *previous = &resources.groups_74.back();
            resources.groups_74.push_back(EffectResourceGroup());
            current = &resources.groups_74.back();
            previous->next_1c = current;
            current->next_1c = chain_root;
            current->previous_18 = previous;
            break;
        }
        case -1: {
            int alias_key;
            int target_key;
            read_file_buffer(file.reader, &alias_key, 4);
            read_file_buffer(file.reader, &target_key, 4);
            alias_keys.push_back(alias_key);
            alias_targets.push_back(target_key);
            continue;
        }
        default: {
            std::map<int, EffectResourceGroup *>::iterator found = resources.lookup_88.find(key);
            if (found != resources.lookup_88.end())
                resources.lookup_88.erase(found);
            resources.groups_74.push_back(EffectResourceGroup());
            current = &resources.groups_74.back();
            current->previous_18 = 0;
            current->next_1c = current;
            chain_root = current;
            resources.lookup_88.insert(std::pair<int, EffectResourceGroup *>(key, current));
            break;
        }
        }
        read_file_buffer(file.reader, &current->suppress_wrap_signal_14, 1);
        int frame_count;
        read_file_buffer(file.reader, &frame_count, 4);
        current->frames_04.assign(frame_count, FrameData());
        for (int frame_index = 0; frame_index < frame_count; ++frame_index) {
            FrameData &frame = current->frames_04[frame_index];
            int texture_index;
            read_file_buffer(file.reader, &texture_index, 4);
            frame.texture_index_bits_0a = static_cast<short>(texture_index);
            read_file_buffer(file.reader, &frame.texture_x_bits_0c, 2);
            read_file_buffer(file.reader, &frame.texture_y_bits_0e, 2);
            read_file_buffer(file.reader, &frame.texture_width_bits_10, 2);
            read_file_buffer(file.reader, &frame.texture_height_bits_12, 2);
            read_file_buffer(file.reader, &frame.pivot_x_bits_04, 2);
            read_file_buffer(file.reader, &frame.pivot_y_bits_06, 2);
            read_file_buffer(file.reader, &frame.duration_bits_08, 2);
            read_file_buffer(file.reader, &frame.tag_14, 1);
            if (frame.tag_14 == 2) {
                frame.optional_mode_payload_18 = new PatOptionalModePayload1c;
                short mode;
                read_file_buffer(file.reader, &mode, 2);
                switch (mode) {
                case 0: frame.optional_mode_payload_18->mode_00 = 1; break;
                case 1: frame.optional_mode_payload_18->mode_00 = 2; break;
                case 2: frame.optional_mode_payload_18->mode_00 = 3; break;
                }
                read_file_buffer(file.reader, &frame.optional_mode_payload_18->bytes_04[3], 1);
                read_file_buffer(file.reader, &frame.optional_mode_payload_18->bytes_04[2], 1);
                read_file_buffer(file.reader, &frame.optional_mode_payload_18->bytes_04[1], 1);
                read_file_buffer(file.reader, &frame.optional_mode_payload_18->bytes_04[0], 1);
                short value;
                if (version >= 5) {
                    read_file_buffer(file.reader, &value, 2);
                    frame.optional_mode_payload_18->shared_scale_08 = static_cast<float>(static_cast<double>(value) / 100.0);
                    read_file_buffer(file.reader, &value, 2);
                    frame.optional_mode_payload_18->shared_scale_0c = static_cast<float>(static_cast<double>(value) / 100.0);
                } else {
                    read_file_buffer(file.reader, &value, 2);
                    frame.optional_mode_payload_18->shared_scale_08 = static_cast<float>(static_cast<double>(value) / 100.0);
                    frame.optional_mode_payload_18->shared_scale_0c = frame.optional_mode_payload_18->shared_scale_08;
                }
                read_file_buffer(file.reader, &value, 2);
                frame.optional_mode_payload_18->scale_10 = static_cast<float>(value);
                read_file_buffer(file.reader, &value, 2);
                frame.optional_mode_payload_18->scale_14 = static_cast<float>(value);
                read_file_buffer(file.reader, &value, 2);
                frame.optional_mode_payload_18->scale_18 = static_cast<float>(value);
            }
        }
    }
    while (!alias_targets.empty()) {
        std::map<int, EffectResourceGroup *>::iterator found = resources.lookup_88.find(alias_targets.back());
        if (found != resources.lookup_88.end())
            resources.lookup_88.insert(std::pair<int, EffectResourceGroup *>(alias_keys.back(), found->second));
        alias_keys.pop_back();
        alias_targets.pop_back();
    }
}
