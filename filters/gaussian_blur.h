#pragma once

#include "filter.h"

class GaussianBlur : public Filter {
public:
    explicit GaussianBlur(double sigma);

    void Apply(Image& image) const override;

private:
    double sigma_;
};