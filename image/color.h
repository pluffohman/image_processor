#pragma once

#include <algorithm>

struct Color {
    double r = 0.0;
    double g = 0.0;
    double b = 0.0;

    void Clamp() {
        r = std::clamp(r, 0.0, 1.0);
        g = std::clamp(g, 0.0, 1.0);
        b = std::clamp(b, 0.0, 1.0);
    }
};