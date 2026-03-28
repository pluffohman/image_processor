#include "bmp_writer.h"

#include <cmath>
#include <cstdint>
#include <fstream>
#include <stdexcept>

#pragma pack(push, 1)

namespace {
constexpr double KColorScale = 255.0;
constexpr uint16_t KBmpSignature = 0x4D42;
constexpr uint16_t KBitsPerPixel24 = 24;
}  // namespace

struct BMPFileHeader {
    uint16_t bfType;
    uint32_t bfSize;
    uint16_t bfReserved1;
    uint16_t bfReserved2;
    uint32_t bfOffBits;
};

struct BMPInfoHeader {
    uint32_t biSize;
    int32_t biWidth;
    int32_t biHeight;
    uint16_t biPlanes;
    uint16_t biBitCount;
    uint32_t biCompression;
    uint32_t biSizeImage;
    int32_t biXPelsPerMeter;
    int32_t biYPelsPerMeter;
    uint32_t biClrUsed;
    uint32_t biClrImportant;
};

#pragma pack(pop)

namespace {
uint8_t ToByte(double value) {
    if (value < 0.0) {
        value = 0.0;
    }
    if (value > 1.0) {
        value = 1.0;
    }
    return static_cast<uint8_t>(std::round(value * KColorScale));
}
}  // namespace

void BMPWriter::Write(const Image& image, const std::string& path) {
    std::ofstream file(path, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open output BMP file: " + path);
    }

    const uint32_t width = static_cast<uint32_t>(image.GetWidth());
    const uint32_t height = static_cast<uint32_t>(image.GetHeight());

    const uint32_t row_size_without_padding = width * 3;
    const uint32_t padding_size = (4 - (row_size_without_padding % 4)) % 4;
    const uint32_t row_size = row_size_without_padding + padding_size;
    const uint32_t pixel_data_size = row_size * height;

    BMPFileHeader file_header{};
    file_header.bfType = KBmpSignature;
    file_header.bfOffBits = sizeof(BMPFileHeader) + sizeof(BMPInfoHeader);
    file_header.bfSize = file_header.bfOffBits + pixel_data_size;
    file_header.bfReserved1 = 0;
    file_header.bfReserved2 = 0;

    BMPInfoHeader info_header{};
    info_header.biSize = sizeof(BMPInfoHeader);
    info_header.biWidth = static_cast<int32_t>(width);
    info_header.biHeight = static_cast<int32_t>(height);
    info_header.biPlanes = 1;
    info_header.biBitCount = KBitsPerPixel24;
    info_header.biCompression = 0;
    info_header.biSizeImage = pixel_data_size;
    info_header.biXPelsPerMeter = 0;
    info_header.biYPelsPerMeter = 0;
    info_header.biClrUsed = 0;
    info_header.biClrImportant = 0;

    file.write(reinterpret_cast<const char*>(&file_header), sizeof(file_header));
    file.write(reinterpret_cast<const char*>(&info_header), sizeof(info_header));

    const uint8_t padding[3] = {0, 0, 0};

    for (int y = static_cast<int>(height) - 1; y >= 0; --y) {
        for (uint32_t x = 0; x < width; ++x) {
            const Color& pixel = image.At(x, static_cast<size_t>(y));

            const uint8_t bgr[3] = {
                ToByte(pixel.b),
                ToByte(pixel.g),
                ToByte(pixel.r),
            };

            file.write(reinterpret_cast<const char*>(bgr), 3);
        }

        file.write(reinterpret_cast<const char*>(padding), padding_size);
    }

    if (!file) {
        throw std::runtime_error("Failed while writing BMP file: " + path);
    }
}