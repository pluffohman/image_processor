#include "gaussian_blur.h"

#include <cmath>
#include <stdexcept>
#include <vector>

namespace {
constexpr double KernelRadiusMultiplier = 3.0;
constexpr double GaussianDenominatorFactor = 2.0;
std::vector<double> BuildKernel(double sigma) {
    if (sigma <= 0.0) {
        throw std::runtime_error("Sigma must be positive");
    }

    int radius = static_cast<int>(std::ceil(KernelRadiusMultiplier * sigma));
    std::vector<double> kernel(2 * radius + 1);

    double sum = 0.0;
    for (int i = -radius; i <= radius; ++i) {
        double value = std::exp(-(static_cast<double>(i * i)) / (GaussianDenominatorFactor * sigma * sigma));
        kernel[i + radius] = value;
        sum += value;
    }

    for (double& value : kernel) {
        value /= sum;
    }

    return kernel;
}

int ClampCoord(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
}  // namespace

GaussianBlur::GaussianBlur(double sigma) : sigma_(sigma) {
}

void GaussianBlur::Apply(Image& image) const {
    std::vector<double> kernel = BuildKernel(sigma_);
    int radius = static_cast<int>(kernel.size() / 2);

    Image source = image;
    Image temp(image.GetWidth(), image.GetHeight());

    for (size_t y = 0; y < image.GetHeight(); ++y) {
        for (size_t x = 0; x < image.GetWidth(); ++x) {
            Color result{0.0, 0.0, 0.0};

            for (int k = -radius; k <= radius; ++k) {
                int src_x = ClampCoord(static_cast<int>(x) + k, 0, static_cast<int>(image.GetWidth()) - 1);
                const Color& pixel = source.At(src_x, y);
                double weight = kernel[k + radius];

                result.r += pixel.r * weight;
                result.g += pixel.g * weight;
                result.b += pixel.b * weight;
            }

            result.Clamp();
            temp.At(x, y) = result;
        }
    }

    source = temp;

    for (size_t y = 0; y < image.GetHeight(); ++y) {
        for (size_t x = 0; x < image.GetWidth(); ++x) {
            Color result{0.0, 0.0, 0.0};

            for (int k = -radius; k <= radius; ++k) {
                int src_y = ClampCoord(static_cast<int>(y) + k, 0, static_cast<int>(image.GetHeight()) - 1);
                const Color& pixel = source.At(x, src_y);
                double weight = kernel[k + radius];

                result.r += pixel.r * weight;
                result.g += pixel.g * weight;
                result.b += pixel.b * weight;
            }

            result.Clamp();
            image.At(x, y) = result;
        }
    }
}