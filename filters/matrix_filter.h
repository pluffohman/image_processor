#pragma once

#include <vector>

#include "filter.h"

class MatrixFilter : public Filter {
public:
    using Kernel = std::vector<std::vector<double>>;

    explicit MatrixFilter(Kernel kernel);

    void Apply(Image& image) const override;

protected:
    static int ClampCoord(int value, int low, int high);

private:
    Kernel kernel_;
};