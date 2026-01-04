#include "color_palette.h"
#include <stdexcept>

namespace mandelbrot {

ColorPalette::ColorPalette(
    const std::vector<RGB>& colors,
    const std::uint32_t max_range_value,
    const std::vector<long double>& range_points)
        : colors_(colors), max_range_value_(max_range_value) {

    if (colors.size() < 2) {
        throw std::invalid_argument("Invalid colors");
    }

    if (!validateRangePoints(range_points)) {
        throw std::invalid_argument("Invalid range points");
    }

    normalized_range_points_.reserve(range_points.size());

    if (range_points.empty()) {
        for (int i = 0; i < colors.size(); ++i) {
            normalized_range_points_.push_back(i / static_cast<long double>(colors.size() - 1));
        }
    }
    else {
        for (int i = 0; i < range_points.size(); ++i) {
            const auto normalized_point = (range_points[i] - range_points[0]) / (range_points.back() - range_points[0]);
            normalized_range_points_.push_back(normalized_point);
        }
    }
}

bool ColorPalette::validateRangePoints(const std::vector<long double>& range_points) const {
    if (range_points.empty()) {
        return true;
    }

    if (range_points.size() != colors_.size()) {
        return false;
    }

    for (int i = 1; i < range_points.size(); ++i) {
        if (range_points[i] <= range_points[i - 1]) {
            return false;
        }
    }
    return true;
}

[[nodiscard]] RGB ColorPalette::getColor(const std::uint32_t value) const {
    if (value >= max_range_value_) {
        return colors_.back();
    }

    const auto normalized_value = static_cast<long double>(value) / max_range_value_;
    long double ratio = 0.0;
    int index = 0;
    for (; index < normalized_range_points_.size() - 1; ++index) {
        if (normalized_value >= normalized_range_points_[index] && normalized_value <= normalized_range_points_[index + 1]) {
            ratio = (normalized_value - normalized_range_points_[index]) / (normalized_range_points_[index + 1] - normalized_range_points_[index]);
            break;
        }
    }

    const RGB color {
        .r = static_cast<std::uint8_t>(colors_[index].r + (colors_[index + 1].r - colors_[index].r) * ratio),
        .g = static_cast<std::uint8_t>(colors_[index].g + (colors_[index + 1].g - colors_[index].g) * ratio),
        .b = static_cast<std::uint8_t>(colors_[index].b + (colors_[index + 1].b - colors_[index].b) * ratio)
    };

    return color;
}

}