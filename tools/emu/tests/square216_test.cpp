// Verify the firmware's actual scaler against independent pixel-centre sampling.
#include "square216.h"
#include "touch216.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main() {
  Touch216 queue;
  Touch216::Stroke s;
  // A tap and an upward swipe both finish while one frame is being drawn.
  queue.sample(true, {50, 70, 10});
  queue.sample(false, {0, 0, 35});
  queue.sample(true, {240, 400, 60});
  queue.sample(false, {0, 0, 68});  // brief gap in sensor reports
  queue.sample(true, {241, 220, 76});
  queue.sample(true, {242, 40, 100});
  queue.sample(false, {0, 0, 125});
  assert(queue.take(s) && !s.started && s.ended && s.first.x == 50 && s.last.y == 70);
  assert(queue.take(s) && !s.started && s.ended && s.first.y == 400 && s.last.y == 40);
  assert(!queue.take(s));
  queue.sample(true, {12, 15, 150});
  assert(queue.take(s) && !s.started && !s.ended);
  queue.sample(true, {420, 17, 200});
  assert(queue.take(s) && s.started && !s.ended && s.last.x == 420);
  queue.sample(false, {0, 0, 230});
  assert(queue.take(s) && s.started && s.ended && !queue.take(s));
  puts("PASS buffered tap, vertical swipe, intermittent contact and horizontal drag");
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
