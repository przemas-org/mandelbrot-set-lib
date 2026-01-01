#ifndef MANDELBROT_RGB_H
#define MANDELBROT_RGB_H

#include <cstdint>

namespace mandelbrot {

struct RGB {
    std::uint8_t r;
    std::uint8_t g;
    std::uint8_t b;
};

}

#endif //MANDELBROT_RGB_H