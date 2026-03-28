#include "matrix_filter.h"

#include <algorithm>
#include <stdexcept>

MatrixFilter::MatrixFilter(Kernel kernel) : kernel_(std::move(kernel)) {
    if (kernel_.empty() || kernel_[0].empty()) {
        throw std::runtime_error("Kernel must not be empty");
    }
}

int MatrixFilter::ClampCoord(int value, int low, int high) {
    return std::max(low, std::min(value, high));
}

void MatrixFilter::Apply(Image& image) const {
    Image source = image;

    int kernel_height = static_cast<int>(kernel_.size());
    int kernel_width = static_cast<int>(kernel_[0].size());
    int center_y = kernel_height / 2;
    int center_x = kernel_width / 2;

    for (size_t y = 0; y < image.GetHeight(); ++y) {
        for (size_t x = 0; x < image.GetWidth(); ++x) {
            Color result{0.0, 0.0, 0.0};

            for (int ky = 0; ky < kernel_height; ++ky) {
                for (int kx = 0; kx < kernel_width; ++kx) {
                    int src_x =
                        ClampCoord(static_cast<int>(x) + kx - center_x, 0, static_cast<int>(image.GetWidth()) - 1);
                    int src_y =
                        ClampCoord(static_cast<int>(y) + ky - center_y, 0, static_cast<int>(image.GetHeight()) - 1);

                    const Color& pixel = source.At(src_x, src_y);
                    double weight = kernel_[ky][kx];

                    result.r += pixel.r * weight;
                    result.g += pixel.g * weight;
                    result.b += pixel.b * weight;
                }
            }

            result.Clamp();
            image.At(x, y) = result;
        }
    }
}