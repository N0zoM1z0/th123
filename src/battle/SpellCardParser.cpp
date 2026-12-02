#include "SpellDequeAccess.hpp"
#include "assets/String28Operations.hpp"

#include "assets/CsvReader.hpp"
#include "assets/SpellTexturePool.hpp"
#include "ui/Title.hpp"
#include <map>
#include <deque>

namespace th123 {

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *destination,
    const char *format,
    ...);
extern unsigned g_spell_texture_load_state;
extern unsigned g_spell_texture_upload_state;
extern CompositeTextureUploadState g_spell_composite_upload_state;

void SpellDataOwner::parse_spell_csv_and_build_card_resources(
    const char *character_name,
    const char *path,
    DwordDeque4 *image_owner,
    SpellTree *destination)
{
    typedef std::map<int, SpellRecordView> RecordMap;
    RecordMap *const records = reinterpret_cast<RecordMap *>(destination);
    typedef char map_size[sizeof(RecordMap) == sizeof(SpellTree) ? 1 : -1];
    typedef char deque_size[
        sizeof(std::deque<unsigned>) == sizeof(DwordDeque4) ? 1 : -1];
    struct OwningCsvReader : CsvReader {
        OwningCsvReader() {
            row_map_04 = 0;
            row_map_capacity_08 = 0;
            row_start_0c = 0;
            row_count_10 = 0;
            outer_iterator_aux_14 = 0;
            outer_iterator_owner_18 = 0;
            outer_row_position_1c = 0;
            inner_iterator_aux_20 = 0;
            current_row_24 = 0;
            current_field_position_28 = 0;
        }
    } reader;
    reader.load(path);

    String28 composite_paths;
    int batch_count = 0;
    bool has_next_row;

    do {
        SpellRecordView parsed;
        const int key = reader.next_int();
        reader.next_string(&parsed.name_00);
        parsed.selector_1c = static_cast<signed char>(reader.next_int());
        parsed.value_1e = static_cast<short>(reader.next_int());
        reader.next_string(&parsed.description_20);
        parsed.value_3c = static_cast<short>(reader.next_int());
        parsed.value_3e = static_cast<unsigned char>(reader.next_int());
        parsed.values_40[0] = static_cast<short>(reader.next_int());
        parsed.values_46[0] = static_cast<unsigned char>(reader.next_int());
        parsed.values_40[1] = static_cast<short>(reader.next_int());
        parsed.values_46[1] = static_cast<unsigned char>(reader.next_int());
        parsed.values_40[2] = static_cast<short>(reader.next_int());
        parsed.values_46[2] = static_cast<unsigned char>(reader.next_int());
        parsed.value_4c = reader.next_int();
        parsed.value_50 = static_cast<short>(reader.next_int());

        DwordDeque4 *handles = image_owner;
        if (handles != 0) {
            char card_path[260];
            wsprintfA(
                card_path,
                "data/card/%s/card%03d.bmp",
                character_name,
                key);

            unsigned card_handle;
            reinterpret_cast<std::deque<unsigned> *>(handles)->push_back(
                *g_title_resource_manager.load_texture(
                    &card_handle,
                    card_path,
                    &g_spell_texture_load_state,
                    &g_spell_texture_upload_state));
            parsed.card_texture_handle_58 = handles->back_checked();
            composite_paths.append(parsed.name_00 + "<br>");
            parsed.value_5c = 16 * batch_count++;

            records->insert(std::pair<int, SpellRecordView>(key, parsed));
            has_next_row = reader.advance_row();

            if (batch_count == 16 || !has_next_row) {
                TextureHandleResult composite_handle =
                    g_title_resource_manager.create_text_texture(
                        composite_paths.c_str(),
                        &g_spell_composite_upload_state,
                        0x200, 0x100, 0, 0);
                reinterpret_cast<std::deque<unsigned> *>(handles)->push_back(
                    composite_handle.value);

                RecordMap::reverse_iterator current = records->rbegin();
                for (int index = 0; index < batch_count; ++index)
                    (current++)->second.batch_texture_handle_54 =
                        composite_handle;

                composite_paths.assign("", 0u);
                batch_count = 0;
            }
        } else {
            records->insert(std::pair<int, SpellRecordView>(key, parsed));
            has_next_row = reader.advance_row();
        }
    } while (has_next_row);

}

} // namespace th123
