#include "config/ScoreData.hpp"
#include "assets/ReplayCodec.hpp"
#include "assets/FileReaderInline.hpp"
#include "ConnectConfigIni.hpp"
#include "ScoreBuffer.hpp"
#include <cstring>

namespace th123 {
void ScoreData::import_legacy_score_data()
{
    if (!g_connect_config_ini.has_file_40f0b0("configex123.ini"))
        return;
    char path[260];
    g_connect_config_ini.read_string_40f120("th105path", "path", path, sizeof(path));
    strcat_s(path, sizeof(path), "/score.dat");
    CFileReader file(path);
    if (!file.is_open())
        return;
    ScoreSaveBuffer decoded(0x80000);
    ScoreSaveBuffer encoded(0x80000);
    unsigned count = file.size();
    file.read(decoded.data, count);
    for (unsigned index = 0; index < count; ++index)
        encoded.data[index] = decoded.data[count - index - 1] ^ static_cast<unsigned char>(index * 7);
    if (!decode_score_payload(encoded.data, count, decoded.data, 0x80000))
        return;
    decoded.position = 4;
    decoded.read(&flags_04, sizeof(flags_04));
    decoded.read(event_columns_08, sizeof(event_columns_08));
    decoded.read(primary_available_1c, sizeof(primary_available_1c));
    decoded.read(secondary_available_30, sizeof(secondary_available_30));
    for (unsigned index = 0, entries = decoded.read_u32(); index < entries; ++index) {
        unsigned key;
        decoded.read(&key, sizeof(key));
        music_paths_44.insert(key);
    }
    for (unsigned index = 0, entries = decoded.read_u32(); index < entries; ++index) {
        unsigned key;
        decoded.read(&key, sizeof(key));
        available_items_50.insert(key);
    }
    for (unsigned index = 0, entries = decoded.read_u32(); index < entries; ++index) {
        decoded.read_u32();
        decoded.read_u32();
    }
    unsigned characters = decoded.read_u32();
    for (unsigned character = 0; character < characters; ++character) {
        for (unsigned index = 0, entries = decoded.read_u32(); index < entries; ++index) {
            int key;
            int value;
            decoded.read(&key, sizeof(key));
            decoded.read(&value, sizeof(value));
            std::map<int, int>::iterator found = character_counts_a8[character].find(key);
            if (found != character_counts_a8[character].end()) {
                found->second = found->second > value ? found->second : value;
            }
        }
        for (unsigned index = 0, entries = decoded.read_u32(); index < entries; ++index)
            decoded.position += sizeof(ObservedRecord24);
    }
}
}
