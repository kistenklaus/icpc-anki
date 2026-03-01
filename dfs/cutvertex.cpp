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

static std::vector<bool> is_cut; // is_cut[v] == true  <=>  v is articulation point

static void cut_dfs(uint32_t v, uint32_t p = SENTINAL) {
  visited[v] = true;
  tin[v] = low[v] = timer++;

  uint32_t children = 0;
  bool parent_skipped = false; // for multigraphs: skip only one edge to parent

  for (uint32_t u : adj[v]) {
    if (u == p && !parent_skipped) {
      parent_skipped = true;
      continue;
    }

    if (visited[u]) {
      // back-edge (or parallel edge to parent after the first skip)
      low[v] = std::min(low[v], tin[u]);
    } else {
      cut_dfs(u, v);
      low[v] = std::min(low[v], low[u]);

      // v is a cut-vertex if removing v separates child's subtree
      if (p != SENTINAL && low[u] >= tin[v]) {
        is_cut[v] = true;
      }

      ++children;
    }
  }

  // root special case: root is cut-vertex iff it has >= 2 DFS tree children
  if (p == SENTINAL && children > 1) {
    is_cut[v] = true;
  }
}

static void find_cut_vertices() {
  timer = 0;
  visited.assign(n, false);
  tin.assign(n, SENTINAL);
  low.assign(n, SENTINAL);
  is_cut.assign(n, false);

  for (uint32_t i = 0; i < n; ++i) {
    if (!visited[i]) {
      cut_dfs(i);
    }
  }
}

int main() {
  n = 100;
  adj.assign(n, {});

  // read edges (undirected graph)

  find_cut_vertices();

  // Example: collect them
  // std::vector<uint32_t> cuts;
  // for (uint32_t v = 0; v < n; ++v) if (is_cut[v]) cuts.push_back(v);

  return 0;
}
