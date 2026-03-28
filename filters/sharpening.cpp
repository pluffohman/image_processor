#include "sharpening.h"

namespace {
constexpr double KCenter = 5.0;
}  // namespace

Sharpening::Sharpening()
    : MatrixFilter({
          {0, -1, 0},
          {-1, KCenter, -1},
          {0, -1, 0},
      }) {
}