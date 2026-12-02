#pragma once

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

    void read(void *out, unsigned count)
    {
        std::memcpy(out, data + position, count);
        position += count;
    }

    unsigned read_u32()
    {
        unsigned value;
        read(&value, sizeof(value));
        return value;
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

typedef char ScoreSaveBuffer_size[sizeof(ScoreSaveBuffer) == 8 ? 1 : -1];

} // namespace th123
