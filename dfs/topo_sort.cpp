#include <cstdint>
#include <vector>
#include <deque>

static std::vector<std::vector<uint32_t>> adj;

// Kahn's algorithm.
// Returns a topological order of all nodes if DAG.
// If the graph has a cycle, the returned vector will have size < n.
std::vector<uint32_t> topo_sort() {
  uint32_t n = (uint32_t)adj.size();

  std::vector<uint32_t> indeg(n, 0);
  for (uint32_t u = 0; u < n; ++u) {
    for (uint32_t v : adj[u]) {
      ++indeg[v];
    }
  }

  std::deque<uint32_t> q;
  for (uint32_t i = 0; i < n; ++i) {
    if (indeg[i] == 0) {
      q.push_back(i);
    }
  }

  std::vector<uint32_t> order;
  order.reserve(n);

  while (!q.empty()) {
    uint32_t u = q.front();
    q.pop_front();
    order.push_back(u);

    for (uint32_t v : adj[u]) {
      --indeg[v];
      if (indeg[v] == 0) {
        q.push_back(v);
      }
    }
  }

  return order;
}

int main() {
  // Example usage:
  // uint32_t n = 5;
  // adj.assign(n, {});
  // adj[0].push_back(1);
  // adj[0].push_back(2);
  // adj[1].push_back(3);
  // adj[2].push_back(3);
  // adj[3].push_back(4);
  //
  // std::vector<uint32_t> ord = topo_sort();
  // if (ord.size() != adj.size()) { /* cycle exists */ }

  return 0;
}
