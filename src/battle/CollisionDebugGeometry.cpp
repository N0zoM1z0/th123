#include "battle/Collision.hpp"
#include "engine/RenderModeManager.hpp"

namespace th123 {

extern float g_secondary_animation_x_offset;
extern float g_secondary_animation_y_origin;
extern float g_secondary_animation_scale;
// Nonconstructing view of the collision data consumed by the debug renderer.
struct CollisionDebugObjectView {
    unsigned char unknown_000[0xec];
    float x_ec, y_f0;
    unsigned char unknown_0f4[0x10];
    signed char facing_104;
    unsigned char unknown_105[0x53];
    PatRecord88 *live_frame_158;
    unsigned char unknown_15c[0xc];
    CollisionDebugObjectView *source_168;
    unsigned char unknown_16c[0x24];
    unsigned hit_result_190;
    signed char hit_slot_194;
    unsigned char unknown_195[0x1b];
    void *extension_1b0;
    unsigned char unknown_1b4[0x17];
    signed char group_a_count_1cb;
    signed char group_b_count_1cc;
    unsigned char unknown_1cd[3];
    CollisionAabb group_b_1d0[5];
    CollisionAabb group_a_220[5];
    unsigned char unknown_270[0xb0];
    ShapeWords *group_a_shapes_320[5];
    ShapeWords *group_b_shapes_334[5];
    CollisionAabb *primary_348;
    unsigned char unknown_34c[0x16e];
    short source_width_4ba;

    void render_collision_debug_geometry();
};

typedef char DebugCollisionFrameOffset[offsetof(CollisionDebugObjectView, live_frame_158) == 0x158 ? 1 : -1];
typedef char DebugCollisionBoxesOffset[offsetof(CollisionDebugObjectView, group_a_220) == 0x220 ? 1 : -1];
typedef char DebugCollisionShapeOffset[offsetof(CollisionDebugObjectView, group_b_shapes_334) == 0x334 ? 1 : -1];
typedef char DebugCollisionPrimaryOffset[offsetof(CollisionDebugObjectView, primary_348) == 0x348 ? 1 : -1];
typedef char DebugCollisionWidthOffset[offsetof(CollisionDebugObjectView, source_width_4ba) == 0x4ba ? 1 : -1];

// Keep the coordinate conversion at each draw site so VC8 can share x87 operands.
#define DX(value) static_cast<float>(((value) + g_secondary_animation_x_offset) * g_secondary_animation_scale)
#define DY(value) static_cast<float>(((value) + g_secondary_animation_y_origin) * g_secondary_animation_scale)
#define LINE(x1, y1, x2, y2, color) g_render_mode_manager.draw_line(DX(x1), DY(y1), DX(x2), DY(y2), color)

void CollisionDebugObjectView::render_collision_debug_geometry()
{
    // Cyan: the prepared primary box.
    const CollisionAabb *box = primary_348;
    if (box != 0) {
        LINE(box->left, box->top, box->right, box->top, 0xFF00FFFFu);
        LINE(box->right, box->top, box->right, box->bottom, 0xFF00FFFFu);
        LINE(box->right, box->bottom, box->left, box->bottom, 0xFF00FFFFu);
        LINE(box->left, box->bottom, box->left, box->top, 0xFF00FFFFu);
    }

    // Blue: group B; red below: currently active group A.
    if (live_frame_158->group_b_collision_boxes_58.size() != 0) {
        for (int index = 0; index < group_b_count_1cc; ++index) {
            const CollisionAabb *box = &group_b_1d0[index];
            if (box != 0) {
                const ShapeWords *quad = group_b_shapes_334[index];
                if (quad != 0) {
                    const int ux = quad->x0;
                    const int uy = quad->y0;
                    const int vx = quad->x1;
                    const int vy = quad->y1;
                    LINE(box->left, box->top, box->left + ux, box->top + uy, 0xFF0000FFu);
                    LINE(box->left, box->top, box->left + vx, box->top + vy, 0xFF0000FFu);
                    LINE(box->right, box->bottom, box->left + ux, box->top + uy, 0xFF0000FFu);
                    LINE(box->right, box->bottom, box->left + vx, box->top + vy, 0xFF0000FFu);
                } else {
                    LINE(box->left, box->top, box->right, box->top, 0xFF0000FFu);
                    LINE(box->right, box->top, box->right, box->bottom, 0xFF0000FFu);
                    LINE(box->right, box->bottom, box->left, box->bottom, 0xFF0000FFu);
                    LINE(box->left, box->bottom, box->left, box->top, 0xFF0000FFu);
                }
            }
        }
    }
    if (live_frame_158->group_a_collision_boxes_68.size() +
            static_cast<unsigned>(extension_1b0 != 0) != 0 &&
        hit_result_190 == 0 &&
        hit_slot_194 > 0) {
        for (int index = 0; index < group_a_count_1cb; ++index) {
            const CollisionAabb *box = &group_a_220[index];
            if (box != 0) {
                const ShapeWords *quad = group_a_shapes_320[index];
                if (quad != 0) {
                    const int ux = quad->x0;
                    const int uy = quad->y0;
                    const int vx = quad->x1;
                    const int vy = quad->y1;
                    LINE(box->left, box->top, box->left + ux, box->top + uy, 0xFFFF0000u);
                    LINE(box->left, box->top, box->left + vx, box->top + vy, 0xFFFF0000u);
                    LINE(box->right, box->bottom, box->left + ux, box->top + uy, 0xFFFF0000u);
                    LINE(box->right, box->bottom, box->left + vx, box->top + vy, 0xFFFF0000u);
                } else {
                    LINE(box->left, box->top, box->right, box->top, 0xFFFF0000u);
                    LINE(box->right, box->top, box->right, box->bottom, 0xFFFF0000u);
                    LINE(box->right, box->bottom, box->left, box->bottom, 0xFFFF0000u);
                    LINE(box->left, box->bottom, box->left, box->top, 0xFFFF0000u);
                }
            }
        }
    }
    // The owner also gets a scaled bar at its world position.
    const CollisionDebugObjectView *const related = source_168;
    if (this == related) {
        int width = related->source_width_4ba * facing_104;
        if (width >= 300)
            width = 300;
        g_render_mode_manager.draw_rect(
            static_cast<float>((x_ec + g_secondary_animation_x_offset) * g_secondary_animation_scale),
            static_cast<float>((g_secondary_animation_y_origin - y_f0) * g_secondary_animation_scale),
            static_cast<float>((width + x_ec + g_secondary_animation_x_offset) * g_secondary_animation_scale),
            static_cast<float>((4.0 - y_f0 + g_secondary_animation_y_origin) * g_secondary_animation_scale),
            0xFFFF0000u, 1);
    }
}
#undef LINE
#undef DX
#undef DY

} // namespace th123
