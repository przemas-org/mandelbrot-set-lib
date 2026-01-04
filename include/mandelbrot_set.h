#ifndef MANDELBROT_SET_H
#define MANDELBROT_SET_H

#include "thread_pool.h"
#include <vector>

namespace mandelbrot {

struct MandelbrotConfig {
    std::uint32_t threads;
    std::uint32_t width;
    std::uint32_t height;
    std::uint32_t max_iterations;
};

struct MandelbrotSet {
    std::uint32_t width;
    std::uint32_t height;
    std::vector<std::uint8_t> pixels;
};

class MandelbrotRenderer {
public:
    explicit MandelbrotRenderer(const MandelbrotConfig& mandelbrotConfig);
    MandelbrotSet render(long double min_real, long double max_real, long double min_imaginary, long double max_imaginary);

private:
    const MandelbrotConfig config;
    multithreading::ThreadRunner threadRunner;
};

}

#endif // MANDELBROT_SET_H