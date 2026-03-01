#include <bit>
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

static std::vector<int> data;
static size_t size;

static void build() {
  for (int64_t i = size - 2; i >= 0; --i) {
    data[i] = data[i * 2 + 1] + data[i * 2 + 2];
  }
}

static int range_query(uint64_t l, uint64_t r, uint64_t nl = 0,
                       uint64_t nr = size, uint64_t i = 0) {
  if (l >= r) {
    return 0;
  }
  if (l == nl && r == nr) {
    return data[i];
  }
  uint64_t m = (nl + nr) / 2;
  return range_query(l, std::min(r, m), nl, m, i * 2 + 1) +
         range_query(std::max(l, m), r, m, nr, i * 2 + 2);
}

static void update(uint64_t i, int d) {
  uint64_t x = size - 1 + i;
  data[x] += d;
  while (x != 0) {
    x = (x - 1) / 2;
    data[x] += d;
  }
}

int main() {
  uint64_t n = 4;
  assert(n >= 2);
  size = std::bit_ceil(n);
  data.resize(2 * size - 1, 0);
  build();
}
