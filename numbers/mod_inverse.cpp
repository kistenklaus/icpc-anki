#include <cstdint>

static constexpr uint64_t PRIME = 1000000007;

static uint64_t mod_pow(uint64_t a, uint64_t e) {
  a %= PRIME;

  uint64_t r = 1;
  while (e != 0) {
    if ((e & 1) != 0) r = (r * a) % PRIME;
    a = (a * a) % PRIME;
    e >>= 1;
  }
  return r;
}

// Precondition: x % PRIME != 0  (otherwise no inverse exists).
static uint64_t mod_inverse(uint64_t x) {
  x %= PRIME;
  if (x == 0) return 0;          // no inverse; contest code often assumes this won't happen
  return mod_pow(x, PRIME - 2);  // Fermat: x^(p-2) mod p
}

int main() {

}
