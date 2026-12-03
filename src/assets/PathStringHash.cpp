#include <cstring>

namespace th123 {

unsigned __cdecl case_insensitive_crc32(const unsigned char *bytes, int length);

unsigned __cdecl case_insensitive_path_hash(const char *path)
{
    return case_insensitive_crc32(reinterpret_cast<const unsigned char *>(path),
                                  static_cast<int>(std::strlen(path)));
}

} // namespace th123
