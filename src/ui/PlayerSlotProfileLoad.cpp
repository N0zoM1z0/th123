#include "ui/ProfileMenu.hpp"
#include "ui/ProfileMenuBaseDataLifetime.hpp"
#include "assets/FileReaderInline.hpp"
#include <string.h>

namespace th123 {
bool PlayerSlotRecord::load_profile(const char *path)
{
    std::string profile_path(path);
    profile_path = "profile/" + profile_path;
    CFileReader reader(profile_path.c_str());
    if (!reader.is_open())
        return false;

    // The TH123 layout has four deck slots per character, unlike TH105.
    ProfileMenuBaseDataLifetime *data =
        reinterpret_cast<ProfileMenuBaseDataLifetime *>(this);
    data->string_098.assign(path, strlen(path));
    reinterpret_cast<ProfileMenuBaseData *>(this)->normalize_profile_name();

    reader.read(&data->bindings_140, sizeof(data->bindings_140));
    reader.read(&data->bindings_174, sizeof(data->bindings_174));
    reader.read(&data->flag_13c, 1);
    reader.read(&data->flag_1a8, 1);
    for (int character = 0; character < 20; ++character) {
        for (int deck = 0; deck < 4; ++deck) {
            unsigned char count;
            reader.read(&count, 1);
            data->decks_1ac[character][deck].clear();
            for (int index = 0; index < count; ++index) {
                unsigned short value = 0;
                data->decks_1ac[character][deck].push_back(value);
                reader.read(&data->decks_1ac[character][deck].back(), 2);
            }
        }
    }
    return true;
}
}
