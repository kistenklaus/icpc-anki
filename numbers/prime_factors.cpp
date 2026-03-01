#include <cstdint>
#include <vector>

// Sieve primes up to `limit` (inclusive).
static std::vector<uint32_t> primes_up_to(uint32_t limit) {
  std::vector<uint8_t> is_comp(limit + 1, 0);
  if (limit >= 0) is_comp[0] = 1;
  if (limit >= 1) is_comp[1] = 1;

  for (uint32_t i = 2; i <= limit / i; ++i) {
    if (is_comp[i]) continue;
    uint32_t j = i * i;
    while (j <= limit) {
      is_comp[j] = 1;
      j += i;
    }
  }

  std::vector<uint32_t> ps;
  for (uint32_t i = 2; i <= limit; ++i) {
    if (!is_comp[i]) ps.push_back(i);
  }
  return ps;
}

struct PrimeFactor {
  uint64_t p;
  uint32_t e;
};

// Factorizes x using a provided prime list that contains all primes up to floor(sqrt(x)).
// Returns factors as (prime, exponent).
static std::vector<PrimeFactor> prime_factors(uint64_t x, const std::vector<uint32_t>& primes) {
  std::vector<PrimeFactor> f;
  if (x < 2) return f;

  for (uint32_t p32 : primes) {
    uint64_t p = (uint64_t)p32;
    if (p > x / p) break;

    if (x % p == 0) {
      uint32_t e = 0;
      while (x % p == 0) {
        x /= p;
        ++e;
      }
      f.push_back({p, e});
    }
  }

  if (x > 1) {
    // leftover is prime
    f.push_back({x, 1});
  }
  return f;
}

// Convenience wrapper: computes primes up to sqrt(x) and factorizes.
static std::vector<PrimeFactor> prime_factors(uint64_t x) {
  if (x < 2) return {};

  // floor(sqrt(x)) without floating point:
  uint64_t r = 1;
  while (r <= x / r) ++r;
  uint64_t limit64 = r - 1;

  uint32_t limit = (uint32_t)limit64; // assumes x fits so sqrt(x) fits in uint32_t for your use-case
  std::vector<uint32_t> ps = primes_up_to(limit);
  return prime_factors(x, ps);
}
