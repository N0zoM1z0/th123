#pragma once

namespace th123 {

// The two palette readers own the packed color array through this record.
class PaletteDataView {
public:
    bool load_bmp_palette(const char *path, unsigned char output_format);
    bool load_raw_palette(const char *path);

    void *packed_colors() const { return data_04; }

private:
    unsigned char format_00;
    void *data_04;
};

typedef char PaletteDataViewSize[sizeof(PaletteDataView) == 8 ? 1 : -1];
extern PaletteDataView g_fighter_palette;

} // namespace th123
