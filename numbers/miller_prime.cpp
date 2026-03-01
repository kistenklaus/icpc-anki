#include <cstdint>

// -------- Naive primality test (trial division, 6k ± 1) --------
// Good when x is small enough (e.g. up to ~1e12-ish depending on time limits).
static bool is_prime_naive_u64(uint64_t x) {
  if (x < 2) return false;
  if (x % 2 == 0) return x == 2;
  if (x % 3 == 0) return x == 3;

  for (uint64_t d = 5; d <= x / d; d += 6) {
    if (x % d == 0) return false;
    if (x % (d + 2) == 0) return false;
  }
  return true;
}

// -------- Miller–Rabin (deterministic for uint64_t) --------
// Uses a standard 7-base set that is deterministic for all 64-bit integers.

static uint64_t mul_mod_u64(uint64_t a, uint64_t b, uint64_t mod) {
  return (uint64_t)((__int128)a * (__int128)b % (__int128)mod);
}

static uint64_t pow_mod_u64(uint64_t a, uint64_t e, uint64_t mod) {
  uint64_t r = 1 % mod;
  a %= mod;
  while (e != 0) {
    if (e & 1) r = mul_mod_u64(r, a, mod);
    a = mul_mod_u64(a, a, mod);
    e >>= 1;
  }
  return r;
}

static bool mr_witness_u64(uint64_t a, uint64_t n, uint64_t d, uint32_t s) {
  // n-1 = d * 2^s with d odd
  uint64_t x = pow_mod_u64(a % n, d, n);
  if (x == 1 || x == n - 1) return true;

  for (uint32_t i = 1; i < s; ++i) {
    x = mul_mod_u64(x, x, n);
    if (x == n - 1) return true;
  }
  return false;
}

static bool is_prime_miller_rabin_u64(uint64_t n) {
  if (n < 2) return false;

  // quick small prime checks (also handles even numbers)
  static const uint32_t small_primes[] = {2u, 3u, 5u, 7u, 11u, 13u, 17u, 19u, 23u, 29u, 31u, 37u};
  for (uint32_t p : small_primes) {
    if (n == (uint64_t)p) return true;
    if (n % (uint64_t)p == 0) return false;
  }

  // write n-1 = d * 2^s
  uint64_t d = n - 1;
  uint32_t s = 0;
  while ((d & 1) == 0) {
    d >>= 1;
    ++s;
  }

  // Deterministic bases for 64-bit
  static const uint64_t bases[] = {
    2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL
  };

  for (uint64_t a : bases) {
    if (a % n == 0) return true;             // a == 0 mod n => not a witness
    if (!mr_witness_u64(a, n, d, s)) return false;
  }
  return true;
}
