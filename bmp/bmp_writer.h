#pragma once
#include <string>
#include "image/image.h"

class BMPWriter {
public:
    void Write(const Image& image, const std::string& path);
};