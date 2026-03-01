#include <cstdint>
#include <limits>
#include <vector>

static constexpr uint32_t SENTINAL = std::numeric_limits<uint32_t>::max();

static uint32_t n;

struct Edge {
  uint32_t to;
  float w;
};

static std::vector<std::vector<Edge>> adj;

struct BellmanFordResult {
  std::vector<float> dist;
  std::vector<uint32_t> pred;
  bool has_neg_cycle = false;
  std::vector<uint32_t> neg_cycle; // empty unless has_neg_cycle == true
};

// Detects shortest paths from s, and detects/reconstructs a negative cycle
// that is reachable from s (if any).
static BellmanFordResult bellman_ford(uint32_t s) {
  BellmanFordResult res;
  res.dist.assign(n, std::numeric_limits<float>::infinity());
  res.pred.assign(n, SENTINAL);
  res.dist[s] = 0.0f;

  bool changed = false;

  // Relax edges up to n-1 times
  for (uint32_t iter = 1; iter < n; ++iter) {
    changed = false;

    for (uint32_t u = 0; u < n; ++u) {
      if (res.dist[u] == std::numeric_limits<float>::infinity()) continue;

      float du = res.dist[u];
      for (const Edge& e : adj[u]) {
        float nd = du + e.w;
        if (nd < res.dist[e.to]) {
          res.dist[e.to] = nd;
          res.pred[e.to] = u;
          changed = true;
        }
      }
    }

    if (!changed) break;
  }

  // One more pass: if anything improves, there's a reachable negative cycle.
  uint32_t x = SENTINAL;
  for (uint32_t u = 0; u < n; ++u) {
    if (res.dist[u] == std::numeric_limits<float>::infinity()) continue;

    float du = res.dist[u];
    for (const Edge& e : adj[u]) {
      float nd = du + e.w;
      if (nd < res.dist[e.to]) {
        res.dist[e.to] = nd;
        res.pred[e.to] = u;
        x = e.to;
      }
    }
  }

  if (x == SENTINAL) {
    res.has_neg_cycle = false;
    return res;
  }

  res.has_neg_cycle = true;

  // Reconstruct a negative cycle:
  // Move x back n steps to ensure we land inside the cycle.
  for (uint32_t i = 0; i < n; ++i) {
    x = res.pred[x];
  }

  // Walk predecessors until we repeat x.
  std::vector<uint32_t> cyc;
  uint32_t v = x;
  do {
    cyc.push_back(v);
    v = res.pred[v];
  } while (v != x && v != SENTINAL);

  // Close the cycle (x ... x)
  cyc.push_back(x);

  // Reverse for a more natural forward order along pred-links
  for (uint32_t i = 0, j = (uint32_t)cyc.size() - 1; i < j; ++i, --j) {
    uint32_t tmp = cyc[i];
    cyc[i] = cyc[j];
    cyc[j] = tmp;
  }

  res.neg_cycle = cyc;
  return res;
}

int main() {
  n = 100;
  adj.assign(n, {});
  // read edges

  BellmanFordResult r = bellman_ford(0);

  // r.dist[v] shortest distance if no reachable negative cycle affects it
  // r.pred[v] predecessor for path reconstruction
  // r.has_neg_cycle indicates a reachable negative cycle
  // r.neg_cycle contains one such cycle (node list, first == last)

  return 0;
}
