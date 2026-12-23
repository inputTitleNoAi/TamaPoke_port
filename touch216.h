#pragma once
#include <stdint.h>

// Keep the first point and coalesce motion until the next display frame.
// Producer and consumer hold the same lock only while copying these values.
struct Touch216 {
  struct Point { int16_t x, y; uint32_t ms; };
  struct Stroke { Point first, last; bool started, ended; };
  static constexpr unsigned capacity = 4;
  Stroke strokes[capacity]{};
  unsigned head = 0, count = 0;
  bool active = false, dropping = false;

  void sample(bool down, Point p) {
    if (!active && !down) return;
    if (!active) {
      active = true;
      dropping = count == capacity;
      if (!dropping) {
        strokes[(head + count) % capacity] = {p, p, false, false};
        ++count;
      }
    }
    if (dropping) {
      if (!down) active = false;
      return;
    }
    Stroke &s = strokes[(head + count - 1) % capacity];
    if (down) s.last = p;
    else if (p.ms - s.last.ms >= 24) {
      s.ended = true;
      active = false;
    }
  }

  bool take(Stroke &out) {
    if (!count) return false;
    out = strokes[head];
    if (out.ended) {
      head = (head + 1) % capacity;
      --count;
    } else strokes[head].started = true;
    return true;
  }
};
