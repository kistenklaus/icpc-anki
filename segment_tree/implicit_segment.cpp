#include <cstdint>
#include <limits>
#include <vector>

static constexpr uint32_t SENTINAL = std::numeric_limits<uint32_t>::max();

struct Node {
  int64_t v = 0;      // segment sum
  int64_t tag = 0;    // pending range-add
  uint32_t l = SENTINAL;
  uint32_t r = SENTINAL;
};

static std::vector<Node> data;
static uint64_t size_range;   // the tree covers [0, size_range)
static uint32_t root;

// combine two values
static int64_t combine(int64_t lhs, int64_t rhs) { return lhs + rhs; }

// combine two tags
static int64_t compose(int64_t lhs, int64_t rhs) { return lhs + rhs; }

// apply tag to value over segment length
static void apply(uint32_t idx, uint64_t len, int64_t tag) {
  data[idx].v += (int64_t)((__int128)len * (__int128)tag);
  data[idx].tag = compose(data[idx].tag, tag);
}

static uint32_t new_node() {
  data.push_back(Node{});
  return (uint32_t)(data.size() - 1);
}

static uint32_t ensure_left(uint32_t idx) {
  if (data[idx].l == SENTINAL) data[idx].l = new_node();
  return data[idx].l;
}

static uint32_t ensure_right(uint32_t idx) {
  if (data[idx].r == SENTINAL) data[idx].r = new_node();
  return data[idx].r;
}

static void push_lazy(uint32_t idx, uint64_t nl, uint64_t nr) {
  int64_t t = data[idx].tag;
  if (t == 0) return;

  uint64_t len = nr - nl;
  if (len <= 1) { // leaf
    data[idx].tag = 0;
    return;
  }

  uint64_t m = (nl + nr) / 2;
  uint32_t li = ensure_left(idx);
  uint32_t ri = ensure_right(idx);

  apply(li, m - nl, t);
  apply(ri, nr - m, t);

  data[idx].tag = 0;
}

static void pull(uint32_t idx) {
  int64_t lv = 0;
  int64_t rv = 0;
  if (data[idx].l != SENTINAL) lv = data[data[idx].l].v;
  if (data[idx].r != SENTINAL) rv = data[data[idx].r].v;
  data[idx].v = combine(lv, rv);
}

static int64_t range_query(uint64_t l, uint64_t r,
                           uint32_t idx, uint64_t nl, uint64_t nr) {
  if (l >= r) return 0;
  if (idx == SENTINAL) return 0;

  if (l == nl && r == nr) return data[idx].v;

  push_lazy(idx, nl, nr);
  uint64_t m = (nl + nr) / 2;

  int64_t left_sum  = 0;
  int64_t right_sum = 0;

  if (l < m) {
    uint64_t rr = (r < m) ? r : m;
    left_sum = range_query(l, rr, data[idx].l, nl, m);
  }
  if (r > m) {
    uint64_t ll = (l > m) ? l : m;
    right_sum = range_query(ll, r, data[idx].r, m, nr);
  }

  return combine(left_sum, right_sum);
}

static void range_update(uint64_t l, uint64_t r, int64_t tag,
                         uint32_t idx, uint64_t nl, uint64_t nr) {
  if (l >= r) return;

  if (l == nl && r == nr) {
    apply(idx, nr - nl, tag);
    return;
  }

  push_lazy(idx, nl, nr);
  uint64_t m = (nl + nr) / 2;

  if (l < m) {
    uint64_t rr = (r < m) ? r : m;
    uint32_t li = ensure_left(idx);
    range_update(l, rr, tag, li, nl, m);
  }
  if (r > m) {
    uint64_t ll = (l > m) ? l : m;
    uint32_t ri = ensure_right(idx);
    range_update(ll, r, tag, ri, m, nr);
  }

  pull(idx);
}

// Convenience wrappers (assumes 0 <= l <= r <= size_range)
static int64_t range_query(uint64_t l, uint64_t r) {
  return range_query(l, r, root, 0, size_range);
}

static void range_update(uint64_t l, uint64_t r, int64_t tag) {
  range_update(l, r, tag, root, 0, size_range);
}

int main() {
  uint64_t n = 100;

  // Choose covered range. For “array of length n”, use bit_ceil(n) like before:
  size_range = std::bit_ceil(n);

  data.clear();
  root = new_node();

  // point set example: a[1] += 10
  range_update(1, 2, 10);

  range_update(0, 10, 10);
  range_update(2, 12, -2);

  int64_t x = range_query(1, 2);
  (void)x;
}
