#include "FixedSlotEnvelope.hpp"
#include "assets/FileReader.hpp"

namespace th123 {

// The binary writer is consumed only through vtable slot +0x04 here.  The
// concrete file owner and its handle lifetime stay in the replay save path.
struct FileWriter {
    virtual ~FileWriter();
    virtual bool write(const void *source, unsigned long size) = 0;
};

void FixedSlotEnvelope::serialize_fixed_slot_envelope(FileWriter *writer)
{
    unsigned payload_count;

    for (int side = 0; side < 2; ++side) {
        writer->write(reinterpret_cast<unsigned char *>(&side_value_lo_00) + side, 1);
        writer->write(reinterpret_cast<unsigned char *>(&side_byte_05_02) + side, 1);

        payload_count = payload_08[side].size();
        writer->write(&payload_count, 4);
        SidePayload::iterator value = payload_08[side].begin();
        SidePayload::iterator end = payload_08[side].end();
        for (; value != end; ++value) {
            writer->write(&*value, 2);
        }

        writer->write(reinterpret_cast<unsigned char *>(&side_byte_04_06) + side, 1);
        writer->write(reinterpret_cast<unsigned char *>(&side_byte_06_04) + side, 1);
        writer->write(reinterpret_cast<unsigned char *>(&token_tag_30) + side, 1);
    }

    writer->write(&tail_32, 1);
    writer->write(&tail_33, 1);
    writer->write(&tail_34, 1);
    writer->write(&tail_dword_38, 4);

    payload_count = private_payload_3c.size();
    writer->write(&payload_count, 4);
    SidePayload::iterator value = private_payload_3c.begin();
    SidePayload::iterator end = private_payload_3c.end();
    for (; value != end; ++value) {
        writer->write(&*value, 2);
    }
}

bool FixedSlotEnvelope::deserialize_fixed_slot_envelope(CFileReader *reader)
{
    unsigned payload_count;
    for (int side = 0; side < 2; ++side) {
        reader->read(reinterpret_cast<unsigned char *>(&side_value_lo_00) + side, 1);
        reader->read(reinterpret_cast<unsigned char *>(&side_byte_05_02) + side, 1);
        reader->read(&payload_count, 4);
        for (unsigned i = 0; i < payload_count; ++i) {
            unsigned short word;
            reader->read(&word, 2);
            payload_08[side].push_back(word);
        }
        reader->read(reinterpret_cast<unsigned char *>(&side_byte_04_06) + side, 1);
        reader->read(reinterpret_cast<unsigned char *>(&side_byte_06_04) + side, 1);
        reader->read(reinterpret_cast<unsigned char *>(&token_tag_30) + side, 1);
    }
    reader->read(&tail_32, 1);
    reader->read(&tail_33, 1);
    reader->read(&tail_34, 1);
    reader->read(&tail_dword_38, 4);
    reader->read(&payload_count, 4);
    private_payload_3c.clear();
    if (payload_count > 0x40000000u)
        return false;
    for (unsigned i = 0; i < payload_count; ++i) {
        short word;
        reader->read(&word, 2);
        private_payload_3c.push_back(word);
    }
    return true;
}

} // namespace th123
