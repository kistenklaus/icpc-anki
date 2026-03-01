#include <cstdint>
#include <string>
#include <vector>

// p[i] = length of longest proper prefix of s that is a suffix of s[0..i]
static std::vector<uint32_t> prefix_function(const std::string& s) {
  uint32_t n = (uint32_t)s.size();
  std::vector<uint32_t> p(n, 0);

  for (uint32_t i = 1; i < n; ++i) {
    uint32_t j = p[i - 1];
    while (j > 0 && s[i] != s[j]) {
      j = p[j - 1];
    }
    if (s[i] == s[j]) {
      ++j;
    }
    p[i] = j;
  }

  return p;
}
