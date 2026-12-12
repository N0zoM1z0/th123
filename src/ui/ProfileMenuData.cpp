#include "ui/ProfileMenu.hpp"
#include "ui/ProfileMenuBaseDataLifetime.hpp"
#include "assets/FileReader.hpp"
#include "platform/SystemUtilities.hpp"
#include <string.h>

namespace th123 {

void ProfileMenuBaseData::normalize_profile_name()
{
    string_0b4.assign(string_098, 0, ~0u);
    string_0b4.erase(string_098.size() - 3, 3);
    unsigned int position = 0;
    while (position < string_0b4.size()) {
        position += g_module_path_text.extra_bytes(
            static_cast<unsigned char>(string_098[position])) + 1;
        if (position >= 24)
            string_0b4.erase(position, string_0b4.size() - position);
    }
}

bool ProfileMenuBaseData::save_to_profile(const char *path)
{
    std::string file_name;
    if (path != 0) {
        file_name.assign(path, strlen(path));
        string_098.assign(path, strlen(path));
    } else {
        if (string_098 == "")
            return false;
        file_name.assign(string_098, 0, ~0u);
    }
    normalize_profile_name();
    file_name.assign("profile/" + file_name, 0, ~0u);
    CFileWriter writer(file_name.c_str());
    if (!writer.is_open())
        return false;
    writer.write(block_140, sizeof(block_140));
    writer.write(block_174, sizeof(block_174));
    writer.write(&flag_13c, 1);
    writer.write(&flag_1a8, 1);
    ProfileMenuBaseDataLifetime *data = reinterpret_cast<ProfileMenuBaseDataLifetime *>(this);
    for (int character = 0; character < 20; ++character) {
        for (int deck = 0; deck < 4; ++deck) {
            unsigned char count = static_cast<unsigned char>(data->decks_1ac[character][deck].size());
            writer.write(&count, 1);
            for (int index = 0; index < count; ++index)
                writer.write(&data->decks_1ac[character][deck].at(index), sizeof(unsigned short));
        }
    }
    return true;
}

}
