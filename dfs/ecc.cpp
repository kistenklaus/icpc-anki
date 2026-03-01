#include <algorithm>
#include <cstdint>
#include <limits>
#include <vector>

static constexpr uint32_t SENTINAL = std::numeric_limits<uint32_t>::max();

static uint32_t n, m;
struct Edge {
  uint32_t to;
  uint32_t id;
};
static std::vector<std::vector<Edge>> adj;

static std::vector<uint32_t> tin;
static std::vector<uint32_t> low;
static std::vector<bool> visited;
static uint32_t timer;

static std::vector<bool> is_bridge;
static std::vector<std::pair<uint32_t, uint32_t>> bridges;

static void bridge_dfs(uint32_t v, uint32_t p = SENTINAL) {
  visited[v] = true;
  tin[v] = low[v] = timer++;
  bool parent_skipped = false;
  for (const Edge &e : adj[v]) {
    if (e.to == p && !parent_skipped) {
      parent_skipped = true;
      continue;
    }
    if (visited[e.to]) {
      low[v] = std::min(low[v], tin[e.to]);
    } else {
      bridge_dfs(e.to, v);
      low[v] = std::min(low[v], low[e.to]);
      if (low[e.to] > tin[v]) {
        is_bridge[e.id] = true;
        bridges.push_back({v, e.to});
      }
    }
  }
}

static void find_bridges() {
  timer = 0;
  visited.assign(n, false);
  tin.assign(n, SENTINAL);
  low.assign(n, SENTINAL);
  for (uint32_t i = 0; i < n; ++i) {
    if (!visited[i]) {
      bridge_dfs(i);
    }
  }
}

static std::vector<uint32_t> comp;
static void build_dfs(uint32_t c, uint32_t v) {
  comp[v] = c;
  for (const Edge &e : adj[v]) {
    if (is_bridge[e.id]) {
      continue;
    }
    if (comp[e.to] != SENTINAL) {
      continue;
    }
    build_dfs(c, e.to);
  }
}

static std::vector<std::vector<uint32_t>> ecc_adj;

static void build_ecc() {
  is_bridge.assign(m, false);
  bridges.clear();
  find_bridges();
  comp.assign(n, SENTINAL);
  uint32_t cc = 0;
  for (uint32_t v = 0; v < n; ++v) {
    if (comp[v] == SENTINAL) {
      build_dfs(cc++, v);
    }
  }
  ecc_adj.assign(cc, {});
  for (const auto& [u,v] : bridges) {
    uint32_t cu = comp[u];
    uint32_t cv = comp[v];
    ecc_adj[cu].push_back(cv);
    ecc_adj[cv].push_back(cu);
  }

}

int main() {
  // NOTE: Assumes undirected graph throughout.
  n = 100;
  m = 500;
  adj.resize(n, {});

  // read edges.
  for (uint32_t i = 0; i < m; ++i) {
    uint32_t u; // <- read
    uint32_t v; // <- read
    adj[u].push_back({v, i});
    adj[v].push_back({u, i});
  }

  build_ecc();

  // afterwards ecc_adj is a forest (not always a tree!)
}
