#include <algorithm>
#include <cstdint>
#include <limits>
#include <vector>

static constexpr uint32_t SENTINAL = std::numeric_limits<uint32_t>::max();

static uint32_t n;
static std::vector<std::vector<uint32_t>> adj;

static std::vector<uint32_t> tin;
static std::vector<uint32_t> low;
static std::vector<bool> visited;
static uint32_t timer;

static std::vector<std::vector<uint32_t>> bridgeAdj;

static void is_bridge_callback(uint32_t v, uint32_t u) {
  bridgeAdj[v].push_back(u);
  bridgeAdj[u].push_back(v);
}

static void bridge_dfs(uint32_t v = 0, uint32_t p = SENTINAL) {
  visited[v] = true;
  tin[v] = low[v] = timer++;
  bool parent_skipped = false;
  for (uint32_t u : adj[v]) {
    if (u == p && !parent_skipped) {
      parent_skipped = true;
      continue;
    }
    if (visited[u]) {
      low[v] = std::min(low[v], tin[u]);
    } else {
      bridge_dfs(u, v);
      low[v] = std::min(low[v], low[u]);
      if (low[u] > tin[v]) {
        is_bridge_callback(v, u);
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

int main() {
  // NOTE: Assumes undirected graph throughout.
  n = 100;
  adj.resize(n, {});

  // read edges.

  bridgeAdj.assign(n, {});
  find_bridges();
}
