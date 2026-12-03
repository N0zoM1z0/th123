#pragma once

#include <vector>

namespace th123 {

struct DesignTextureRectangle {
    int x, y, width, height;
};
typedef std::vector<DesignTextureRectangle> DesignTextureRectangles;

} // namespace th123
