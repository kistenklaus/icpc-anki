#include <cstdint>
#include <limits>

static constexpr uint64_t SENTIAL = std::numeric_limits<uint64_t>::max();

static int64_t emod(int64_t n, int64_t d) {
  int64_t x = n % d;
  if (x < 0) {
    x += d;
  }
  return x;
}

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

struct Crt {
  uint64_t t;
  uint64_t lcm;
};

// Given t = a (mod m) and t = b (mod n), then
// crt finds the t, such that both equations are fulfilled.
static Crt crt(int64_t a, int64_t m, int64_t b, int64_t n) {
  Gcd gcd = extended_gcd(m, n);
  int64_t diff = b - a;
  if (diff % gcd.g) {
    return Crt{
        .t = SENTIAL,
        .lcm = 0,
    };
  }
  int64_t m1 = m / gcd.g;
  int64_t n1 = n / gcd.g;
  int64_t rhs = diff / gcd.g;

  int64_t k = emod(rhs * gcd.x, n1);

  int64_t t = a + m * k;
  int64_t lcm = m1 * n;
  return Crt{
      .t = static_cast<uint64_t>(emod(t, lcm)),
      .lcm = static_cast<uint64_t>(lcm),
  };
}
