#include "edge_detection.h"

#include "grayscale.h"
#include "matrix_filter.h"

namespace {
constexpr double KCenter = 4.0;

class EdgeKernelFilter : public MatrixFilter {
public:
    EdgeKernelFilter()
        : MatrixFilter({
              {0.0, -1.0, 0.0},
              {-1.0, KCenter, -1.0},
              {0.0, -1.0, 0.0},
          }) {
    }
};
}  // namespace

EdgeDetection::EdgeDetection(double threshold) : threshold_(threshold) {
}

void EdgeDetection::Apply(Image& image) const {
    Grayscale grayscale;
    grayscale.Apply(image);

    EdgeKernelFilter edge_kernel;
    edge_kernel.Apply(image);

    for (size_t y = 0; y < image.GetHeight(); ++y) {
        for (size_t x = 0; x < image.GetWidth(); ++x) {
            Color& pixel = image.At(x, y);
            double value = pixel.r;
            if (value > threshold_) {
                pixel = {1.0, 1.0, 1.0};
            } else {
                pixel = {0.0, 0.0, 0.0};
            }
        }
    }
}