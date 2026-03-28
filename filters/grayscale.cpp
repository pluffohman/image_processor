#include "grayscale.h"

namespace {
constexpr double RedWeight = 0.299;
constexpr double GreenWeight = 0.587;
constexpr double BlueWeight = 0.114;
}  // namespace

void Grayscale::Apply(Image& image) const {
    for (size_t y = 0; y < image.GetHeight(); ++y) {
        for (size_t x = 0; x < image.GetWidth(); ++x) {
            Color& pixel = image.At(x, y);
            double gray = RedWeight * pixel.r + GreenWeight * pixel.g + BlueWeight * pixel.b;
            pixel.r = gray;
            pixel.g = gray;
            pixel.b = gray;
        }
    }
}