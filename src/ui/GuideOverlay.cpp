#include "SelectScenario.hpp"
#include "engine/RenderModeManager.hpp"

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *buffer, const char *format, ...);
extern "C" const char guide_texture_path_format[];

namespace th123 {

GuideOverlay::GuideOverlay()
{
    texture_04 = 0;
    visible = false;
}

GuideOverlay::~GuideOverlay()
{
    if (texture_04 != 0)
        g_title_resource_manager.release_title_resource_handle(texture_04);
}

void GuideOverlay::load(int guide_id)
{
    char path[260];
    wsprintfA(path, guide_texture_path_format, guide_id);

    unsigned int handle;
    unsigned int width;
    unsigned int height;
    unsigned int loaded = *g_title_resource_manager.load_texture(
        &handle, path, &width, &height);
    sprite_08.set_texture(texture_04 = loaded, 0, 0, width, height);
    wrap_width_a0 = static_cast<float>(width);
    scroll_9c = 0.0f;
    alpha_a4 = 0;
    visible = false;
}

void GuideOverlay::update()
{
    if (visible) {
        if (alpha_a4 >= 255)
            return;
        sprite_08.set_color((static_cast<unsigned>(alpha_a4 += 15) << 24) | 0x00ffffff);
    } else {
        if (alpha_a4 == 0)
            return;
        sprite_08.set_color((static_cast<unsigned>(alpha_a4 -= 15) << 24) | 0x00ffffff);
    }
}

void GuideOverlay::render()
{
    if (alpha_a4 == 0)
        return;

    g_render_mode_manager.set_mode(2);
    sprite_08.render(0.0f, 464.0f);
    g_render_mode_manager.set_mode(1);
}

} // namespace th123
