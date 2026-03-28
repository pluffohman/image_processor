#pragma once

#include <cstddef>
#include <vector>

#include "image/color.h"

class Image {
public:
    Image();
    Image(size_t width, size_t height);

    size_t GetWidth() const;
    size_t GetHeight() const;

    Color& At(size_t x, size_t y);
    const Color& At(size_t x, size_t y) const;

private:
    size_t width_ = 0;
    size_t height_ = 0;
    std::vector<Color> data_;
};