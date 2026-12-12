#include "battle/BackgroundBase.hpp"
#include "assets/TextureManagerLifetime.hpp"
#include <vector>

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);

namespace th123 {

void BackgroundBase::initialize_common_4664a0(int background_id, int variant, int alternate)
{
    char path[260];
    handles_a_04.assign(30, 0);
    sprites_a_14.assign(30, CEffectSprite());
    if (alternate >= 1) {
        for (int i = 0; i < 30; ++i) {
            const int col = (i % 6) * 256;
            const int row = (i / 6) * 256;
            wsprintfA(path, "data/background/BG%02d/0000[%02d][%02d].bmp",
                      background_id, i / 6 + 1, i % 6 + 1);
            unsigned width, height;
            handles_a_04[i] = g_texture_manager.load_texture(path, &width, &height).value;
            if (handles_a_04[i] != 0) {
                if (i == 0 && (width > 256 || height > 256)) {
                    sprites_a_14[0].set_texture_options(handles_a_04[0], 0, 0, width, height,
                                                      700 - col, variant - row + 860);
                    return;
                }
                sprites_a_14[i].set_texture_options(handles_a_04[i], 0, 0, 256, 256,
                                                  700 - col, variant - row + 860);
            }
        }
    } else {
        for (int i = 0; i < 30; ++i) {
            const int col = (i % 6) * 256;
            const int row = (i / 6) * 256;
            wsprintfA(path, "data/background/BG%02d/0000_%02d.bmp", background_id, i);
            handles_a_04[i] = g_texture_manager.load_texture(path, 0, 0).value;
            if (handles_a_04[i] != 0) {
                sprites_a_14[i].set_texture_options(handles_a_04[i], 0, 0, 256, 256,
                                                  700 - col, variant - row + 860);
            }
        }
    }
}

} // namespace th123
