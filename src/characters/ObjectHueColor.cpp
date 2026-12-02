#include "ObjectHueColor.hpp"

namespace th123 {

void ObjectHueColorView::set_hue_color(int phase)
{
    phase %= 360;
    if (phase <= 59) {
        blue_110 = 0;
        red_112 = 255;
        green_111 = static_cast<unsigned char>(phase / 60.0 * 255.0);
    } else if (phase <= 119) {
        green_111 = 255;
        blue_110 = 0;
        red_112 = static_cast<unsigned char>(255.0 - (phase - 60.0) / 60.0 * 255.0);
    } else if (phase <= 179) {
        green_111 = 255;
        red_112 = 0;
        blue_110 = static_cast<unsigned char>((phase - 120.0) / 60.0 * 255.0);
    } else if (phase <= 239) {
        blue_110 = 255;
        red_112 = 0;
        green_111 = static_cast<unsigned char>(255.0 - (phase - 180.0) / 60.0 * 255.0);
    } else if (phase <= 299) {
        blue_110 = 255;
        green_111 = 0;
        red_112 = static_cast<unsigned char>((phase - 240.0) / 60.0 * 255.0);
    } else if (phase <= 359) {
        green_111 = 0;
        red_112 = 255;
        blue_110 = static_cast<unsigned char>(255.0 - (phase - 300.0) / 60.0 * 255.0);
    }
}

} // namespace th123
