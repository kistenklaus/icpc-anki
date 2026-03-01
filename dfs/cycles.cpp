#include <algorithm>
#include <cstdint>
#include <limits>
#include <vector>

static uint32_t n;
static std::vector<std::vector<uint32_t>> adj;
// 0 = unvisited, 1 = in current recursion stack (visiting), 2 = finished
static std::vector<bool> visited;
static std::vector<uint32_t> parent;
static std::vector<uint32_t> cycle_nodes; // one found cycle (nodes in order)

bool dfs(uint32_t v) {
  visited[v] = true;
  for (uint32_t to : adj[v]) {
    if (!visited[to]) {
      parent[to] = v;
      if (dfs(to)) {
        return true;
      }
    } else if (visited[to]) {
      // Back edge v -> to found => cycle exists, reconstruct it.
      cycle_nodes.clear();
      cycle_nodes.push_back(to);
      for (int x = (int)v; x != (int)to; x = parent[x]) {
        cycle_nodes.push_back(x);
      }
      cycle_nodes.push_back(to);
      std::reverse(cycle_nodes.begin(), cycle_nodes.end());
      return true;
    }
  }
  visited[v] = 2; // finished
  return false;
}

bool has_cycles() {
  visited.assign(n, false);
  parent.assign(n, std::numeric_limits<uint32_t>::max());
  cycle_nodes.clear();

  for (uint32_t i = 0; i < n; ++i) {
    if (!visited[i]) {
      if (dfs(i))
        return true;
    }
  }
  return false;
}

int main() {
  n = 100;
  adj.assign(n, {});

  // read edges

  bool has_cycle = has_cycles();
}
