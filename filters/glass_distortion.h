#pragma once

#include "filter.h"

class GlassDistortion : public Filter {
public:
    explicit GlassDistortion(int radius);

    void Apply(Image& image) const override;

private:
    int radius_;
};