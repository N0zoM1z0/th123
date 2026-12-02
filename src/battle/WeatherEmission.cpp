#include <stddef.h>

class WeatherEffectObject;

namespace th123 {

struct WeatherEmissionStateView {
    unsigned char prefix_000[0xe0];
    float runtime_x_e0;
    float runtime_y_e4;
    float runtime_z_e8;
};

typedef char WeatherEmissionStateView_e0[offsetof(WeatherEmissionStateView, runtime_x_e0) == 0xe0 ? 1 : -1];
typedef char WeatherEmissionStateView_e4[offsetof(WeatherEmissionStateView, runtime_y_e4) == 0xe4 ? 1 : -1];
typedef char WeatherEmissionStateView_e8[offsetof(WeatherEmissionStateView, runtime_z_e8) == 0xe8 ? 1 : -1];

extern WeatherEmissionStateView *g_event_effect_state;
extern unsigned char g_battle_transition_mode;
extern int g_event_runtime_state;
extern int g_event_runtime_zero;
int __cdecl selector_random_roll(int);
void __cdecl dispatch_indexed_event(unsigned);
WeatherEffectObject *__cdecl emit_weather_effect(int, float, float, int, int);

#define T static_cast<unsigned>(g_event_runtime_zero)
#define R(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))

#define EMIT_SCARLET()                                                                         \
    do {                                                                                       \
        g_event_effect_state->runtime_x_e0 = -0.5f;                                            \
        g_event_effect_state->runtime_y_e4 = -0.5f;                                            \
        g_event_effect_state->runtime_z_e8 = -0.0f;                                            \
        if (T == 0) emit_weather_effect(151, 0.0f, 900.0f, 1, -2);                             \
        if (T % 180u == 0) emit_weather_effect(152, static_cast<float>(R(640) + 320.0), 1980.0f, 1, 1);  \
        if (T % 180u == 45) emit_weather_effect(153, static_cast<float>(R(640) + 320.0), 1980.0f, -1, 1); \
        if (T % 180u == 90) emit_weather_effect(154, static_cast<float>(R(640) + 320.0), 1980.0f, 1, 1);  \
        if (T % 180u == 135) emit_weather_effect(155, static_cast<float>(R(640) + 320.0), 1980.0f, -1, 1); \
    } while (0)

#define CLEAR_RGB()                                 \
    do {                                            \
        g_event_effect_state->runtime_x_e0 = 0.0f;  \
        g_event_effect_state->runtime_y_e4 = 0.0f;  \
        g_event_effect_state->runtime_z_e8 = 0.0f;  \
    } while (0)

void __cdecl update_weather_emission(int event)
{
    ++g_event_runtime_zero;
    if (g_event_runtime_state != event) {
        g_event_runtime_state = event;
        g_event_runtime_zero = 0;
    }
    short category = 0;
    switch (static_cast<signed char>(g_battle_transition_mode)) {
    case 0: case 1: case 2: case 3:
    case 10: case 11: case 12: case 13: case 15: case 18:
    case 30: case 31:
        category = 0; break;
    case 5:
        category = 2; break;
    case 17:
        category = 3; break;
    case 32:
        category = 4; break;
    case 4: case 6: case 14: case 16:
    case 33: case 34: case 35:
        category = 1; break;
    }
    switch (event) {
    case 21:
        CLEAR_RGB();
        break;
    case 0:
        if (category == 2) {
            EMIT_SCARLET();
        } else {
            CLEAR_RGB();
            if (category == 0) {
                if (T == 0) emit_weather_effect(5, 1280.0f, 900.0f, 1, 1);
                if (T % 180u == 0) emit_weather_effect(1, R(1280), 900.0f, 1, 1);
                if (T % 180u == 45) emit_weather_effect(2, R(1280), 900.0f, 1, 1);
                if (T % 180u == 90) emit_weather_effect(3, R(1280), 900.0f, 1, 1);
                if (T % 180u == 135) emit_weather_effect(4, R(1280), 900.0f, 1, 1);
            }
        }
        break;
    case 1:
        if (category == 2) {
            EMIT_SCARLET();
        } else if (category == 0 || category == 3 || category == 4) {
            if (T == 0) dispatch_indexed_event(100);
            CLEAR_RGB();
            if (T % 90u == 0) emit_weather_effect(11, -R(480), 1560.0f, 1, 1);
        }
        break;
    case 2:
        if (category == 2) {
            EMIT_SCARLET();
        } else if (category == 0 || category == 3) {
            g_event_effect_state->runtime_x_e0 = -0.03f;
            g_event_effect_state->runtime_y_e4 = -0.03f;
            g_event_effect_state->runtime_z_e8 = -0.03f;
        } else {
            CLEAR_RGB();
        }
        break;
    case 3:
        if (category == 2) {
            EMIT_SCARLET();
        } else {
            CLEAR_RGB();
        }
        break;
    case 4:
        if (category == 2) {
            EMIT_SCARLET();
        } else if (category == 0 || category == 3 || category == 4) {
            g_event_effect_state->runtime_x_e0 = -0.1f;
            g_event_effect_state->runtime_y_e4 = -0.1f;
            g_event_effect_state->runtime_z_e8 = -0.1f;
            if (T == 0) dispatch_indexed_event(105);
            if (T % 4u == 0) {
                emit_weather_effect(41, static_cast<float>(R(1280) - 480.0), static_cast<float>(1560.0 - R(280)), 1, 1);
            }
            if (T % 4u == 2) {
                emit_weather_effect(42, static_cast<float>(R(1280) - 480.0), static_cast<float>(1560.0 - R(280)), 1, -1);
            }
        } else {
            CLEAR_RGB();
        }
        break;
    case 5:
        if (category == 2) {
            EMIT_SCARLET();
        } else {
            CLEAR_RGB();
        }
        break;
    case 6:
        if (category == 2) {
            EMIT_SCARLET();
        } else if (category == 0 || g_battle_transition_mode == 16 || category == 3 || category == 4) {
            g_event_effect_state->runtime_x_e0 = 0.05f;
            g_event_effect_state->runtime_y_e4 = 0.05f;
            g_event_effect_state->runtime_z_e8 = 0.05f;
            if (T == 0) emit_weather_effect(61, 640.0f, -150.0f, 1, 1);
            if (T % 30u == 0) {
                emit_weather_effect(62, R(1280), R(480), 1, 1);
            }
            if (T % 30u == 15) {
                emit_weather_effect(63, R(1280), R(480), 1, 1);
            }
        } else {
            CLEAR_RGB();
        }
        break;
    case 7:
        if (category == 2) {
            EMIT_SCARLET();
        } else if (category == 0 || category == 3 || category == 4) {
            g_event_effect_state->runtime_x_e0 = -0.1f;
            g_event_effect_state->runtime_y_e4 = -0.1f;
            g_event_effect_state->runtime_z_e8 = -0.1f;
            if (T == 0) emit_weather_effect(151, 0.0f, 900.0f, 1, -2);
            if (T % 6u == 0) {
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                    emit_weather_effect(71, R(1280), static_cast<float>(R(640) + 480.0), 1, 1);
                else
                    emit_weather_effect(71, R(1280), static_cast<float>(R(640) + 480.0), -1, 1);
            }
            if (T % 90u == 0) {
                emit_weather_effect(72, R(1280), static_cast<float>(R(640) + 480.0), 1, 1);
            }
        } else {
            CLEAR_RGB();
        }
        break;
    case 8:
        if (category == 2) {
            EMIT_SCARLET();
        } else if (category == 0) {
            CLEAR_RGB();
            if (T == 0) {
                dispatch_indexed_event(101);
                emit_weather_effect(81, 0.0f, 860.0f, 1, 1);
                emit_weather_effect(86, 0.0f, 0.0f, 1, -1);
            }
            if (T % 240u == 0) emit_weather_effect(82, R(1280), 900.0f, 1, 1);
            if (T % 240u == 60) emit_weather_effect(83, R(1280), 900.0f, 1, 1);
            if (T % 240u == 120) emit_weather_effect(84, R(1280), 900.0f, 1, 1);
            if (T % 240u == 180) emit_weather_effect(85, R(1280), 900.0f, 1, 1);
        } else if (category == 3 || category == 4) {
            CLEAR_RGB();
            if (T == 0) {
                dispatch_indexed_event(101);
                emit_weather_effect(81, 0.0f, 860.0f, 1, 1);
            }
        }
        break;
    case 9:
        if (category == 2) {
            EMIT_SCARLET();
        } else if (category == 0 || category == 3 || category == 4) {
            if (T == 0) dispatch_indexed_event(100);
            CLEAR_RGB();
            if (T % 3u == 0) {
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                    emit_weather_effect(91, R(1280), static_cast<float>(R(320) + 960.0), 1, 1);
                else
                    emit_weather_effect(91, R(1280), static_cast<float>(R(320) + 960.0), -1, 1);
            }
        }
        break;
    case 16:
        if (category == 2) {
            EMIT_SCARLET();
        } else if (category == 0 || category == 3 || category == 4) {
            g_event_effect_state->runtime_x_e0 = 0.0f;
            g_event_effect_state->runtime_y_e4 = 0.0f;
            g_event_effect_state->runtime_z_e8 = -0.15f;
            if (T == 0) {
                dispatch_indexed_event(104);
                emit_weather_effect(101, 0.0f, -120.0f, 1, 1);
            }
        } else {
            CLEAR_RGB();
        }
        break;
    case 10:
        if (category == 2) {
            EMIT_SCARLET();
        } else if (category == 0 || category == 3 || category == 4) {
            if (T == 0) dispatch_indexed_event(104);
            g_event_effect_state->runtime_x_e0 = -0.1f;
            g_event_effect_state->runtime_y_e4 = -0.1f;
            g_event_effect_state->runtime_z_e8 = -0.1f;
            if (T % 20u == 0) emit_weather_effect(111, static_cast<float>(static_cast<unsigned>(selector_random_roll(640)) + 556u), 2400.0f, 1, 1);
        } else {
            CLEAR_RGB();
        }
        break;
    case 11:
        if (category == 2) {
            EMIT_SCARLET();
        } else if (category == 0) {
            if (T == 0) dispatch_indexed_event(104);
            CLEAR_RGB();
            if (T % 15u == 0) {
                emit_weather_effect(121, static_cast<float>(-400.0 - R(128)), static_cast<float>(static_cast<unsigned>(selector_random_roll(640)) - 180u), 1, 1);
            }
        } else {
            CLEAR_RGB();
        }
        break;
    case 12:
        if (category == 2) {
            EMIT_SCARLET();
        } else if (category == 0 || category == 3 || category == 4) {
            g_event_effect_state->runtime_x_e0 = -0.05f;
            g_event_effect_state->runtime_y_e4 = -0.05f;
            g_event_effect_state->runtime_z_e8 = -0.05f;
            if (T == 0) emit_weather_effect(131, 0.0f, -240.0f, 1, 1);
            if (T % 90u == 0) {
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                    emit_weather_effect(132, R(1600), -R(40), 1, 1);
                else
                    emit_weather_effect(132, R(1600), R(40), 1, -1);
            }
        } else {
            CLEAR_RGB();
        }
        break;
    case 13:
        if (category == 2) {
            EMIT_SCARLET();
        } else if (category == 0 || category == 3 || category == 4) {
            if (T == 0) dispatch_indexed_event(104);
            g_event_effect_state->runtime_x_e0 = -0.2f;
            g_event_effect_state->runtime_y_e4 = -0.2f;
            g_event_effect_state->runtime_z_e8 = -0.2f;
            if (T % 20u == 0) emit_weather_effect(141, static_cast<float>(static_cast<unsigned>(selector_random_roll(640)) + 556u), 2400.0f, 1, 1);
        } else {
            CLEAR_RGB();
        }
        break;
    case 19:
        if (category == 0 || category == 2 || category == 3) {
            EMIT_SCARLET();
        } else if (category == 4) {
            g_event_effect_state->runtime_x_e0 = -0.5f;
            g_event_effect_state->runtime_y_e4 = -0.5f;
            g_event_effect_state->runtime_z_e8 = -0.0f;
        } else {
            CLEAR_RGB();
        }
        break;
    case 20:
        CLEAR_RGB();
        break;
    case 14:
        if (category == 2) {
            EMIT_SCARLET();
        } else {
            CLEAR_RGB();
            if (category == 0) {
                if (T == 0) emit_weather_effect(185, 1280.0f, 900.0f, 1, 1);
                if (T % 180u == 0) emit_weather_effect(1, R(1280), 900.0f, 1, 1);
                if (T % 180u == 45) emit_weather_effect(2, R(1280), 900.0f, 1, 1);
                if (T % 180u == 90) emit_weather_effect(3, R(1280), 900.0f, 1, 1);
                if (T % 180u == 135) emit_weather_effect(4, R(1280), 900.0f, 1, 1);
            }
        }
        break;
    case 15:
        if (category == 2) {
            EMIT_SCARLET();
        } else if (category == 0 || category == 3 || category == 4) {
            CLEAR_RGB();
            if (T == 0) emit_weather_effect(191, 0.0f, -240.0f, 1, 1);
            if (T % 4u == 0) {
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                    emit_weather_effect(193, R(1600), R(150), 1, 1);
                else
                    emit_weather_effect(194, R(1600), R(150), 1, 1);
            }
            if (T % 90u == 0) {
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                    emit_weather_effect(192, R(1600), -R(40), 1, 1);
                else
                    emit_weather_effect(192, R(1600), R(40), 1, -1);
            }
        } else {
            CLEAR_RGB();
        }
        break;
    case 17:
        if (category == 2) {
            EMIT_SCARLET();
        } else {
            g_event_effect_state->runtime_x_e0 = 0.05f;
            g_event_effect_state->runtime_y_e4 = 0.05f;
            g_event_effect_state->runtime_z_e8 = 0.05f;
            if (category == 0) {
                if (T == 0) {
                    emit_weather_effect(206, 640.0f, 1000.0f, 1, 1);
                    emit_weather_effect(205, 640.0f, 1000.0f, 1, 1);
                }
                if (T % 180u == 0) emit_weather_effect(201, R(1280), 900.0f, 1, 1);
                if (T % 180u == 45) emit_weather_effect(202, R(1280), 900.0f, 1, 1);
                if (T % 180u == 90) emit_weather_effect(203, R(1280), 900.0f, 1, 1);
                if (T % 180u == 135) emit_weather_effect(204, R(1280), 900.0f, 1, 1);
            }
        }
        break;
    case 18:
        if (category == 2) {
            EMIT_SCARLET();
        } else if (category == 0 || category == 3 || category == 4) {
            if (T == 0) dispatch_indexed_event(100);
            CLEAR_RGB();
            if (T % 90u == 0) emit_weather_effect(211, -R(480), 1560.0f, 1, 1);
        }
        break;
    default:
        break;
    }
}

} // namespace th123
