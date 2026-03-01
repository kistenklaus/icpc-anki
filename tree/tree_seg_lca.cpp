#include <algorithm>
#include <bit>
#include <cstdint>
#include <limits>
#include <vector>

static std::vector<std::vector<uint32_t>> adj;

static std::vector<uint32_t> euler_tour;
static std::vector<uint32_t> depth;
static std::vector<uint32_t> first;
static void lca_dfs(uint32_t v = 0,
                    uint32_t p = std::numeric_limits<uint32_t>::max(),
                    uint32_t d = 0) {
  depth[v] = d;
  first[v] = euler_tour.size();
  euler_tour.push_back(v);
  for (uint32_t u : adj[v]) {
    if (u != p) {
      lca_dfs(u, v, d + 1);
      euler_tour.push_back(v);
    }
  }
}

static std::vector<uint32_t> seg;
static size_t seg_size;

static uint32_t seg_combine(uint32_t lhs, uint32_t rhs) {
  if (lhs == std::numeric_limits<uint32_t>::max()) {
    return rhs;
  }
  if (rhs == std::numeric_limits<uint32_t>::max()) {
    return lhs;
  }
  if (depth[lhs] < depth[rhs]) {
    return lhs;
  } else {
    return rhs;
  }
}

static void seg_build() {
  for (int64_t i = seg_size - 2; i >= 0; --i) {
    seg[i] = seg_combine(seg[i * 2 + 1], seg[i * 2 + 2]);
  }
}

static uint32_t range_query(uint64_t l, uint64_t r, uint64_t nl = 0,
                            uint64_t nr = seg_size, uint64_t i = 0) {
  if (l >= r) {
    return std::numeric_limits<uint32_t>::max();
  }
  if (l == nl && r == nr) {
    return seg[i];
  }
  uint64_t m = (nl + nr) / 2;
  return seg_combine(range_query(l, std::min(r, m), nl, m, i * 2 + 1),
                     range_query(std::max(l, m), r, m, nr, i * 2 + 2));
}

int main() {

  uint64_t n = 4;
  adj.resize(n, {});
  // read edges.

  euler_tour.reserve(n * 2 - 1);
  depth.resize(n, std::numeric_limits<uint32_t>::max());
  first.resize(n, std::numeric_limits<uint32_t>::max());
  lca_dfs();

  seg_size = std::bit_ceil(euler_tour.size());
  seg.resize(seg_size * 2 - 1, std::numeric_limits<uint32_t>::max());
  for (uint32_t i = 0; i < euler_tour.size(); ++i) {
    seg[seg_size - 1 + i] = euler_tour[i];
  }
  seg_build();

  uint64_t va = 0;
  uint64_t vb = 1;

  auto [L,R] = std::minmax(first[va], first[vb]);
  uint32_t lca_ab = range_query(L, R + 1);
  uint32_t dist = depth[va] + depth[vb] - 2 * depth[lca_ab];
}
