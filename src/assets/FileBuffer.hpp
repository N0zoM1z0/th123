#pragma once

namespace th123 {

class FileBuffer {
public:
    unsigned char *data_00;
    unsigned size_04;

    FileBuffer() : data_00(0), size_04(0) {}
    ~FileBuffer() { if (data_00) delete[] data_00; }

    bool load_plain(const char *path);
    bool load_encoded(const char *path);
    bool load_csv(const char *path);
};

typedef char FileBuffer_size[sizeof(FileBuffer) == 8 ? 1 : -1];

} // namespace th123
