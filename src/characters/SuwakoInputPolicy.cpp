#include "characters/FighterInputPolicy.hpp"
#include <cmath>
namespace th123 {

extern int rand_mod(int limit); // 0x004099F0

class SuwakoInputPolicyView : public FighterInputPolicyView {
public:
    virtual void dispatch_input();

    int finalize_skill_with_sub(int action, int sub, int window); // 0x00487BE0
    void call_487c20();                                           // 0x00487C20
};

#define FIELD(type, offset) (*reinterpret_cast<type *>(reinterpret_cast<unsigned char *>(this) + (offset)))
#define I(offset) FIELD(int, offset)
#define U(offset) FIELD(unsigned, offset)
#define S(offset) FIELD(short, offset)
#define C(offset) FIELD(signed char, offset)
#define B(offset) FIELD(unsigned char, offset)
#define F(offset) FIELD(float, offset)
#define STANCE (*reinterpret_cast<unsigned short *>(FIELD(unsigned char *, 0x158) + 0xA0))
#define FRONT (*reinterpret_cast<FighterInputSequenceView *>(reinterpret_cast<unsigned char *>(this) + 0x5E8)->at(0))
#define SURFACE (is_grounded_input() != 0)
#define PERMITTED ((S(0x13C) > 299 && I(0x190) != 0 && I(0x190) != 3) || S(0x13C) < 300)
#define PERMITTED_REV ((S(0x13C) > 299 && I(0x190) != 3 && I(0x190) != 0) || S(0x13C) < 300)
#define OVERRIDE(flag) (S(0x13C) >= 500 && S(0x13C) <= 599 && B(flag) == 0)
#define COMMAND_OK(key, flag) (window <= command_window(key) || OVERRIDE(flag))
#define INPUT_SNAPSHOT FIELD(InputSnapshot, 0x774)
#define UP (I(0x758) > 0 || INPUT_SNAPSHOT.vertical > 0)
#define FORWARD (I(0x754) * C(0x104) > 0 || INPUT_SNAPSHOT.horizontal * C(0x104) > 0)
#define BACKWARD (I(0x754) * C(0x104) < 0 || INPUT_SNAPSHOT.horizontal * C(0x104) < 0)
#define SKILL_CARD(key, flag) { if (B(flag) == 0) { I(0x4C8) += 1; B(flag) = 1; } update_skill_state(); consume_skill_card(); finalize_skill(key, window); return; }
#define SKILL_CARD_SUB(key, sub, flag) { if (B(flag) == 0) { I(0x4C8) += 1; B(flag) = 1; } update_skill_state(); consume_skill_card(); finalize_skill_with_sub(key, sub, window); return; }
#define DISPATCH(key, flag) { if (B(flag) == 0) { I(0x4C8) += 1; B(flag) = 1; } update_skill_state(); finalize_skill(key, window); return; }
#define DISPATCH_SUB(key, sub, flag) { if (B(flag) == 0) { I(0x4C8) += 1; B(flag) = 1; } update_skill_state(); finalize_skill_with_sub(key, sub, window); return; }
#define ACTION(key) { F(0x12C) = 0.0f; set_action(key); reset_input_snapshot(); return; }

void SuwakoInputPolicyView::dispatch_input()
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
            if (secondary && window >= 10 && STANCE == 0 && gate_487900()) return;
            if (gate_487990()) return;
            if (STANCE == 0 && gate_489e90(window, secondary)) return;
            if (STANCE == 2) {
                if (((I(0x758) < 0 && I(0x754) == 0) || (I(0x758) < 0 && I(0x754) == 0 && window >= 40))
                    && (window <= command_window(208) || secondary) && PERMITTED) {
                    F(0x12C) = 0.0f;
                    pack_input();
                    set_action_with_sub(208, 4);
                    return;
                }
                if (((I(0x758) < 0 && C(0x104) * I(0x754) > 0) || (I(0x758) < 0 && C(0x104) * I(0x754) > 0 && window >= 40))
                    && (window <= command_window(209) || secondary) && PERMITTED) {
                    F(0x12C) = 0.0f;
                    pack_input();
                    set_action_with_sub(209, 4);
                    return;
                }
                if (((I(0x758) < 0 && C(0x104) * I(0x754) < 0) || (I(0x758) < 0 && C(0x104) * I(0x754) < 0 && window >= 40))
                    && (window <= command_window(210) || secondary) && PERMITTED) {
                    F(0x12C) = 0.0f;
                    pack_input();
                    set_action_with_sub(210, 4);
                    return;
                }
            }
            if (STANCE == 2) {
                if ((((U(0x7C4) & 1) && C(0x104) == 1) || ((U(0x7C4) & 2) && C(0x104) == -1)
                    || (U(0x768) > 0 && I(0x758) == 0 && C(0x104) * I(0x754) > 0))
                    && S(0x13C) != 206 && (window <= command_window(206) || secondary) && PERMITTED) {
                    F(0x12C) = 0.0f;
                    pack_input();
                    set_action(206);
                    return;
                }
                if ((((U(0x7C4) & 2) && C(0x104) == 1) || ((U(0x7C4) & 1) && C(0x104) == -1)
                    || (U(0x768) > 0 && I(0x758) == 0 && C(0x104) * I(0x754) < 0))
                    && S(0x13C) != 207 && (window <= command_window(207) || secondary) && PERMITTED) {
                    F(0x12C) = 0.0f;
                    pack_input();
                    set_action(207);
                    return;
                }
            }
            if (STANCE == 0 && gate_48a220(window, secondary)) return;
        } else {
            if (gate_487ab0()) return;
            int const count = (I(0x52C) == 10) + 2;
            if (gate_48a380(window, secondary, count, 2)) return;
            if (gate_48a470(window, secondary, count, 2)) return;
            if (U(0x768) >= 1 && (F(0xF8) <= 0.0f || F(0xF0) > 100.0) && S(0x49E) >= 200
                && (window <= command_window(214) || secondary) && PERMITTED) {
                if (I(0x754) != 0 || I(0x758) != 0) {
                    if (I(0x758) > 0) {
                        int const dir = C(0x104) * I(0x754);
                        if (dir > 0) {
                            set_action(219);
                            return;
                        }
                        if (dir < 0) {
                            set_action_with_sub(219, 3);
                            return;
                        }
                        set_action(218);
                        return;
                    }
                    call_487c20();
                    F(0x12C) = 0.0f;
                    int const dir = C(0x104) * I(0x754);
                    if (dir > 0) F(0x7E0) = 1.0f;
                    if (dir < 0) F(0x7E0) = -1.0f;
                    if (dir == 0) F(0x7E0) = 0.0f;
                    pack_input();
                    set_action(214);
                    return;
                }
            }
        }
    }
    if (S(0x84C) != 0) return;
    if (!primary) return;
    if (S(0x524) == 0) {
        if (SURFACE) {
            if (((U(0x770) > 0 && U(0x770) < 3) || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[5]) > 0) && front_ready(0) && B(0x836) == 0) {
                if (I(0x758) > 0 && window <= command_window(690) && FRONT == 111 && PERMITTED) {
                    I(0x898) = rand_mod(4) + 1;
                }
                if ((STANCE == 0 || STANCE == 2) && gate_48a700(window)) return;
                if (FRONT >= 100 && FRONT <= 199 && window <= 50 && PERMITTED_REV) {
                    switch (FRONT) {
                    case 100: if (STANCE == 1) SKILL_CARD(500, 0x800); break;
                    case 101:
                        if (STANCE == 0) SKILL_CARD(520, 0x801);
                        if (STANCE == 1) SKILL_CARD_SUB(520, 6, 0x801);
                        if (STANCE == 2) SKILL_CARD(522, 0x801);
                        break;
                    case 102:
                        if (STANCE == 1 && S(0x13C) != 540 && S(0x13C) != 541) SKILL_CARD(540, 0x802);
                        break;
                    case 103:
                        if (STANCE == 0) SKILL_CARD(560, 0x803);
                        if (STANCE == 2) SKILL_CARD(562, 0x803);
                        break;
                    case 104:
                        if (STANCE == 0) SKILL_CARD(505, 0x800);
                        if (STANCE == 2) SKILL_CARD(507, 0x800);
                        break;
                    case 105: if (STANCE == 2) SKILL_CARD(525, 0x801); break;
                    case 106: if (STANCE == 1) SKILL_CARD(545, 0x802); break;
                    case 107:
                        if (STANCE == 1) SKILL_CARD(567, 0x803);
                        if (STANCE == 0) SKILL_CARD(565, 0x803);
                        break;
                    case 108:
                        if (STANCE == 0) SKILL_CARD(510, 0x800);
                        if (STANCE == 2) SKILL_CARD(512, 0x800);
                        break;
                    case 110: if (STANCE == 1) SKILL_CARD(550, 0x802); break;
                    case 111:
                        if (STANCE == 0) {
                            if (B(0x803) == 0) {
                                I(0x4C8) += 1;
                                B(0x803) = 1;
                            }
                            update_skill_state();
                            finalize_skill(690, window);
                            I(0x898) = rand_mod(4) + 1;
                            return;
                        }
                        break;
                    }
                }
                if (window <= 100 && FRONT >= 200 && FRONT <= 299 && I(0x754) == 0 && PERMITTED) {
                    switch (FRONT) {
                    case 200: if (STANCE == 0) { finalize_command(600, window); return; } break;
                    case 201: if (STANCE == 2) { finalize_command(601, window); return; } break;
                    case 202:
                        if (STANCE == 0) { finalize_command(602, window); return; }
                        if (STANCE == 1) { finalize_command(652, window); return; }
                        break;
                    case 203: if (STANCE == 2) { finalize_command(603, window); return; } break;
                    case 204: if (STANCE == 0) { finalize_command(604, window); return; } break;
                    case 205:
                        if (STANCE == 2) { finalize_command(605, window); return; }
                        if (STANCE == 1) { finalize_command(655, window); return; }
                        break;
                    case 206:
                        if (STANCE == 2) { finalize_command(656, window); return; }
                        if (STANCE == 0) { finalize_command(606, window); return; }
                        break;
                    case 208: if (STANCE == 0) { finalize_command(608, window); return; } break;
                    case 209: if (STANCE == 2) { finalize_command(609, window); return; } break;
                    case 210: finalize_command(610, window); return;
                    case 211: finalize_command(611, window); return;
                    case 212: if (STANCE == 1) { finalize_command(612, window); return; } break;
                    case 213: finalize_command(613, window); return;
                    case 214: finalize_command(614, window); return;
                    case 215: finalize_command(615, window); return;
                    case 216: finalize_command(616, window); return;
                    case 217: finalize_command(617, window); return;
                    case 218: finalize_command(618, window); return;
                    case 219: finalize_command(619, window); return;
                    }
                }
            }
            if (can_use_skill()) {
                if (U(0x7C8) & 0x400) {
                    if (C(0x6A9) >= 1 && COMMAND_OK(526, 0x801) && STANCE == 2) DISPATCH(526, 0x801);
                    if (C(0x6A9) == 0 && C(0x6AD) == 0 && COMMAND_OK(520, 0x801)) {
                        if (STANCE == 0) DISPATCH(520, 0x801);
                        if (STANCE == 1) DISPATCH_SUB(522, 6, 0x801);
                        if (STANCE == 2) DISPATCH(522, 0x801);
                    }
                }
                if (U(0x7C8) & 0x200) {
                    if (C(0x6A9) >= 1 && COMMAND_OK(525, 0x801) && STANCE == 2) DISPATCH(525, 0x801);
                    if (C(0x6A9) == 0 && C(0x6AD) == 0 && COMMAND_OK(520, 0x801)) {
                        if (STANCE == 0) DISPATCH(520, 0x801);
                        if (STANCE == 1) DISPATCH_SUB(520, 6, 0x801);
                        if (STANCE == 2) DISPATCH(522, 0x801);
                    }
                }
                if (U(0x7C8) & 0x40) {
                    if (C(0x6AC) >= 1 && COMMAND_OK(513, 0x800) && STANCE == 2) DISPATCH(513, 0x800);
                    if (C(0x6AC) >= 1 && COMMAND_OK(510, 0x800) && STANCE == 0) DISPATCH(511, 0x800);
                    if (C(0x6A8) >= 1 && COMMAND_OK(506, 0x800)) {
                        if (STANCE == 0) DISPATCH(506, 0x800);
                        if (STANCE == 2) DISPATCH(508, 0x800);
                    }
                    if (C(0x6A8) == 0 && C(0x6AC) == 0 && COMMAND_OK(501, 0x800) && STANCE == 1) DISPATCH(501, 0x800);
                }
                if (U(0x7C8) & 0x20) {
                    if (C(0x6AC) >= 1 && COMMAND_OK(510, 0x800) && STANCE == 2) DISPATCH(512, 0x800);
                    if (C(0x6AC) >= 1 && COMMAND_OK(510, 0x800) && STANCE == 0) DISPATCH(510, 0x800);
                    if (C(0x6A8) >= 1 && COMMAND_OK(505, 0x800)) {
                        if (STANCE == 2) DISPATCH(507, 0x800);
                        if (STANCE == 0) DISPATCH(505, 0x800);
                    }
                    if (C(0x6A8) == 0 && C(0x6AC) == 0 && COMMAND_OK(500, 0x800) && STANCE == 1) DISPATCH(500, 0x800);
                }
                if (U(0x7C8) & 4) {
                    if (C(0x6AE) >= 1 && COMMAND_OK(550, 0x802) && STANCE == 1) DISPATCH(551, 0x802);
                    if (C(0x6AA) >= 1 && COMMAND_OK(545, 0x802) && STANCE == 1) DISPATCH(546, 0x802);
                    if (((S(0x13C) >= 540 && S(0x13C) <= 544) || COMMAND_OK(540, 0x802)) && STANCE == 1 && S(0x13C) != 540 && S(0x13C) != 541) DISPATCH(541, 0x802);
                }
                if (U(0x7C8) & 2) {
                    if (C(0x6AE) >= 1 && COMMAND_OK(550, 0x802) && STANCE == 1) DISPATCH(550, 0x802);
                    if (C(0x6AA) >= 1 && COMMAND_OK(545, 0x802) && STANCE == 1) DISPATCH(545, 0x802);
                    if (((S(0x13C) >= 540 && S(0x13C) <= 544) || COMMAND_OK(540, 0x802)) && STANCE == 1 && S(0x13C) != 540 && S(0x13C) != 541) DISPATCH(540, 0x802);
                }
                if (U(0x7C8) & 0x40000000) {
                    if (C(0x6AB) >= 1 && COMMAND_OK(566, 0x803)) {
                        if (STANCE == 1) DISPATCH(568, 0x803);
                        if (STANCE == 0) DISPATCH(566, 0x803);
                    }
                    if (C(0x6AB) == 0 && C(0x6AF) == 0 && COMMAND_OK(561, 0x803)) {
                        if (STANCE == 0) DISPATCH(561, 0x803);
                        if (STANCE == 2) DISPATCH(563, 0x803);
                    }
                }
                if (U(0x7C8) & 0x20000000) {
                    if (C(0x6AB) >= 1 && COMMAND_OK(565, 0x803)) {
                        if (STANCE == 1) DISPATCH(567, 0x803);
                        if (STANCE == 0) DISPATCH(565, 0x803);
                    }
                    if (C(0x6AB) == 0 && C(0x6AF) == 0 && COMMAND_OK(560, 0x803)) {
                        if (STANCE == 0) DISPATCH(560, 0x803);
                        if (STANCE == 2) DISPATCH(562, 0x803);
                    }
                }
            }
        } else {
            if (((U(0x770) > 0 && U(0x770) < 3) || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[5]) > 0) && front_ready(0) && B(0x836) == 0) {
                if (FRONT >= 100 && FRONT <= 199 && window <= 50 && PERMITTED_REV) {
                    switch (FRONT) {
                    case 100: SKILL_CARD(502, 0x800);
                    case 102: SKILL_CARD(542, 0x802);
                    case 105: SKILL_CARD(527, 0x801);
                    case 106: SKILL_CARD(547, 0x802);
                    case 109: SKILL_CARD(532, 0x801);
                    case 110: SKILL_CARD(552, 0x802);
                    }
                }
                if (window <= 100 && FRONT >= 200 && FRONT <= 299 && I(0x754) == 0 && PERMITTED) {
                    switch (FRONT) {
                    case 201: finalize_command(651, window); return;
                    case 203: finalize_command(653, window); return;
                    case 204: finalize_command(654, window); return;
                    case 207: finalize_command(657, window); return;
                    case 209: finalize_command(659, window); return;
                    }
                }
            }
            if (can_use_skill()) {
                if (U(0x7C8) & 0x400) {
                    if (C(0x6AD) >= 1 && COMMAND_OK(533, 0x801)) DISPATCH(533, 0x801);
                    if (C(0x6A9) >= 1 && COMMAND_OK(528, 0x801)) DISPATCH(528, 0x801);
                }
                if (U(0x7C8) & 0x200) {
                    if (C(0x6AD) >= 1 && COMMAND_OK(532, 0x801)) DISPATCH(532, 0x801);
                    if (C(0x6A9) >= 1 && COMMAND_OK(527, 0x801)) DISPATCH(527, 0x801);
                }
                if (U(0x7C8) & 4) {
                    if (C(0x6AE) >= 1 && COMMAND_OK(553, 0x802)) DISPATCH(553, 0x802);
                    if (C(0x6AA) >= 1 && COMMAND_OK(548, 0x802)) DISPATCH(548, 0x802);
                    if (C(0x6AA) == 0 && C(0x6AE) == 0 && COMMAND_OK(542, 0x802)) DISPATCH(543, 0x802);
                }
                if (U(0x7C8) & 2) {
                    if (C(0x6AE) >= 1 && COMMAND_OK(552, 0x802)) DISPATCH(552, 0x802);
                    if (C(0x6AA) >= 1 && COMMAND_OK(547, 0x802)) DISPATCH(547, 0x802);
                    if (C(0x6AA) == 0 && C(0x6AE) == 0 && COMMAND_OK(542, 0x802)) DISPATCH(542, 0x802);
                }
                if ((U(0x7C8) & 0x40) && C(0x6A8) == 0 && C(0x6AC) == 0 && COMMAND_OK(503, 0x800)) DISPATCH(503, 0x800);
                if ((U(0x7C8) & 0x20) && C(0x6A8) == 0 && C(0x6AC) == 0 && COMMAND_OK(500, 0x800)) DISPATCH(502, 0x800);
            }
        }
    }

    if ((U(0x794) > 0 && U(0x794) < 3) || I(0x75C) == 2 || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[0]) > 0) {
        if (SURFACE) {
            if (S(0x13C) == 200 && S(0x13E) == 1 && I(0x758) == 0 && FORWARD && window <= command_window(305)) ACTION(305);
            if (PERMITTED) {
                if (STANCE == 2) {
                    if (FORWARD) {
                        if (I(0x758) == 0 && window <= command_window(332)) ACTION(332);
                        if (window <= command_window(304)) ACTION(304);
                    }
                    if (window <= command_window(303)) ACTION(303);
                }
                if (FORWARD && STANCE == 0) {
                    if (UP && window <= command_window(331)) ACTION(331);
                    if (window <= command_window(302)) ACTION(302);
                }
            }
            if (PERMITTED && I(0x758) >= 0 && BACKWARD && STANCE == 0
                && (window <= command_window(330) || S(0x13C) == 330)) ACTION(330);
            if (I(0x190) != 0 && I(0x190) != 3 && STANCE == 0) {
                if (S(0x13C) == 320) ACTION(321);
                if (S(0x13C) == 300) ACTION(320);
            }
            float const delta = F(0xEC) - *reinterpret_cast<float *>(FIELD(unsigned char *, 0x170) + 0xEC);
            float const distance = static_cast<float>(std::fabs(delta));
            if (distance > 90.0f && STANCE == 0 && window <= command_window(301) && PERMITTED) ACTION(301);
            if (window <= command_window(300) && PERMITTED && STANCE == 0) ACTION(300);
        } else {
            if (PERMITTED) {
                if ((I(0x758) < 0 || INPUT_SNAPSHOT.vertical < 0) && I(0x754) == 0
                    && window <= command_window(309)) ACTION(309);
                if (UP && FORWARD && window <= command_window(308)) ACTION(308);
                if (UP && window <= command_window(308)) ACTION(308);
                if (I(0x758) == 0 && FORWARD && window <= command_window(307)) ACTION(307);
                if (I(0x190) != 0 && I(0x190) != 3 && S(0x13C) == 321) ACTION(322);
                if (window <= command_window(306) && PERMITTED) ACTION(306);
            }
        }
    }
    if ((U(0x798) > 0 && U(0x798) < 3) || I(0x760) == 2 || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[1]) > 0) {
        if (SURFACE) {
            if (PERMITTED) {
                if (S(0x13C) == 200 && S(0x13E) == 1 && I(0x758) == 0 && FORWARD && window <= command_window(408)) ACTION(408);
                if (FORWARD && STANCE == 2) {
                    if (S(0x49E) < 200) goto after402;
                    if (window <= command_window(403)) ACTION(403);
                }
                if (S(0x49E) >= 200 && window <= command_window(402) && STANCE == 2) ACTION(402);
                after402:
                if (FORWARD && STANCE == 0) {
                    if (S(0x49E) < 200) goto group79c;
                    if (window <= command_window(401)) ACTION(401);
                }
                if (S(0x49E) >= 200 && window <= command_window(400) && STANCE == 0) ACTION(400);
            }
        } else {
            if (PERMITTED) {
                if (UP && S(0x49E) >= 200 && window <= command_window(406)) ACTION(406);
                if (FORWARD) {
                    if (S(0x49E) < 200) goto group79c;
                    if (window <= command_window(405)) ACTION(405);
                }
                if (S(0x49E) >= 200 && window <= command_window(404)) ACTION(404);
            }
        }
    }
    group79c:
    if ((U(0x79C) > 0 && U(0x79C) < 3) || I(0x764) == 2 || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[2]) > 0) {
        if (SURFACE) {
            if (!PERMITTED) return;
            if (S(0x13C) == 200 && S(0x13E) == 1 && I(0x758) == 0 && FORWARD) {
                if (window <= command_window(418)) ACTION(418);
            }
            if (STANCE == 2 && FORWARD && S(0x49E) >= 200 && window <= command_window(412)) ACTION(412);
            if (STANCE == 2 && S(0x49E) >= 200 && window <= command_window(412)) ACTION(412);
            if (FORWARD && STANCE == 0) {
                if (S(0x49E) < 200) return;
                if (window <= command_window(411)) ACTION(411);
            }
            if (S(0x49E) >= 200 && window <= command_window(410) && PERMITTED && STANCE == 0) ACTION(410);
        } else {
            if (PERMITTED) {
                if (I(0x758) <= 0) {
                    if (FORWARD && S(0x49E) >= 200 && window <= command_window(415)) ACTION(415);
                    if (I(0x758) <= 0) goto fallback414;
                }
                if (S(0x49E) < 200) return;
                if (window <= command_window(416)) ACTION(416);
            }
            fallback414:
            if (S(0x49E) >= 200 && window <= command_window(414) && PERMITTED) ACTION(414);
        }
    }
}

#undef ACTION
#undef DISPATCH_SUB
#undef DISPATCH
#undef SKILL_CARD_SUB
#undef SKILL_CARD
#undef BACKWARD
#undef FORWARD
#undef UP
#undef INPUT_SNAPSHOT
#undef COMMAND_OK
#undef OVERRIDE
#undef PERMITTED_REV
#undef PERMITTED
#undef SURFACE
#undef FRONT
#undef STANCE
#undef F
#undef B
#undef C
#undef S
#undef U
#undef I
#undef FIELD
} // namespace th123
