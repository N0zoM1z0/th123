#include "assets/FileBuffer.hpp"
#include "battle/ScriptCommandRegistry.hpp"
#include "platform/BootstrapMode.hpp"
#include <string.h>

namespace th123 {

// Text resources use CV0 in encoded-data mode; CSV uses a different suffix.
bool load_text(FileBuffer &file, const char *path)
{
    if (g_bootstrap_mode.encoded) {
        char encoded[260];
        const unsigned length = strlen(path);
        strcpy_s(encoded, sizeof(encoded), path);
        memcpy(encoded + length - 4, ".cv0", 4);
        return file.load_encoded(encoded);
    }
    return file.load_plain(path);
}

// The command parser remains context until its body and EH are exact.
void __stdcall parse_script_line(CScript *script, char *line)
{
    CCommandBase *command;
    char *colon = strchr(line, ':');
    if (colon != 0) {
        const char *space = strchr(line, ' ');
        const size_t length = (space != 0 && space < colon) ? space - line : colon - line;
        char *prefix = new char[length + 1];
        strncpy_s(prefix, length + 1, line, length);
        CScript::CommandMap::iterator found = script->commands_00.find(std::string(prefix));
        delete[] prefix;
        if (found != script->commands_00.end()) {
            command = found->second->create();
            command->parse(colon + 1);
            goto append;
        }
    }
    if (script->default_factory_0c == 0)
        return;
    command = script->default_factory_0c->create();
    command->parse(line);
append:
    script->pending_14.push_back(command);
}

} // namespace th123

bool CScript::load(const char *path, int)
{
    th123::FileBuffer file;
    if (!th123::load_text(file, path))
        return false;
    clear_pending_commands();
    char delimiters[3] = "\r\n";
    char *context;
    char *line = strtok_s(reinterpret_cast<char *>(file.data_00), delimiters, &context);
    while (line != 0) {
        if (*line != '#')
            th123::parse_script_line(this, line);
        line = strtok_s(0, delimiters, &context);
    }
    current_28 = pending_14.begin();
    return true;
}
