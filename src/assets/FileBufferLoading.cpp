#include "FileBuffer.hpp"
#include "FileReader.hpp"
#include "platform/BootstrapMode.hpp"
#include <cstring>

namespace th123 {

inline bool read_file_buffer(CFileReader *file, void *destination, FileSize size)
{
    return file->read(destination, size);
}
bool FileBuffer::load_plain(const char *path)
{
    FileReaderOwner file;
    if (!file.open(path))
        return false;
    CFileReader *reader = file.reader;
    size_04 = reader->size();
    if (size_04 != 0) {
        if (data_00 != 0)
            delete[] data_00;
        data_00 = new unsigned char[size_04 + 1];
        data_00[size_04] = 0;
        read_file_buffer(reader, data_00, size_04);
    }
    return true;
}
bool FileBuffer::load_encoded(const char *path)
{
    FileReaderOwner file;
    if (!file.open(path))
        return false;
    CFileReader *reader = file.reader;
    size_04 = reader->size();
    if (size_04 != 0) {
        if (data_00 != 0)
            delete[] data_00;
        data_00 = new unsigned char[size_04 + 1];
        data_00[size_04] = 0;
        read_file_buffer(reader, data_00, size_04);
        unsigned char key = 0x8b;
        unsigned char delta = 0x71;
        unsigned char *cursor = data_00;
        for (unsigned index = 0; index < size_04; ++index, ++cursor) {
            *cursor ^= key;
            key = static_cast<unsigned char>(key + delta);
            delta = static_cast<unsigned char>(delta - 107);
        }
    }
    return true;
}

bool FileBuffer::load_csv(const char *path)
{
    if (g_bootstrap_mode.encoded) {
        char encoded[260];
        unsigned length = std::strlen(path);
        strcpy_s(encoded, sizeof(encoded), path);
        std::memcpy(encoded + length - 4, ".cv1", 4);
        return load_encoded(encoded);
    }
    return load_plain(path);
}

} // namespace th123
