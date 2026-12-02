#include "FileReaderInline.hpp"
#include "PackageArchiveStore.hpp"

bool CPackageFileReader::read(void *destination, th123::FileSize size)
{
    if (entry_offset + entry_size < position + size)
        size = entry_offset + entry_size - position;

    ReadFile(file, destination, size, &bytes_read, 0);
    if (bytes_read == 0)
        return false;

    position += bytes_read;
    for (th123::FileSize i = 0; i < size; i++)
        static_cast<unsigned char *>(destination)[i] ^= xor_key;
    return true;
}

long CPackageFileReader::seek(long offset, int origin)
{
    switch (origin) {
    case 0:
        position =
            SetFilePointer(file, entry_offset + offset, 0, 0) - entry_offset;
        return position;
    case 1:
        position = SetFilePointer(file, offset, 0, 1) - entry_offset;
        return position;
    case 2:
        position = SetFilePointer(
                       file,
                       entry_size - offset + entry_offset,
                       0,
                       0) -
            entry_offset;
        return position;
    default:
        return 0;
    }
}

th123::FileSize CPackageFileReader::size() const
{
    return entry_size;
}

inline CPackageFileReader::CPackageFileReader(const char *path)
{
    file = th123::open_package_file_entry(path, &entry_size, &entry_offset);
    position = entry_offset;
    if (file != 0)
        xor_key = static_cast<unsigned char>((entry_offset >> 1) | 0x23);
}

namespace th123 {

FileReaderOwner::~FileReaderOwner()
{
    if (reader != 0)
        delete reader;
}

bool FileReaderOwner::open(const char *path)
{
    if (reader != 0)
        delete reader;
    if (g_package_archive_store.count_38 != 0)
        reader = new CPackageFileReader(path);
    else
        reader = new CFileReader(path);
    if (reader->file == 0) {
        delete reader;
        reader = 0;
        return false;
    }
    return true;
}
} // namespace th123
