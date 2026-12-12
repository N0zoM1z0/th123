#include "ui/ProfileMenu.hpp"
#include "assets/String28Operations.hpp"

extern "C" unsigned char *__cdecl _mbschr(
    const unsigned char *text, unsigned int ch);
extern "C" __declspec(dllimport) int __stdcall CopyFileA(
    const char *existing_path, const char *new_path, int fail_if_exists);
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char *path);
extern "C" __declspec(dllimport) int __stdcall MoveFileA(
    const char *old_path, const char *new_path);


extern template std::string std::operator+(const char *,const std::string &);
extern template std::string std::operator+(const std::string &,const char *);
namespace th123 {



bool CProfileMenu::commit_state_one()
{
    std::string message;

    if (_mbschr(
            reinterpret_cast<const unsigned char *>(string_a1c.c_str()), '/') ||
        _mbschr(
            reinterpret_cast<const unsigned char *>(string_a1c.c_str()), '\\')) {
        message.assign(std::operator+(
            string_a1c, "\x20\x82\xcc\x8d\xec\x90\xac\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd"));
        show_profile_result(message.c_str());
        return false;
    }

    ProfileMenuBaseDataLifetime data;
    data.initialize_defaults();

    if (reinterpret_cast<ProfileMenuBaseData *>(&data)
            ->save_to_profile(string_a00.c_str())) {
        message.assign(std::operator+(
            string_a1c, "\x20\x82\xf0\x8d\xec\x90\xac\x82\xb5\x82\xdc\x82\xb5\x82\xbd"));
        show_profile_result(message.c_str());
        initialize_profile_menu();
        return true;
    }

    message.assign(std::operator+(
        string_a1c, "\x20\x82\xcc\x8d\xec\x90\xac\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd"));
    show_profile_result(message.c_str());
    return false;
}

bool CProfileMenu::commit_state_four()
{
    std::string source_path;
    std::string destination_path;
    std::string destination_stem;

    source_path.assign(std::operator+(
        "profile/", string_9c8));

    destination_stem.assign(std::operator+(
        std::operator+("profile/", string_9e4),
        "_"));

    destination_path.assign(std::operator+(
        destination_stem, ".pf"));

    while (!CopyFileA(source_path.c_str(), destination_path.c_str(), 1)) {
        if (destination_path.size() >= 0x104) {
            string_a38.assign("\x83\x52\x83\x73\x81\x5b\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd", 20);
            show_profile_result(string_a38.c_str());
            return false;
        }

        destination_stem.append("_", 1);
        destination_path.assign(std::operator+(
            destination_stem, ".pf"));
    }

    string_a38.assign("\x83\x52\x83\x73\x81\x5b\x82\xb5\x82\xdc\x82\xb5\x82\xbd", 14);
    show_profile_result(string_a38.c_str());
    initialize_profile_menu();
    return true;
}

bool CProfileMenu::commit_state_five()
{
    std::string path;
    path.assign(std::operator+(
        "profile/", string_9c8));

    if (DeleteFileA(path.c_str())) {
        string_a38.assign("\x8d\xed\x8f\x9c\x82\xb5\x82\xdc\x82\xb5\x82\xbd", 12);
        show_profile_result(string_a38.c_str());
        initialize_profile_menu();
        return true;
    }

    string_a38.assign("\x8d\xed\x8f\x9c\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd", 18);
    show_profile_result(string_a38.c_str());
    return false;
}

signed char CProfileMenu::commit_profile_change()
{
    if (_mbschr(
            reinterpret_cast<const unsigned char *>(string_a1c.c_str()), '/') ||
        _mbschr(
            reinterpret_cast<const unsigned char *>(string_a1c.c_str()), '\\')) {
        string_a38.assign("\x96\xbc\x91\x4f\x82\xcc\x95\xcf\x8d\x58\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd", 24);
        show_profile_result(string_a38.c_str());
        return 0;
    }

    std::string new_path = std::operator+(
        "profile/", string_a00);
    std::string old_path = std::operator+(
        "profile/", string_9c8);

    DeleteFileA(string_9c8.c_str());
    if (MoveFileA(old_path.c_str(), new_path.c_str())) {
        string_a38.assign("\x96\xbc\x91\x4f\x82\xf0\x95\xcf\x8d\x58\x82\xb5\x82\xdc\x82\xb5\x82\xbd", 18);
        show_profile_result(string_a38.c_str());
        initialize_profile_menu();
        return 1;
    }

    string_a38.assign("\x96\xbc\x91\x4f\x82\xcc\x95\xcf\x8d\x58\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd", 24);
    show_profile_result(string_a38.c_str());
    return 0;
}

} // namespace th123
