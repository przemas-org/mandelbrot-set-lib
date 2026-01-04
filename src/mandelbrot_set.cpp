#include "mandelbrot_set.h"

#include <cmath>
#include <iostream>
#include <ostream>

#include "color_palette.h"

#ifdef WITH_TRACY
#include <tracy/Tracy.hpp>
#else
#define ZoneScopedN(x)
#endif

namespace mandelbrot {

MandelbrotRenderer::MandelbrotRenderer(const MandelbrotConfig& mandelbrotConfig)
    : config(mandelbrotConfig), threadRunner(mandelbrotConfig.threads) {}

MandelbrotSet MandelbrotRenderer::render(
const double min_real, const double max_real, const double min_imaginary, const double max_imaginary) {
    ZoneScopedN("MandelbrotRenderer::render");

    constexpr RGB black {0, 0, 0};
    const static ColorPalette colorPalette {
        {
            {  0,   0,  64},   // deep blue
            {  0, 128, 255},   // blue-cyan
            {255, 255, 255},   // white highlight
            {255, 128,   0},   // orange
            {128,   0,   0},   // dark red
            {  0,   0,   0},   // black
        },
        config.max_iterations
    };

    std::vector<std::uint8_t> pixels;
    pixels.reserve(3 * config.width * config.height);

    for (std::uint32_t y = 0; y < config.height; ++y) {
        for (std::uint32_t x = 0; x < config.width; ++x) {
            const double point_real = min_real + (max_real - min_real) * x / config.width;
            const double point_imaginary = min_imaginary + (max_imaginary - min_imaginary) * y / config.height;

            double real = 0.0;
            double imaginary = 0.0;
            std::uint32_t i;
            for (i = 0;
                i < config.max_iterations && (real * real + imaginary * imaginary) < 4.0;
                ++i) {
                const double z = real * real - imaginary * imaginary + point_real;
                imaginary = 2 * real * imaginary + point_imaginary;
                real = z;
            }

            if (i == config.max_iterations) {
                // black color
                pixels.push_back(black.r);
                pixels.push_back(black.g);
                pixels.push_back(black.b);
            }
            else {
                // pallete color
                const auto color = colorPalette.getColor(i);
                pixels.push_back(color.r);
                pixels.push_back(color.g);
                pixels.push_back(color.b);

            }
        }
    }

    return MandelbrotSet {config.width, config.height, pixels};
}
}
