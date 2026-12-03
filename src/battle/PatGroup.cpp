#define TH123_FILE_READER_OWNER_CTOR_OUT_OF_LINE
#include "assets/FileReader.hpp"
#include "FighterPatLoading.hpp"
#include "FrameDataLifetime.inl"
#include "PatResourceContracts.hpp"
#include "config/ConnectConfigIni.hpp"
#include "ui/Title.hpp"

#include <cstring>
#include <list>

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);

namespace th123 {

// These definitions are visible to VC8 when it instantiates the fighter
// frame vector. It can then omit unnecessary EH state changes at destruction.
PatRecord88::PatRecord88()
{
    // This destructive zeroing looks unusual, but it is the current target's
    // observed constructor body after base/member construction.
    std::memset(this, 0, sizeof(*this));
    primary_collision_box_54 = 0;
    group_b_collision_boxes_58.clear();
    group_a_collision_boxes_68.clear();
    group_a_descriptors_78.clear();
}

PatRecord88::~PatRecord88()
{
    for (unsigned int index = 0; index < group_a_descriptors_78.size(); ++index) {
        if (group_a_descriptors_78[index] != 0)
            delete group_a_descriptors_78[index];
    }
    if (primary_collision_box_54 != 0)
        delete primary_collision_box_54;
    group_b_collision_boxes_58.clear();
    group_a_collision_boxes_68.clear();
    group_a_descriptors_78.clear();
}

PatGroup::PatGroup()
{
    records_00.clear();
    field_10 = 0;
    field_12 = 0;
}

PatGroup::~PatGroup()
{
    records_00.clear();
}

struct PatPaletteService {
    void load_palette(const char *path, const unsigned char *config, int format);
};
extern PatPaletteService g_pat_palette_service;
extern const unsigned char fighter_palette_config[];
const char *__cdecl character_key_to_name(int key);

namespace {

inline bool read_file_buffer(CFileReader *file, void *buffer, FileSize size)
{
    return file->read(buffer, size);
}

} // namespace

void __cdecl load_fighter_pat(const char *character, signed char palette_id,
                             std::map<int, PatGroup *> &lookup,
                             std::deque<PatGroup> &groups,
                             std::vector<PatTextureHandle> &textures)
{
    FileReaderOwner file;
    char pat_path[260];
    char filename[128];
    wsprintfA(pat_path, "data/character/%s/%s.pat", character, character);
    if (!file.open(pat_path))
        return;

    signed char version;
    short texture_count;
    read_file_buffer(file.reader, &version, 1);
    const unsigned texture_start = textures.size();
    read_file_buffer(file.reader, &texture_count, 2);
    textures.resize(texture_count + texture_start, PatTextureHandle());
    wsprintfA(filename, "data/character/%s/palette%03d.bmp", character,
              static_cast<int>(palette_id));
    if (std::strcmp(character, character_key_to_name(18)) == 0 &&
        g_connect_config_ini.has_file_40f0b0("configex123.ini") &&
        g_connect_config_ini.read_uint_40f100("etc", "limit") == 1) {
        wsprintfA(filename, "data/character/%s/palette%03db.bmp", character,
                  static_cast<int>(palette_id));
    }
    g_pat_palette_service.load_palette(filename, fighter_palette_config, 16);
    for (int index = 0; index < texture_count; ++index) {
        char resource_path[260];
        read_file_buffer(file.reader, filename, 128);
        wsprintfA(resource_path, "data/character/%s/%s", character, filename);
        unsigned handle;
        textures.at(texture_start + index).value = *g_title_resource_manager.load_texture(
            &handle, resource_path, 0, 0);
    }

    std::list<int> alias_keys;
    std::list<int> alias_targets;
    int entry_count;
    read_file_buffer(file.reader, &entry_count, 4);
    PatGroup *chain_root;
    PatGroup *current;
    for (int entry = 0; entry < entry_count; ++entry) {
        int key;
        read_file_buffer(file.reader, &key, 4);
        switch (key) {
        case -2: {
            PatGroup *previous = &groups.back();
            groups.push_back(PatGroup());
            current = &groups.back();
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
            std::map<int, PatGroup *>::iterator found = lookup.find(key);
            if (found != lookup.end())
                lookup.erase(found);
            groups.push_back(PatGroup());
            current = &groups.back();
            current->previous_18 = 0;
            current->next_1c = current;
            chain_root = current;
            lookup.insert(std::pair<int, PatGroup *>(key, current));
            break;
        }
        }

        read_file_buffer(file.reader, &current->field_10, 2);
        read_file_buffer(file.reader, &current->field_12, 2);
        read_file_buffer(file.reader, &current->suppress_wrap_signal_14, 1);
        int frame_count;
        read_file_buffer(file.reader, &frame_count, 4);
        current->records_00.assign(frame_count, PatRecord88());
        for (int frame_index = 0; frame_index < frame_count; ++frame_index) {
            PatRecord88 &frame = current->records_00[frame_index];
            int texture_index;
            read_file_buffer(file.reader, &texture_index, 4);
            // The runtime word stores the file index plus the texture base modulo 2^16.
            frame.texture_index_bits_0a = texture_index + static_cast<unsigned short>(texture_start);
            read_file_buffer(file.reader, &frame.texture_x_bits_0c, 2);
            read_file_buffer(file.reader, &frame.texture_y_bits_0e, 2);
            read_file_buffer(file.reader, &frame.texture_width_bits_10, 2);
            read_file_buffer(file.reader, &frame.texture_height_bits_12, 2);
            read_file_buffer(file.reader, &frame.pivot_x_bits_04, 2);
            read_file_buffer(file.reader, &frame.pivot_y_bits_06, 2);
            read_file_buffer(file.reader, &frame.duration_bits_08, 2);
            read_file_buffer(file.reader, &frame.tag_14, 1);
            short value;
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
            read_file_buffer(file.reader, &frame.quantity_1c, 2);
            read_file_buffer(file.reader, &frame.owner_multiplier_per_1000_1e, 2);
            read_file_buffer(file.reader, &frame.quantity_20, 2);
            read_file_buffer(file.reader, &frame.amount_22, 2);
            read_file_buffer(file.reader, &frame.boosted_response_quantity_24, 2);
            read_file_buffer(file.reader, &frame.threshold_increment_26, 2);
            read_file_buffer(file.reader, &frame.result_accumulator_increment_28, 2);
            read_file_buffer(file.reader, &frame.candidate_output_2a, 2);
            read_file_buffer(file.reader, &frame.fighter_output_2c, 2);
            read_file_buffer(file.reader, &frame.result_2e, 2);
            read_file_buffer(file.reader, &frame.result_30, 2);
            read_file_buffer(file.reader, &frame.owner_capped_counter_quantity_32, 2);
            read_file_buffer(file.reader, &frame.amount_34, 2);
            read_file_buffer(file.reader, &frame.action_code_36, 2);
            read_file_buffer(file.reader, &frame.alternate_action_code_38, 2);
            read_file_buffer(file.reader, &value, 2);
            frame.response_3c = static_cast<float>(static_cast<double>(value) / 100.0);
            read_file_buffer(file.reader, &value, 2);
            frame.response_40 = static_cast<float>(static_cast<double>(value) / 100.0);
            read_file_buffer(file.reader, &frame.indexed_event_44, 2);
            read_file_buffer(file.reader, &frame.effect_46, 2);
            // The disk word overlaps the following byte, which is then read separately.
            read_file_buffer(file.reader, reinterpret_cast<unsigned char *>(&frame) + 0x48, 2);
            read_file_buffer(file.reader, &frame.owner_flag_bits_49, 1);
            read_file_buffer(file.reader, &frame.flags_4c, 4);
            read_file_buffer(file.reader, &frame.flags_50, 4);
            signed char count;
            read_file_buffer(file.reader, &count, 1);
            if (count != 0) {
                frame.primary_collision_box_54 = new PatRaw16;
                read_file_buffer(file.reader, frame.primary_collision_box_54, 16);
            }
            read_file_buffer(file.reader, &count, 1);
            frame.group_b_collision_boxes_58.assign(count, PatRaw16());
            for (int index = 0; index < count; ++index) {
                read_file_buffer(file.reader, &frame.group_b_collision_boxes_58[index], 16);
            }
            read_file_buffer(file.reader, &count, 1);
            frame.group_a_collision_boxes_68.assign(count, PatRaw16());
            frame.group_a_descriptors_78.assign(count, static_cast<PatRaw16 *>(0));
            for (int index = 0; index < count; ++index) {
                read_file_buffer(file.reader, &frame.group_a_collision_boxes_68[index], 16);
                signed char has_pointer;
                read_file_buffer(file.reader, &has_pointer, 1);
                if (has_pointer != 0) {
                    frame.group_a_descriptors_78[index] = new PatRaw16;
                    read_file_buffer(file.reader, frame.group_a_descriptors_78[index], 16);
                }
            }
            if ((frame.flags_4c & 0x01000000u) != 0)
                frame.group_b_collision_boxes_58 = frame.group_a_collision_boxes_68;
            if (version >= 4) {
                read_file_buffer(file.reader, frame.followup_data_88, sizeof(frame.followup_data_88));
                read_file_buffer(file.reader, frame.followup_tags_a0, sizeof(frame.followup_tags_a0));
            }
        }
    }
    while (!alias_targets.empty()) {
        std::map<int, PatGroup *>::iterator found = lookup.find(alias_targets.back());
        if (found != lookup.end())
            lookup.insert(std::pair<int, PatGroup *>(alias_keys.back(), found->second));
        alias_keys.pop_back();
        alias_targets.pop_back();
    }
}

} // namespace th123
