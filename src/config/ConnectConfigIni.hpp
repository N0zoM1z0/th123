#pragma once

namespace th123 {

struct ConnectConfigIniView {
    char path_buffer_000[260];

    bool has_file_40f0b0(const char *path);
    unsigned int read_uint_40f100(const char *section, const char *key);
    unsigned long read_string_40f120(
        const char *section, const char *key, char *output, unsigned long size);
};

typedef char ConnectConfigIniView_size[
    sizeof(ConnectConfigIniView) == 260 ? 1 : -1];

extern ConnectConfigIniView g_connect_config_ini;

} // namespace th123
