#include <cstdint>
#include <string>
#include <vector>

// z[i] = length of the longest substring starting at i that matches s[0..]
static std::vector<uint32_t> z_function(const std::string& s) {
  uint32_t n = (uint32_t)s.size();
  std::vector<uint32_t> z(n, 0);
  if (n == 0) return z;

  uint32_t l = 0;
  uint32_t r = 0; // inclusive right boundary of current [l, r] match window

  for (uint32_t i = 1; i < n; ++i) {
    if (i <= r) {
      uint32_t k = i - l;
      uint32_t cand = r - i + 1;
      z[i] = (z[k] < cand) ? z[k] : cand;
    }
    while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
      ++z[i];
    }
    if (i + z[i] > r + 1) {
      l = i;
      r = i + z[i] - 1;
    }
  }

  return z;
}
