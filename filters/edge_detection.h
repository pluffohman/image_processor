#pragma once

#include "filter.h"

class EdgeDetection : public Filter {
public:
    explicit EdgeDetection(double threshold);

    void Apply(Image& image) const override;

private:
    double threshold_;
};