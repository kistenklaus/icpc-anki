#include <cstdint>
struct Gcd {
  // a * x + b * y = g,
  // where: g = gcd(a,b)
  int64_t g;
  int64_t x;
  int64_t y;
};

static Gcd extended_gcd(int64_t a, int64_t b) {
  if (a == 0) {
    return Gcd{
        .g = b,
        .x = 0,
        .y = 1,
    };
  }
  Gcd gcd = extended_gcd(b % a, a);
  return Gcd{
      .g = gcd.g,
      .x = gcd.y - (b / a) * gcd.x,
      .y = gcd.x,
  };
}
