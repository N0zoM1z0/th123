#include "characters/FighterInputPolicy.hpp"
#include <cmath>
namespace th123 {

class ReimuInputPolicyView : public FighterInputPolicyView {
public:
    virtual void dispatch_input();
};

#define FIELD(type, offset) (*reinterpret_cast<type *>(reinterpret_cast<unsigned char *>(this) + (offset)))
#define I(offset) FIELD(int, offset)
#define U(offset) FIELD(unsigned, offset)
#define S(offset) FIELD(short, offset)
#define C(offset) FIELD(signed char, offset)
#define B(offset) FIELD(unsigned char, offset)
#define F(offset) FIELD(float, offset)
#define FRONT (*reinterpret_cast<FighterInputSequenceView *>(reinterpret_cast<unsigned char *>(this) + 0x5E8)->at(0))
#define SURFACE (is_grounded_input() != 0)
#define PERMITTED ((S(0x13C) > 299 && I(0x190) != 0 && I(0x190) != 3) || S(0x13C) < 300)
#define PERMITTED_REV ((S(0x13C) > 299 && I(0x190) != 3 && I(0x190) != 0) || S(0x13C) < 300)
#define OVERRIDE(flag) (S(0x13C) >= 500 && S(0x13C) <= 599 && B(flag) == 0)
#define COMMAND_OK(key, flag) (window <= command_window(key) || OVERRIDE(flag))
#define INPUT_SNAPSHOT FIELD(InputSnapshot, 0x774)
#define UP (I(0x758) > 0 || INPUT_SNAPSHOT.vertical > 0)
#define FORWARD (I(0x754) * C(0x104) > 0 || INPUT_SNAPSHOT.horizontal * C(0x104) > 0)
#define SKILL_CARD(key, flag) { if (B(flag) == 0) { I(0x4C8) += 1; B(flag) = 1; } update_skill_state(); consume_skill_card(); finalize_skill(key, window); return; }
#define DISPATCH(key, flag) { if (B(flag) == 0) { I(0x4C8) += 1; B(flag) = 1; } update_skill_state(); finalize_skill(key, window); return; }
#define ACTION(key) { F(0x12C) = 0.0f; set_action(key); reset_input_snapshot(); return; }

void ReimuInputPolicyView::dispatch_input()
{
    short const window = *reinterpret_cast<short *>(FIELD(unsigned char *, 0x15C) + 0x12);
    unsigned const flags = *reinterpret_cast<unsigned *>(FIELD(unsigned char *, 0x158) + 0x4C);
    unsigned const primary = flags & 0x20;
    unsigned const secondary = flags & 0x200000;
    if (gate_487890()) return;
    if (primary || secondary) {
        if (U(0x7C8) >= 700 && U(0x7C8) < 800) {
            set_action(static_cast<unsigned short>(U(0x7C8)));
            pack_input();
            return;
        }
    }
    if (primary || secondary) {
        if (static_cast<unsigned char>(is_at_stage_surface()) & static_cast<unsigned char>(B(0x4C4) == 0)) {
            if (secondary && window >= 10 && gate_487900()) return;
            if (gate_487990()) return;
            if (gate_489e90(window, secondary)) return;
            if (gate_48a220(window, secondary)) return;
        } else {
            if (gate_487ab0()) return;
            int const count = (I(0x52C) == 10) + 2;
            if (gate_48a380(window, secondary, count, 2)) return;
            if (gate_48a470(window, secondary, count, 2)) return;
            if (gate_48a560(window, secondary, count)) return;
        }
    }
    if (S(0x84C) != 0) return;
    if (!primary) return;
    if (S(0x524) == 0) {
        if (SURFACE) {
            if (((U(0x770) > 0 && U(0x770) < 3) || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[5]) > 0) && front_ready(0) && B(0x836) == 0) {
                if (gate_48a700(window)) return;
                if (FRONT >= 100 && FRONT <= 199 && window <= 50 && PERMITTED_REV) {
                    switch (FRONT) {
                    case 100: SKILL_CARD(500, 0x800);
                    case 101: SKILL_CARD(520, 0x801);
                    case 102: SKILL_CARD(540, 0x802);
                    case 103: SKILL_CARD(560, 0x803);
                    case 104: SKILL_CARD(505, 0x800);
                    case 105: SKILL_CARD(525, 0x801);
                    case 106:
                        if (B(0x8BA) == 0) {
                            if (B(0x802) == 0) { I(0x4C8) += 1; B(0x802) = 1; }
                            update_skill_state();
                            B(0x8BA) = 1;
                            consume_skill_card();
                            finalize_skill(545, window);
                            return;
                        }
                        break;
                    case 107: SKILL_CARD(565, 0x803);
                    case 108: SKILL_CARD(510, 0x800);
                    case 109: SKILL_CARD(530, 0x801);
                    case 110: SKILL_CARD(550, 0x802);
                    case 111: SKILL_CARD(570, 0x803);
                    }
                }
                if (window <= 100 && FRONT >= 200 && FRONT <= 299 && I(0x754) == 0 && PERMITTED) {
                    pack_input();
                    switch (FRONT) {
                    case 200: finalize_command(600, window); return;
                    case 201: finalize_command(601, window); return;
                    case 204: finalize_command(604, window); return;
                    case 206: finalize_command(606, window); return;
                    case 207: finalize_command(607, window); return;
                    case 208: finalize_command(608, window); return;
                    case 209: finalize_command(609, window); return;
                    case 210: finalize_command(610, window); return;
                    case 214: finalize_command(614, window); return;
                    case 219: finalize_command(619, window); return;
                    }
                }
            }
            if (can_use_skill()) {
                if (U(0x7C8) & 0x4000) {
                    if (C(0x6AE) >= 1 && COMMAND_OK(551, 0x802)) DISPATCH(551, 0x802);
                    if (B(0x8BA) == 0 && C(0x6AA) >= 1 && COMMAND_OK(546, 0x802)) {
                        if (B(0x802) == 0) { I(0x4C8) += 1; B(0x802) = 1; }
                        update_skill_state();
                        finalize_skill(546, window);
                        B(0x8BA) = 1;
                        return;
                    }
                    if (C(0x6AA) == 0 && C(0x6AE) == 0 && COMMAND_OK(541, 0x802)) DISPATCH(541, 0x802);
                }
                if (U(0x7C8) & 0x2000) {
                    if (C(0x6AE) >= 1 && COMMAND_OK(550, 0x802)) DISPATCH(550, 0x802);
                    if (B(0x8BA) == 0 && C(0x6AA) >= 1 && COMMAND_OK(545, 0x802)) {
                        if (B(0x802) == 0) { I(0x4C8) += 1; B(0x802) = 1; }
                        update_skill_state();
                        finalize_skill(545, window);
                        B(0x8BA) = 1;
                        return;
                    }
                    if (C(0x6AA) == 0 && C(0x6AE) == 0 && COMMAND_OK(540, 0x802)) DISPATCH(540, 0x802);
                }
                if (U(0x7C8) & 0x400) {
                    if (C(0x6AF) >= 1 && COMMAND_OK(571, 0x803)) DISPATCH(571, 0x803);
                    if (C(0x6AB) >= 1 && COMMAND_OK(566, 0x803)) DISPATCH(566, 0x803);
                    if (COMMAND_OK(561, 0x803)) DISPATCH(561, 0x803);
                }
                if (U(0x7C8) & 0x200) {
                    if (C(0x6AF) >= 1 && COMMAND_OK(570, 0x803)) DISPATCH(570, 0x803);
                    if (C(0x6AB) >= 1 && COMMAND_OK(565, 0x803)) DISPATCH(565, 0x803);
                    if (COMMAND_OK(560, 0x803)) DISPATCH(560, 0x803);
                }
                if (U(0x7C8) & 0x40) {
                    if (C(0x6AD) >= 1 && COMMAND_OK(531, 0x801)) DISPATCH(531, 0x801);
                    if (C(0x6A9) >= 1 && COMMAND_OK(526, 0x801)) DISPATCH(526, 0x801);
                    if (COMMAND_OK(521, 0x801)) DISPATCH(521, 0x801);
                }
                if (U(0x7C8) & 0x20) {
                    if (C(0x6AD) >= 1 && COMMAND_OK(530, 0x801)) DISPATCH(530, 0x801);
                    if (C(0x6A9) >= 1 && COMMAND_OK(525, 0x801)) DISPATCH(525, 0x801);
                    if (COMMAND_OK(520, 0x801)) DISPATCH(520, 0x801);
                }
                if (U(0x7C8) & 4) {
                    if (C(0x6AC) >= 1 && COMMAND_OK(511, 0x800)) DISPATCH(511, 0x800);
                    if (C(0x6A8) >= 1 && COMMAND_OK(506, 0x800)) DISPATCH(506, 0x800);
                    if (COMMAND_OK(500, 0x800)) DISPATCH(501, 0x800);
                }
                if (U(0x7C8) & 2) {
                    if (C(0x6AC) >= 1 && COMMAND_OK(510, 0x800)) DISPATCH(510, 0x800);
                    if (C(0x6A8) >= 1 && COMMAND_OK(505, 0x800)) DISPATCH(505, 0x800);
                    if (COMMAND_OK(500, 0x800)) DISPATCH(500, 0x800);
                }
            }
        } else {
            if (((U(0x770) > 0 && U(0x770) < 3) || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[5]) > 0) && front_ready(0) && B(0x836) == 0) {
                if (FRONT >= 100 && FRONT <= 199 && window <= 50 && PERMITTED_REV) {
                    switch (FRONT) {
                    case 100: SKILL_CARD(502, 0x800);
                    case 101: SKILL_CARD(522, 0x801);
                    case 102: SKILL_CARD(540, 0x802);
                    case 104: SKILL_CARD(507, 0x800);
                    case 105: SKILL_CARD(527, 0x801);
                    case 106:
                        if (B(0x8BA) == 0) {
                            if (B(0x802) == 0) { I(0x4C8) += 1; B(0x802) = 1; }
                            update_skill_state();
                            B(0x8BA) = 1;
                            consume_skill_card();
                            finalize_skill(545, window);
                            return;
                        }
                        break;
                    case 108: SKILL_CARD(512, 0x800);
                    case 111: SKILL_CARD(572, 0x803);
                    }
                }
                if (window <= 100 && FRONT >= 200 && FRONT <= 299 && I(0x754) == 0 && PERMITTED) {
                    switch (FRONT) {
                    case 200: finalize_command(650, window); return;
                    case 201: finalize_command(651, window); return;
                    case 207: finalize_command(657, window); return;
                    case 208: finalize_command(658, window); return;
                    }
                }
            }
            if (can_use_skill()) {
                if (U(0x7C8) & 0x4000) {
                    if (B(0x8BA) == 0 && C(0x6AA) >= 1 && COMMAND_OK(546, 0x802)) {
                        if (B(0x802) == 0) { I(0x4C8) += 1; B(0x802) = 1; }
                        update_skill_state();
                        finalize_skill(546, window);
                        B(0x8BA) = 1;
                        return;
                    }
                    if (C(0x6AA) == 0 && C(0x6AE) == 0 && COMMAND_OK(541, 0x802)) DISPATCH(541, 0x802);
                }
                if (U(0x7C8) & 0x2000) {
                    if (B(0x8BA) == 0 && C(0x6AA) >= 1 && COMMAND_OK(545, 0x802)) {
                        if (B(0x802) == 0) { I(0x4C8) += 1; B(0x802) = 1; }
                        update_skill_state();
                        finalize_skill(545, window);
                        B(0x8BA) = 1;
                        return;
                    }
                    if (C(0x6AA) == 0 && C(0x6AE) == 0 && COMMAND_OK(540, 0x802)) DISPATCH(540, 0x802);
                }
                if ((U(0x7C8) & 0x400) && C(0x6AF) >= 1 && COMMAND_OK(573, 0x803)) DISPATCH(573, 0x803);
                if ((U(0x7C8) & 0x200) && C(0x6AF) >= 1 && COMMAND_OK(572, 0x803)) DISPATCH(572, 0x803);
                if (U(0x7C8) & 0x40) {
                    if (C(0x6A9) >= 1 && COMMAND_OK(528, 0x801)) DISPATCH(528, 0x801);
                    if (C(0x6A9) == 0 && C(0x6AD) == 0 && COMMAND_OK(523, 0x801)) DISPATCH(523, 0x801);
                }
                if (U(0x7C8) & 0x20) {
                    if (C(0x6A9) >= 1 && COMMAND_OK(527, 0x801)) DISPATCH(527, 0x801);
                    if (C(0x6A9) == 0 && C(0x6AD) == 0 && COMMAND_OK(522, 0x801)) DISPATCH(522, 0x801);
                }
                if (U(0x7C8) & 4) {
                    if (C(0x6AC) >= 1 && COMMAND_OK(513, 0x800)) DISPATCH(513, 0x800);
                    if (C(0x6A8) >= 1 && COMMAND_OK(508, 0x800)) DISPATCH(508, 0x800);
                    if (C(0x6A8) == 0 && C(0x6AC) == 0 && COMMAND_OK(502, 0x800)) DISPATCH(503, 0x800);
                }
                if (U(0x7C8) & 2) {
                    if (C(0x6AC) >= 1 && COMMAND_OK(512, 0x800)) DISPATCH(512, 0x800);
                    if (C(0x6A8) >= 1 && COMMAND_OK(507, 0x800)) DISPATCH(507, 0x800);
                    if (C(0x6A8) == 0 && C(0x6AC) == 0 && COMMAND_OK(502, 0x800)) DISPATCH(502, 0x800);
                }
            }
        }
    }

    if ((U(0x794) > 0 && U(0x794) < 3) || I(0x75C) == 2 || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[0]) > 0) {
        if (SURFACE) {
            if (S(0x13C) == 200 && I(0x758) == 0 && FORWARD && window <= command_window(305)) ACTION(305);
            if (PERMITTED) {
                if (UP && FORWARD && window <= command_window(304)) ACTION(304);
                if (UP && window <= command_window(303)) ACTION(303);
                if (I(0x758) == 0 && FORWARD && window <= command_window(302)) ACTION(302);
            }
            if (PERMITTED && I(0x758) >= 0 && (I(0x754) * C(0x104) < 0 || INPUT_SNAPSHOT.horizontal * C(0x104) < 0)
                && (window <= command_window(330) || S(0x13C) == 330)) ACTION(330);
            if (S(0x13C) > 299 && I(0x190) != 0 && I(0x190) != 3) {
                if (S(0x13C) == 321) ACTION(322);
                if (S(0x13C) == 320) ACTION(321);
                if (S(0x13C) == 300) ACTION(320);
            }
            float const delta = F(0xEC) - *reinterpret_cast<float *>(FIELD(unsigned char *, 0x170) + 0xEC);
            float const distance = static_cast<float>(std::fabs(delta));
            if (distance > 120.0 && window <= command_window(301) && PERMITTED) ACTION(301);
            if (window <= command_window(300) && PERMITTED) ACTION(300);
        } else {
            if (PERMITTED) {
                if ((I(0x758) < 0 || INPUT_SNAPSHOT.vertical < 0) && I(0x754) == 0
                    && window <= command_window(309)) ACTION(309);
                if (UP && window <= command_window(308)) ACTION(308);
                if (I(0x758) == 0 && FORWARD && window <= command_window(307)) ACTION(307);
                if (window <= command_window(306) && PERMITTED) ACTION(306);
            }
        }
    }

    if ((U(0x798) > 0 && U(0x798) < 3) || I(0x760) == 2 || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[1]) > 0) {
        if (SURFACE) {
            if (S(0x13C) == 200 && I(0x758) == 0 && FORWARD && window <= command_window(408)) ACTION(408);
            if (PERMITTED) {
                if (UP && FORWARD && window <= command_window(402) && S(0x49E) >= 200) ACTION(402);
                if (UP && window <= command_window(402) && S(0x49E) >= 200) ACTION(402);
                if (I(0x758) == 0 && FORWARD && window <= command_window(401) && S(0x49E) >= 200) ACTION(401);
                if (window <= command_window(400) && S(0x49E) >= 200 && PERMITTED) ACTION(400);
            }
        } else {
            if (PERMITTED) {
                if (UP && window <= command_window(406) && S(0x49E) >= 200) ACTION(406);
                if (window <= command_window(404) && S(0x49E) >= 200 && PERMITTED) ACTION(404);
            }
        }
    }
    if ((U(0x79C) > 0 && U(0x79C) < 3) || I(0x764) == 2 || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[2]) > 0) {
        if (SURFACE) {
            if (S(0x13C) == 200 && I(0x758) == 0 && FORWARD && window <= command_window(418)) ACTION(418);
            if (S(0x49E) >= 200 && PERMITTED) {
                if (UP && FORWARD && window <= command_window(412)) ACTION(412);
                if (UP && window <= command_window(412)) ACTION(412);
                if (I(0x758) == 0 && FORWARD && window <= command_window(410)) ACTION(410);
                if (window <= command_window(410) && PERMITTED) ACTION(410);
            }
        } else {
            if (S(0x49E) >= 200 && PERMITTED) {
                if (UP && window <= command_window(416)) ACTION(416);
                if (window <= command_window(414) && PERMITTED) ACTION(414);
            }
        }
    }
}

#undef ACTION
#undef DISPATCH
#undef SKILL_CARD
#undef FORWARD
#undef UP
#undef INPUT_SNAPSHOT
#undef COMMAND_OK
#undef OVERRIDE
#undef PERMITTED_REV
#undef PERMITTED
#undef SURFACE
#undef FRONT
#undef F
#undef B
#undef C
#undef S
#undef U
#undef I
#undef FIELD
} // namespace th123
