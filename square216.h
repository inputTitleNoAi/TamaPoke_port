#pragma once
#include <stdint.h>

// Both axes use pixel centres. The display, SDL preview and touch must agree.
namespace Square216 {
constexpr int design = 466, panel = 480;
constexpr int coord(int p) {
  return p <= 0 ? 0 : p >= panel ? design - 1 : (p * design + design / 2) / panel;
}

// No per-frame allocations or division in the inner loop.
struct Scaler {
  uint16_t index[panel];
  Scaler() {
    for (int i = 0; i < panel; ++i) index[i] = coord(i);
  }
  void render(const uint16_t *src, uint16_t *dst) const {
    for (int y = 0; y < panel; ++y) {
      const uint16_t *row = src + index[y] * design;
      for (int x = 0; x < panel; ++x) *dst++ = row[index[x]];
    }
  }
};
}
