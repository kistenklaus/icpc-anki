#include <cstdint>
#include <vector>
#include <cmath>

static uint32_t estimate_nth_prime_upper(uint32_t n) {
  // Small n: just return something safely big enough.
  if (n <= 6) return 15; // primes up to 13

  double nn = (double)n;
  double x = nn * (std::log(nn) + std::log(std::log(nn))); // standard upper bound form
  x += 10.0; // safety margin
  uint32_t lim = (uint32_t)x;
  if (lim < 15) lim = 15;
  return lim;
}

// Returns the first `count` primes.
static std::vector<uint32_t> first_primes(uint32_t count) {
  std::vector<uint32_t> ps;
  if (count == 0) return ps;

  uint32_t limit = estimate_nth_prime_upper(count);

  for (;;) {
    std::vector<uint8_t> is_comp(limit + 1, 0);
    if (limit >= 0) is_comp[0] = 1;
    if (limit >= 1) is_comp[1] = 1;

    for (uint32_t i = 2; i <= limit / i; ++i) {
      if (is_comp[i]) continue;
      uint32_t step = i;
      uint32_t j = i * i;
      while (j <= limit) {
        is_comp[j] = 1;
        j += step;
      }
    }

    ps.clear();
    ps.reserve(count);
    for (uint32_t i = 2; i <= limit && ps.size() < count; ++i) {
      if (!is_comp[i]) ps.push_back(i);
    }

    if (ps.size() == count) return ps;

    // In the unlikely case the estimate was too small, grow and retry.
    limit = limit * 2 + 1;
  }
}

// Naive implementation, but easy to understand and reason about
static bool is_prime_u64(uint64_t x) {
  if (x < 2) return false;
  if (x % 2 == 0) return x == 2;
  if (x % 3 == 0) return x == 3;

  // Check potential factors: 5,7,11,13,... (6k ± 1)
  for (uint64_t d = 5; d <= x / d; d += 6) {
    if (x % d == 0) return false;
    if (x % (d + 2) == 0) return false;
  }
  return true;
}


int main() {

}
