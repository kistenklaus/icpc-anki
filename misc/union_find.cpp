#include <cstdint>
#include <vector>

static std::vector<uint32_t> uf_repr;
static std::vector<uint32_t> uf_rank;

static void uf_init(uint32_t n) {
  uf_repr.resize(n);
  uf_rank.resize(n);
  for (uint32_t i = 0; i < n; ++i) {
    uf_repr[i] = i;
    uf_rank[i] = 0;
  }
}

static uint32_t uf_find(uint32_t v) {
  uint32_t r = v;
  while (uf_repr[r] != r) {
    r = uf_repr[r];
  }
  while (uf_repr[v] != v) {
    uint32_t p = uf_repr[v];
    uf_repr[v] = r;
    v = p;
  }
  return r;
}

bool uf_unite(uint32_t a, uint32_t b) {
  a = uf_find(a);
  b = uf_find(b);
  if (a == b) {
    return false;
  }
  if (uf_rank[a] < uf_rank[b]) {
    std::swap(a, b);
  }
  uf_repr[b] = a;
  if (uf_rank[a] == uf_rank[b]) {
    ++uf_rank[a];
  }
  return true;
}

int main() { uint32_t n = 10; }
