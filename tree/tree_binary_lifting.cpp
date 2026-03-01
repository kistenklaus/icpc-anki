#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <vector>

struct Edge {
  uint32_t to = 0;
  float w = 0.0f;
};

static std::vector<std::vector<Edge>> adj;

static std::vector<uint32_t> depth;

static constexpr uint32_t SENTIAL = std::numeric_limits<uint32_t>::max();
// binary lifting tables.
static std::vector<std::vector<uint32_t>> up;
static std::vector<std::vector<float>> wpar;
static uint32_t K;
static uint32_t n;

static void lca_dfs(uint32_t v = 0, uint32_t p = SENTIAL, uint32_t d = 0,
                    float w = -std::numeric_limits<float>::infinity()) {
  depth[v] = d;
  up[0][v] = p;
  wpar[0][v] = w;

  for (const Edge &e : adj[v]) {
    if (p != e.to) {
      lca_dfs(e.to, v, d + 1, e.w);
    }
  }
}

static void build_jumptable() {
  for (uint32_t k = 1; k < K; ++k) {
    for (uint32_t v = 0; v < n; ++v) {
      uint32_t mid = up[k - 1][v];
      if (mid == SENTIAL) {
        up[k][v] = SENTIAL;
        wpar[k][v] = wpar[k - 1][v];
      } else {
        up[k][v] = up[k - 1][mid];
        wpar[k][v] = std::max(wpar[k - 1][v], wpar[k - 1][mid]);
      }
    }
  }
}

static uint32_t lift_node(uint32_t v, uint32_t dist, float &max_weight) {
  for (int32_t k = K - 1; k >= 0; --k) {
    if ((dist >> k) & 1u) {
      max_weight = std::max(max_weight, wpar[k][v]);
      v = up[k][v];
      if (v == SENTIAL) {
        break;
      }
    }
  }
  return v;
}

static uint32_t lca_query(uint32_t a, uint32_t b) {
  if (a == b) {
    return a;
  }
  if (depth[a] < depth[b]) {
    std::swap(a, b);
  }
  float tmp{};
  // lift both to the same depth
  a = lift_node(a, depth[a] - depth[b], tmp);
  if (a == b) {
    return a;
  }

  for (int32_t k = K - 1; k >= 0; --k) {
    uint32_t ua = up[k][a];
    uint32_t ub = up[k][b];
    if (ua != ub) {
      a = ua;
      b = ub;
    }
  }
  return up[0][a];
}

static float max_edge_on_path(uint32_t a, uint32_t b) {
  float ans = -std::numeric_limits<float>::infinity();

  if (depth[a] < depth[b]) {
    std::swap(a, b);
  }
  a = lift_node(a, depth[a] - depth[b], ans);
  if (a == b) {
    return ans;
  }

  for (int32_t k = K - 1; k >= 0; --k) {
    uint32_t ua = up[k][a];
    uint32_t ub = up[k][b];
    if (ua != ub) {
      ans = std::max(ans, wpar[k][a]);
      ans = std::max(ans, wpar[k][b]);
      a = ua;
      b = ub;
    }
  }
  ans = std::max(ans, wpar[0][a]);
  ans = std::max(ans, wpar[0][b]);
  return ans;
}

int main() {
  n = 4;
  adj.resize(n, {});

  // read tree edges.

  depth.resize(n, 0);
  K = std::bit_width(n);
  up.assign(K, std::vector<uint32_t>(n, SENTIAL));
  wpar.assign(K,
              std::vector<float>(n, -std::numeric_limits<float>::infinity()));

  lca_dfs();
  build_jumptable();

  // answer queries.
}

