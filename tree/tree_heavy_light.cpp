#include <algorithm>
#include <bit>
#include <cstdint>
#include <limits>
#include <vector>

static constexpr uint32_t SENTINAL = std::numeric_limits<uint32_t>::max();

static uint32_t n;
static std::vector<std::vector<uint32_t>> adj;

static std::vector<uint32_t> parent;
static std::vector<uint32_t> depth;
static std::vector<uint32_t> sub;   // subtree size
static std::vector<uint32_t> heavy; // heavy child.

static uint32_t subsize_dfs(uint32_t v = 0, uint32_t p = SENTINAL,
                            uint32_t d = 0) {
  depth[v] = d;
  parent[v] = p;
  sub[v] = 1;
  heavy[v] = SENTINAL;

  uint32_t msz = 0;
  for (uint32_t u : adj[v]) {
    if (p != u) {
      uint32_t sz = subsize_dfs(u, v, d + 1);
      if (msz < sz) {
        msz = sz;
        heavy[v] = u;
      }
      sub[v] += sz;
    }
  }
  return sub[v];
}

uint32_t timer = 0;
static std::vector<uint32_t> head; // head of the decomposed path
static std::vector<uint32_t> pos;  //
void decompose(uint32_t v = 0, uint32_t h = 0) {
  head[v] = h;
  pos[v] = timer++;
  if (heavy[v] != SENTINAL) {
    decompose(heavy[v], h);
  }
  for (uint32_t u : adj[v]) {
    if (u != parent[v] && u != heavy[v]) {
      decompose(u, u);
    }
  }
}

struct Node {
  uint32_t v = 0;
  int tag = 0;
};
static size_t seg_size;
static std::vector<Node> seg;

static uint32_t combine(uint32_t lhs, const uint32_t rhs) { return lhs + rhs; }

static uint32_t compose(uint32_t lhs, uint32_t rhs) { return lhs + rhs; }
static void apply(uint32_t &v, size_t len, int tag) { v += len * tag; }

static void push_lazy(uint32_t i, size_t n) {
  if (seg[i].tag == 0) {
    return;
  }
  uint32_t l = i * 2 + 1;
  uint32_t r = i * 2 + 2;
  apply(seg[l].v, n / 2, seg[i].tag);
  apply(seg[r].v, n / 2, seg[i].tag);
  seg[l].tag = compose(seg[l].tag, seg[i].tag);
  seg[r].tag = compose(seg[r].tag, seg[i].tag);
  seg[i].tag = 0;
}

static void pull(uint32_t i) {
  seg[i].v = combine(seg[i * 2 + 1].v, seg[i * 2 + 2].v);
}

static void seg_build() {
  for (int32_t i = seg_size - 2; i >= 0; --i) {
    pull(i);
  }
}

static uint32_t range_query(uint32_t l, uint32_t r, uint32_t nl = 0,
                            uint32_t nr = seg_size, uint32_t i = 0) {
  if (l >= r) {
    return 0;
  }
  if (l == nl && r == nr) {
    return seg[i].v;
  }
  push_lazy(i, nr - nl);
  uint32_t m = (nl + nr) / 2;
  return combine(range_query(l, std::min(r, m), nl, m, i * 2 + 1),
                 range_query(std::max(l, m), r, m, nr, i * 2 + 2));
}

static void range_update(uint32_t l, uint32_t r, int tag, uint32_t nl = 0,
                         uint32_t nr = seg_size, uint32_t i = 0) {
  if (l >= r) {
    return;
  }
  if (l == nl && r == nr) {
    apply(seg[i].v, nr - nl, tag);
    seg[i].tag = compose(seg[i].tag, tag);
    return;
  }
  push_lazy(i, nr - nl);
  uint32_t m = (nl + nr) / 2;
  range_update(l, std::min(r, m), tag, nl, m, i * 2 + 1);
  range_update(std::max(l, m), r, tag, m, nr, i * 2 + 2);
  pull(i);
}

static uint32_t path_query(uint32_t a, uint32_t b) {
  uint32_t ans = 0;
  while (head[a] != head[b]) {
    if (depth[head[a]] < depth[head[b]]) {
      std::swap(a, b);
    }
    ans = combine(ans, range_query(pos[head[a]], pos[a] + 1));
    a = parent[head[a]];
    if (a == SENTINAL) {
      break;
    }
  }
  if (a == SENTINAL || b == SENTINAL) {
    return ans;
  }
  if (depth[a] > depth[b]) {
    std::swap(a, b);
  }
  return combine(ans, range_query(pos[a], pos[b] + 1));
}

static void path_update(uint32_t a, uint32_t b, int tag) {
  while (head[a] != head[b]) {
    if (depth[head[a]] < depth[head[b]]) {
      std::swap(a, b);
    }
    range_update(pos[head[a]], pos[a] + 1, tag);
    a = parent[head[a]];
    if (a == SENTINAL) {
      break;
    }
  }
  if (a == SENTINAL || b == SENTINAL) {
    return;
  }
  if (depth[a] > depth[b]) {
    std::swap(a, b);
  }
  range_update(pos[a], pos[b] + 1, tag);
}

int main() {
  n = 10;

  adj.resize(n, {});
  // read edges

  parent.resize(n, SENTINAL);
  depth.resize(n, SENTINAL);
  sub.resize(n, 0);
  heavy.resize(n, SENTINAL);

  subsize_dfs();
  head.resize(n, SENTINAL);
  pos.resize(n, SENTINAL);
  timer = 0;
  decompose();

  seg_size = std::bit_ceil(n);
  seg.resize(2 * seg_size - 1, {});
  // read node values
  for (uint32_t i = 0; i < n; ++i) {
    seg[seg_size - 1 + pos[i]].v = 42;
  }
  seg_build();

  uint32_t count = path_query(2, 3 + 1);
  path_update(2, 3 + 1, -count);
}
