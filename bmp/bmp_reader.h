#pragma once

#include <string>
#include "image/image.h"

class BMPReader {
public:
    Image Read(const std::string& path);
};