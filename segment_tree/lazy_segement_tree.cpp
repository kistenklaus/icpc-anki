
#include <algorithm>
#include <bit>
#include <cstdint>
#include <vector>

struct Node {
  int v;
  int tag;
};

static std::vector<Node> data;
static size_t size;

// combine two values
static int combine(int lhs, int rhs) { return lhs + rhs; }

// combine two tags
static int compose(int lhs, int rhs) { return lhs + rhs; }

// combine tag and value
static void apply(int &v, size_t len, int tag) { v += len * tag; }

static void push_lazy(uint64_t i, size_t n) {
  if (data[i].tag == 0) {
    return;
  }
  uint64_t l = i * 2 + 1;
  uint64_t r = i * 2 + 2;
  apply(data[l].v, n / 2, data[i].tag);
  apply(data[r].v, n / 2, data[i].tag);
  data[l].tag = compose(data[l].tag, data[i].tag);
  data[r].tag = compose(data[r].tag, data[i].tag);
  data[i].tag = 0;
}

static void pull(uint64_t i) {
  data[i].v = combine(data[i * 2 + 1].v, data[i * 2 + 2].v);
}

static void build() {
  for (int64_t i = size - 2; i >= 0; --i) {
    pull(i);
  }
}

static int range_query(uint64_t l, uint64_t r, uint64_t nl = 0,
                       uint64_t nr = size, uint64_t i = 0) {
  if (l >= r) {
    return 0;
  }
  if (l == nl && r == nr) {
    return data[i].v;
  }
  push_lazy(i, nr - nl);
  uint64_t m = (nl + nr) / 2;
  return combine(range_query(l, std::min(r, m), nl, m, i * 2 + 1),
                 range_query(std::max(l, m), r, m, nr, i * 2 + 2));
}

static void range_update(uint64_t l, uint64_t r, int tag, uint64_t nl = 0,
                         uint64_t nr = size, uint64_t i = 0) {
  if (l >= r) {
    return;
  }
  if (l == nl && r == nr) {
    apply(data[i].v, nr - nl, tag);
    data[i].tag = compose(data[i].tag, tag);
    return;
  }
  push_lazy(i, nr - nl);

  uint64_t m = (nl + nr) / 2;
  range_update(l, std::min(r, m), tag, nl, m, i * 2 + 1);
  range_update(std::max(l, m), r, tag, m, nr, i * 2 + 2);
  pull(i);
}

int main() {
  uint64_t n = 100;
  size = std::bit_ceil(n);
  data.resize(2 * size - 1, {});
  data[size - 1 + 1].v = 10;
  build();

  range_update(0, 10, 10);
  range_update(2, 12, -2);

  int x = range_query(1, 2);
}
