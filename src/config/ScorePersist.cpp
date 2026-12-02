#include "ScoreData.hpp"
#include "assets/FileReader.hpp"
#include "assets/ReplayHeader.hpp"
#include "assets/ReplayCodec.hpp"
#include <cstring>

namespace th123 {

struct ScoreSaveBuffer {
    unsigned char *data;
    unsigned position;

    explicit ScoreSaveBuffer(unsigned capacity) : position(0)
    {
        data = new unsigned char[capacity];
    }

    ~ScoreSaveBuffer()
    {
        position = 0;
        delete[] data;
    }

    void write_u32(unsigned value)
    {
        std::memcpy(data + position, &value, sizeof(value));
        position += 4;
    }

    void write(const void *in, unsigned count)
    {
        std::memcpy(data + position, in, count);
        position += count;
    }
};

void ScoreData::persist_score_data()
{
    if (!initialized_00)
        return;

    CFileWriter file("score123.dat");
    ScoreSaveBuffer serialized(0x80000);
    serialized.write_u32(get_current_replay_header_code());
    serialized.write(&flags_04, sizeof(flags_04));
    serialized.write(event_columns_08, sizeof(event_columns_08));
    serialized.write(primary_available_1c, sizeof(primary_available_1c));
    serialized.write(secondary_available_30, sizeof(secondary_available_30));
    serialized.write_u32(music_paths_44.size());
    for (std::set<unsigned>::iterator it = music_paths_44.begin();
         it != music_paths_44.end(); ++it)
        serialized.write_u32(*it);
    serialized.write_u32(available_items_50.size());
    for (std::set<unsigned>::iterator it = available_items_50.begin();
         it != available_items_50.end(); ++it)
        serialized.write_u32(*it);
    serialized.write_u32(common_counts_9c.size());
    for (std::map<int, int>::iterator it = common_counts_9c.begin();
         it != common_counts_9c.end(); ++it) {
        serialized.write_u32(it->first);
        serialized.write_u32(it->second);
    }

    int characters = 20;
    serialized.write(&characters, sizeof(characters));
    for (int character = 0; character < characters; ++character) {
        serialized.write_u32(character_counts_a8[character].size());
        for (std::map<int, int>::iterator it = character_counts_a8[character].begin();
             it != character_counts_a8[character].end(); ++it) {
            serialized.write_u32(it->first);
            serialized.write_u32(it->second);
        }
        serialized.write_u32(records_1a4[character].size());
        for (std::vector<ObservedRecord24>::iterator it = records_1a4[character].begin();
             it != records_1a4[character].end(); ++it)
            serialized.write(&*it, sizeof(*it));
    }

    ScoreSaveBuffer encoded(0x80000);
    unsigned count = encode_score_payload(
        serialized.data, serialized.position, encoded.data, 0x80000);
    for (unsigned index = 0; index < count; ++index)
        serialized.data[count - index - 1] =
            encoded.data[index] ^ static_cast<unsigned char>(index * 7);
    file.write(serialized.data, count);
}

} // namespace th123

typedef char ScoreSaveBufferSize[sizeof(th123::ScoreSaveBuffer) == 8 ? 1 : -1];
typedef char ScoreSaveWriterSize[sizeof(th123::CFileWriter) == 12 ? 1 : -1];
