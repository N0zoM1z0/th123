#pragma once

namespace th123 {

class PaletteDataView;

struct PaletteDecodeMode {
    bool encoded;

    bool load_palette(const char *path, PaletteDataView *palette, unsigned char format);
};

extern PaletteDecodeMode g_bootstrap_mode;

} // namespace th123
