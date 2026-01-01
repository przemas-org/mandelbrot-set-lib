#include "color_palette.h"

namespace mandelbrot {

ColorPalette::ColorPalette(const std::initializer_list<RGB>& colors, std::uint32_t max_range_value)
: colors_(colors), colors_range_step_(max_range_value / (colors.size() - 1)), max_range_value_(max_range_value) {}

[[nodiscard]] RGB ColorPalette::getColor(const std::uint32_t value) const {
    if (value >= max_range_value_) {
        return colors_.back();
    }
    const auto ratio = (value % colors_range_step_) / static_cast<double>(colors_range_step_);
    const auto index = value / colors_range_step_;

    const RGB color {
        .r = static_cast<std::uint8_t>(colors_[index].r + (colors_[index + 1].r - colors_[index].r) * ratio),
        .g = static_cast<std::uint8_t>(colors_[index].g + (colors_[index + 1].g - colors_[index].g) * ratio),
        .b = static_cast<std::uint8_t>(colors_[index].b + (colors_[index + 1].b - colors_[index].b) * ratio)
    };

    return color;
}

}