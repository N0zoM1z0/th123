#include "battle/Collision.hpp"
#include <stddef.h>

// TH123 body collision uses the native fighter fields at 0x564 and 0x744.

namespace th123 {

// Each byte remembers which fighter owns one stage-boundary side.  The target
// stores -1 while no owner is latched and player indices 0/1 otherwise.
signed char g_body_collision_edge_owner_a = -1;
signed char g_body_collision_edge_owner_b = -1;

// Pointer-only views of the verified TH123 fighter and battle-manager prefixes.
struct BodyCollisionFighter {
    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
    float x_velocity_f4;
    unsigned char unknown_0f8[0x104-0xf8];
    unsigned char facing_104;
    unsigned char unknown_105[0x158-0x105];
    FighterFrame *frame_158;
    unsigned char unknown_15c[0x564-0x15c];
    float x_scale_564;
    unsigned char unknown_568[0x744-0x568];
    float body_overlap_x_744;
    float body_overlap_y_748;
    float peer_component_74c;
};
typedef char body_collision_fighter_scale_offset[offsetof(BodyCollisionFighter,x_scale_564)==0x564?1:-1];
typedef char body_collision_fighter_overlap_offset[offsetof(BodyCollisionFighter,body_overlap_x_744)==0x744?1:-1];
typedef char body_collision_fighter_peer_offset[offsetof(BodyCollisionFighter,peer_component_74c)==0x74c?1:-1];

struct BodyCollisionContext {
    unsigned char reserved_00[0x0c];
    BodyCollisionFighter *body[2];
    void resolve_fighter_body_collision();
};
typedef char BodyContextFighterOffset[offsetof(BodyCollisionContext, body)==0xc?1:-1];

void BodyCollisionContext::resolve_fighter_body_collision()
{
    body[0]->body_overlap_x_744 = 0.0f;
    body[1]->body_overlap_x_744 = 0.0f;

    if (body[0]->frame_158->body_aabb_54 == 0 ||
        body[1]->frame_158->body_aabb_54 == 0) {
        return;
    }

    float first_coupled_motion;
    float second_coupled_motion;
    float first_motion;
    float second_motion;
    first_motion =
        body[0]->x_scale_564 * body[0]->x_velocity_f4;
    second_motion =
        body[1]->x_scale_564 * body[1]->x_velocity_f4;
    first_coupled_motion =
        (body[1]->peer_component_74c + body[0]->x_velocity_f4) *
        body[0]->x_scale_564;
    second_coupled_motion =
        (body[0]->peer_component_74c + body[1]->x_velocity_f4) *
        body[1]->x_scale_564;

    // Target +0x08 is a boundary byte until edge resolution finishes, then
    // a float separation. Only the member written in the active phase is read.
    union BoundarySeparationScratch {
        signed char boundary;
        float separation;
    } first_scratch;
    first_scratch.boundary = reinterpret_cast<Fighter *>(body[0])->classify_fighter_x_boundary();
    signed char second_boundary = reinterpret_cast<Fighter *>(body[1])->classify_fighter_x_boundary();

    if (g_body_collision_edge_owner_b == 0) {
        if (first_scratch.boundary != -1) {
            g_body_collision_edge_owner_b = -1;
        }
    } else if (g_body_collision_edge_owner_b == 1 && second_boundary != -1) {
        g_body_collision_edge_owner_b = -1;
    }

    if (g_body_collision_edge_owner_a == 0) {
        if (first_scratch.boundary != 1) {
            g_body_collision_edge_owner_a = -1;
        }
    } else if (g_body_collision_edge_owner_a == 1 && second_boundary != 1) {
        g_body_collision_edge_owner_a = -1;
    }

    WorldAabb first_box;
    WorldAabb second_box;
    if (first_scratch.boundary == -1 && g_body_collision_edge_owner_b < 0) {
        g_body_collision_edge_owner_b = 0;
    } else if (second_boundary == -1 && g_body_collision_edge_owner_b < 0) {
        g_body_collision_edge_owner_b = 1;
    }
    if (first_scratch.boundary == 1 && g_body_collision_edge_owner_a < 0) {
        g_body_collision_edge_owner_a = 0;
    } else if (second_boundary == 1 && g_body_collision_edge_owner_a < 0) {
        g_body_collision_edge_owner_a = 1;
    }

    reinterpret_cast<CollisionContext *>(this)->transform_local_aabb_to_world(
        reinterpret_cast<const ActorPosition *>(body[0]),
        body[0]->frame_158->body_aabb_54,
        &first_box);
    reinterpret_cast<CollisionContext *>(this)->transform_local_aabb_to_world(
        reinterpret_cast<const ActorPosition *>(body[1]),
        body[1]->frame_158->body_aabb_54,
        &second_box);
    if (reinterpret_cast<CollisionContext *>(this)->test_and_accumulate_float_aabb_overlap(&first_box, &second_box) == 0) {
        return;
    }
    reinterpret_cast<CollisionContext *>(this)->reset_collision_extents();

    if (first_scratch.boundary == -1 && g_body_collision_edge_owner_b == 0) {
        body[1]->x_ec -= second_box.right - first_box.left - 1.0;
        if (!(first_coupled_motion *
                    static_cast<signed char>(body[0]->facing_104) +
                second_coupled_motion *
                    static_cast<signed char>(body[1]->facing_104) >=
            0.0f)) {
            return;
        }
        if (!(static_cast<signed char>(body[1]->facing_104) *
                second_coupled_motion >= 0.0f)) {
            return;
        }
        body[0]->body_overlap_x_744 = -first_coupled_motion;
        body[1]->body_overlap_x_744 = -second_coupled_motion;
        return;
    }

    if (second_boundary == -1 && g_body_collision_edge_owner_b == 1) {
        body[0]->x_ec -= first_box.right - second_box.left - 1.0;
        if (!(second_coupled_motion *
                    static_cast<signed char>(body[1]->facing_104) +
                first_coupled_motion *
                    static_cast<signed char>(body[0]->facing_104) >=
            0.0f)) {
            return;
        }
        if (!(static_cast<signed char>(body[0]->facing_104) *
                first_coupled_motion >= 0.0f)) {
            return;
        }
        body[0]->body_overlap_x_744 = -first_coupled_motion;
        body[1]->body_overlap_x_744 = -second_coupled_motion;
        return;
    }

    if (second_boundary == 1 && g_body_collision_edge_owner_a == 1) {
        body[0]->x_ec += second_box.right - first_box.left - 1.0;
        if (!(second_coupled_motion *
                    static_cast<signed char>(body[1]->facing_104) +
                first_coupled_motion *
                    static_cast<signed char>(body[0]->facing_104) <=
            0.0f)) {
            return;
        }
        if (!(static_cast<signed char>(body[0]->facing_104) *
                first_coupled_motion <= 0.0f)) {
            return;
        }
        body[0]->body_overlap_x_744 = -first_coupled_motion;
        body[1]->body_overlap_x_744 = -second_coupled_motion;
        return;
    }

    if (first_scratch.boundary == 1 && g_body_collision_edge_owner_a == 0) {
        body[1]->x_ec += first_box.right - second_box.left - 1.0;
        if (!(first_coupled_motion *
                    static_cast<signed char>(body[0]->facing_104) +
                second_coupled_motion *
                    static_cast<signed char>(body[1]->facing_104) <=
            0.0f)) {
            return;
        }
        if (!(static_cast<signed char>(body[1]->facing_104) *
                second_coupled_motion <= 0.0f)) {
            return;
        }
        body[0]->body_overlap_x_744 = -first_coupled_motion;
        body[1]->body_overlap_x_744 = -second_coupled_motion;
        return;
    }

    // Both ordinary separation paths share one averaged horizontal velocity.
    float average_motion;
    if (!(first_box.left + first_box.right >
            second_box.right + second_box.left) &&
        (first_box.left + first_box.right !=
             second_box.right + second_box.left ||
         !(first_box.top + first_box.bottom <
               second_box.top + second_box.bottom))) {
        first_scratch.separation = first_box.right - second_box.left - 1.0;
        if (first_scratch.separation < 0.0f) {
            first_scratch.separation = 0.0f;
        }
        if (static_cast<char>(
                reinterpret_cast<Fighter *>(body[0])->test_proposed_x_against_stage_height(
                    -first_scratch.separation * 0.5)) == 0) {
            body[0]->x_ec -= first_scratch.separation * 0.5;
        }
        if (static_cast<char>(
                reinterpret_cast<Fighter *>(body[1])->test_proposed_x_against_stage_height(
                    first_scratch.separation * 0.5)) == 0) {
            body[1]->x_ec += first_scratch.separation * 0.5;
        }

        if (!(second_motion *
                  static_cast<signed char>(body[1]->facing_104) <=
              first_motion *
                  static_cast<signed char>(body[0]->facing_104))) {
            return;
        }
        average_motion =
            (second_coupled_motion *
                 static_cast<signed char>(body[1]->facing_104) +
             first_coupled_motion *
                 static_cast<signed char>(body[0]->facing_104)) * 0.5;
        // Round each directional velocity before subtracting its old motion.
        second_coupled_motion =
            average_motion * static_cast<signed char>(body[1]->facing_104);
        first_coupled_motion =
            static_cast<signed char>(body[0]->facing_104) * average_motion;
        first_motion = first_coupled_motion - first_motion;
        second_motion = second_coupled_motion - second_motion;
        body[0]->body_overlap_x_744 = first_motion;
        body[1]->body_overlap_x_744 = second_motion;
        return;
    }

    first_scratch.separation = second_box.right - first_box.left - 1.0;
    if (first_scratch.separation < 0.0f) {
        first_scratch.separation = 0.0f;
    }
    const double half_separation = first_scratch.separation * 0.5;
    if (static_cast<char>(
            reinterpret_cast<Fighter *>(body[0])->test_proposed_x_against_stage_height(half_separation)) == 0) {
        body[0]->x_ec += half_separation;
    }
    if (static_cast<char>(
            reinterpret_cast<Fighter *>(body[1])->test_proposed_x_against_stage_height(
                -first_scratch.separation * 0.5)) == 0) {
        body[1]->x_ec -= half_separation;
    }

    if (!(static_cast<signed char>(body[0]->facing_104) * first_motion <=
          static_cast<signed char>(body[1]->facing_104) * second_motion)) {
        return;
    }
    average_motion =
        (second_coupled_motion *
             static_cast<signed char>(body[1]->facing_104) +
         first_coupled_motion *
             static_cast<signed char>(body[0]->facing_104)) * 0.5;
    second_coupled_motion =
        average_motion * static_cast<signed char>(body[1]->facing_104);
    first_coupled_motion =
        static_cast<signed char>(body[0]->facing_104) * average_motion;
    body[0]->body_overlap_x_744 = first_coupled_motion - body[0]->x_velocity_f4;
    body[1]->body_overlap_x_744 = second_coupled_motion - body[1]->x_velocity_f4;
}

} // namespace th123
