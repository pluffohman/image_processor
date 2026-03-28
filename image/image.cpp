#include "image.h"

#include <stdexcept>

Image::Image() : width_(0), height_(0) {
}

Image::Image(size_t width, size_t height) : width_(width), height_(height), data_(width * height) {
}

size_t Image::GetWidth() const {
    return width_;
}

size_t Image::GetHeight() const {
    return height_;
}

Color& Image::At(size_t x, size_t y) {
    if (x >= width_ || y >= height_) {
        throw std::out_of_range("Pixel index out of range");
    }
    return data_[y * width_ + x];
}

const Color& Image::At(size_t x, size_t y) const {
    if (x >= width_ || y >= height_) {
        throw std::out_of_range("Pixel index out of range");
    }
    return data_[y * width_ + x];
}