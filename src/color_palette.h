#ifndef MANDELBROT_COLOR_PALETTE_H
#define MANDELBROT_COLOR_PALETTE_H

#include "rgb.h"
#include <vector>

namespace mandelbrot {

class ColorPalette {
public:
    ColorPalette(
        const std::vector<RGB>& colors,
        std::uint32_t max_range_value = 100,
        const std::vector<long double>& range_points = {});

    [[nodiscard]] RGB getColor(const std::uint32_t value) const;

private:
    bool validateRangePoints(const std::vector<long double>& range_points) const;

private:
    const std::vector<RGB> colors_;
    std::vector<long double> normalized_range_points_;
    const std::uint32_t max_range_value_;
};

}

#endif //MANDELBROT_COLOR_PALETTE_H