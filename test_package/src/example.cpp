#include "mandelbrot_set.h"
#include "../../src/color_palette.h"
#include <vector>
#include <string>
#include <iostream>

using namespace mandelbrot;

std::ostream& operator<<(std::ostream& os, const RGB& rgb) {
    std::cout << "RGB(" << static_cast<int>(rgb.r) << ", " << static_cast<int>(rgb.g) << ", " << static_cast<int>(rgb.b) << ")";
    return os;
}

int main() {
    std::vector<std::string> vec;
    vec.push_back("test_package");

    MandelbrotConfig config {
        .threads = std::thread::hardware_concurrency(),
        .width = 800,
        .height = 600,
        .max_iterations = 256,
    };

    MandelbrotRenderer mandelbrotRenderer {config};

    const long double min_real = -2.0;
    const long double max_real = 1.0;
    const long double min_imaginary = -1.5;
    const long double max_imaginary = 1.5;

    const MandelbrotSet mandelbrotSet = mandelbrotRenderer.render(min_real, max_real, min_imaginary, max_imaginary);

    const std::uint32_t width = mandelbrotSet.width;
    const std::uint32_t height = mandelbrotSet.height;
    const std::vector<std::uint8_t> pixels = mandelbrotSet.pixels;

    ColorPalette colorPalette {
            {
                RGB{0,0,0},
                RGB{128,64,192},
                RGB{255,255,255}
            },
            800
        };

    const auto color1 = colorPalette.getColor(0);
    const auto color2 = colorPalette.getColor(200);
    const auto color3 = colorPalette.getColor(400);
    const auto color4 = colorPalette.getColor(600);
    const auto color5 = colorPalette.getColor(800);

    std::cout << color1 << std::endl;
    std::cout << color2 << std::endl;
    std::cout << color3 << std::endl;
    std::cout << color4 << std::endl;
    std::cout << color5 << std::endl;

}
