#include "mandelbrot_set.h"

#include <cmath>
#include <iostream>
#include <ostream>

#include "color_palette.h"

#ifdef WITH_TRACY
#include <tracy/Tracy.hpp>
#else
#define ZoneScopedN(x)
#define ZoneText(x, y)
#endif

namespace mandelbrot {

MandelbrotRenderer::MandelbrotRenderer(const MandelbrotConfig& mandelbrotConfig)
    : config(mandelbrotConfig), threadPool(mandelbrotConfig.threads) {}

MandelbrotSet MandelbrotRenderer::render(
const long double min_real, const long double max_real, const long double min_imaginary, const long double max_imaginary) {
    ZoneScopedN("MandelbrotRenderer::render");

    constexpr RGB white {255, 255, 255};
    constexpr RGB black {0, 0, 0};
    const static ColorPalette colorPalette {
        {
            {255, 255, 255},   // white highlight
            {255, 128,   0},   // orange
            {128,   0,   0},   // dark red
            {  0,   0,   0},   // black
            {  0,   0,  64},   // deep blue
            {  0, 128, 255},   // blue-cyan
            {255, 255, 255},   // white highlight
            {255, 128,   0},   // orange
            {128,   0,   0},   // dark red
            {  0,   0,   0},   // black
            {  0,   0,  64},   // deep blue
            {  0, 128, 255},   // blue-cyan
        },
        config.max_iterations,
        {1.0, 3.0, 8.0, 16.0, 32.0, 64.0, 128.0, 256.0, 512.0, 1024.0, 2048.0, 4096.0}
    };

    std::condition_variable cv;
    std::atomic<std::uint32_t> done_count {0};

    const std::size_t num_of_threads = config.threads;

    const std::size_t size = 3 * config.width * config.height;
    const std::size_t step = num_of_threads;
    std::vector<std::uint8_t> pixels;
    pixels.resize(size);
    std::function callback = [&, this](const std::uint32_t start_index) {
        for (std::uint32_t y = start_index; y < config.height; y += step) {
            // ZoneScopedN("render");
            // std::string msg { "y: " +  std::to_string(y) };
            // ZoneText(msg.c_str(), msg.size());
            for (std::uint32_t x = 0; x < config.width; ++x) {
                const long double point_real = min_real + (max_real - min_real) * x / config.width;
                const long double point_imaginary = min_imaginary + (max_imaginary - min_imaginary) * y / config.height;

                long double real = 0.0;
                long double imaginary = 0.0;
                std::uint32_t i;
                for (i = 0;
                    i < config.max_iterations && (real * real + imaginary * imaginary) < 4.0;
                    ++i) {
                    const long double z = real * real - imaginary * imaginary + point_real;
                    imaginary = 2 * real * imaginary + point_imaginary;
                    real = z;
                    }

                const std::uint32_t pixel_index = y * config.width * 3 + x * 3;
                if (i == config.max_iterations) {
                    // black color
                    pixels[pixel_index] = black.r;
                    pixels[pixel_index + 1] = black.g;
                    pixels[pixel_index + 2] = black.b;
                }
                else {
                    // pallete color
                    const auto color = colorPalette.getColor(i);
                    pixels[pixel_index] = color.r;
                    pixels[pixel_index + 1] = color.g;
                    pixels[pixel_index + 2] = color.b;
                }
            }
        }
        if (++done_count == num_of_threads) {
            cv.notify_one();
        }
    };

    std::vector<std::shared_ptr<multithreading::TaskInterface>> tasks;
    for (std::uint32_t i = 0; i < num_of_threads; ++i) {
        tasks.push_back(multithreading::make_task(callback, i));
    }
    threadPool.run(tasks);

    std::mutex mutex_;
    std::unique_lock lock {mutex_};

    cv.wait(lock);

    return MandelbrotSet {config.width, config.height, pixels};
}
}
