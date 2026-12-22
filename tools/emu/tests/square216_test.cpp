// Verify the firmware's actual scaler against independent pixel-centre sampling.
#include "square216.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main() {
  using namespace Square216;
  std::vector<uint16_t> src(design * design), out(panel * panel);
  for (int i = 0; i < design * design; ++i) src[i] = uint16_t(i * 37);
  Scaler scaler;
  scaler.render(src.data(), out.data());
  assert(coord(-1) == 0 && coord(panel) == design - 1);
  for (int y = 0; y < panel; ++y) {
    int sy = int((y + 0.5) * design / panel);
    assert(coord(y) == sy);
    for (int x = 0; x < panel; ++x) {
      int sx = int((x + 0.5) * design / panel);
      assert(out[y * panel + x] == src[sy * design + sx]);
    }
  }
  for (int i = 0; i < design; ++i)
    assert(coord((i * panel + design / 2) / design) == i);
  puts("PASS 480x480 frame, every touch coordinate and all 466 design positions");
}
