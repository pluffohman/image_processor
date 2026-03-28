#include "bmp_reader.h"

#include <fstream>
#include <stdexcept>
#include <cstdint>
#include <cmath>

#pragma pack(push, 1)

namespace {
constexpr uint16_t KBmpSignature = 0x4D42;
constexpr uint32_t KBitmapInfoHeaderSize = 40;
constexpr uint16_t KBitsPerPixel24 = 24;
constexpr double KColorScale = 255.0;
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

Image BMPReader::Read(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Cannot open BMP file");
    }

    BMPFileHeader file_header{};
    BMPInfoHeader info_header{};

    file.read(reinterpret_cast<char*>(&file_header), sizeof(file_header));
    file.read(reinterpret_cast<char*>(&info_header), sizeof(info_header));

    if (file_header.bfType != KBmpSignature) {  // 'BM'
        throw std::runtime_error("Not a BMP file");
    }

    if (info_header.biSize != KBitmapInfoHeaderSize) {
        throw std::runtime_error("Unsupported BMP header");
    }

    if (info_header.biBitCount != KBitsPerPixel24) {
        throw std::runtime_error("Only 24-bit BMP is supported");
    }

    if (info_header.biCompression != 0) {
        throw std::runtime_error("Compressed BMP is not supported");
    }

    if (info_header.biWidth <= 0 || info_header.biHeight == 0) {
        throw std::runtime_error("Invalid BMP dimensions");
    }

    const int width = info_header.biWidth;
    const int height = std::abs(info_header.biHeight);
    const bool bottom_up = info_header.biHeight > 0;

    Image image(width, height);

    const int row_padding = (4 - (width * 3) % 4) % 4;

    file.seekg(file_header.bfOffBits, std::ios::beg);

    for (int y = 0; y < height; ++y) {
        int image_y = bottom_up ? (height - 1 - y) : y;

        for (int x = 0; x < width; ++x) {
            uint8_t bgr[3];
            file.read(reinterpret_cast<char*>(bgr), 3);

            Color& pixel = image.At(x, image_y);
            pixel.b = static_cast<double>(bgr[0]) / KColorScale;
            pixel.g = static_cast<double>(bgr[1]) / KColorScale;
            pixel.r = static_cast<double>(bgr[2]) / KColorScale;
        }

        file.ignore(row_padding);
    }

    return image;
}