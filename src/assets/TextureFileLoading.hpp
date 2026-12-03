#pragma once

namespace th123 {

class CBitmapData;
struct DdsTexture9;

struct TextureFileLoading {
    static void __fastcall upload(unsigned pitch, unsigned char format, CBitmapData *bitmap, void *bits);
    static long __fastcall load(unsigned *height_out, const char *path, DdsTexture9 **output, unsigned *width_out);
};

} // namespace th123
