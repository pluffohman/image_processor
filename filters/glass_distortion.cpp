#include "glass_distortion.h"

#include <algorithm>
#include <random>
#include <stdexcept>
#include <cstdint>

namespace {
constexpr uint32_t GlassSeed = 42;
}  // namespace

GlassDistortion::GlassDistortion(int radius) : radius_(radius) {
    if (radius_ < 0) {
        throw std::runtime_error("Glass radius must be positive");
    }
}

void GlassDistortion::Apply(Image& image) const {
    Image source = image;

    std::mt19937 gen(GlassSeed);
    std::uniform_int_distribution<int> dist(-radius_, radius_);

    for (size_t y = 0; y < image.GetHeight(); ++y) {
        for (size_t x = 0; x < image.GetWidth(); ++x) {
            int dx = dist(gen);
            int dy = dist(gen);

            int src_x = std::max(0, std::min(static_cast<int>(image.GetWidth()) - 1, static_cast<int>(x) + dx));
            int src_y = std::max(0, std::min(static_cast<int>(image.GetHeight()) - 1, static_cast<int>(y) + dy));

            image.At(x, y) = source.At(src_x, src_y);
        }
    }
}