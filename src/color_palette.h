#ifndef MANDELBROT_COLOR_PALETTE_H
#define MANDELBROT_COLOR_PALETTE_H

#include "../include/rgb.h"
#include <vector>

namespace mandelbrot {

class ColorPalette {
public:
    ColorPalette(const std::initializer_list<RGB>& colors, std::uint32_t max_range_value = 100);

    [[nodiscard]] RGB getColor(const std::uint32_t value) const;

private:
    const std::vector<RGB> colors_;
    const std::uint32_t colors_range_step_;
    const std::uint32_t max_range_value_;
};

}

#endif //MANDELBROT_COLOR_PALETTE_H