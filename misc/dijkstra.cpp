#include <cstdint>
#include <limits>
#include <queue>
#include <vector>

static constexpr uint32_t SENTINAL = std::numeric_limits<uint32_t>::max();

static uint32_t n;
struct Edge {
  uint32_t to;
  float w;
};
static std::vector<std::vector<Edge>> adj;

struct DijkstraResult {
  std::vector<float> dist;
  std::vector<uint32_t> pred;
};

static DijkstraResult
dijkstra(uint32_t s, uint32_t t = std::numeric_limits<uint32_t>::max()) {
  float result = std::numeric_limits<float>::infinity();

  DijkstraResult res;
  res.dist.assign(n, std::numeric_limits<float>::infinity());
  res.pred.assign(n, SENTINAL);

  res.dist[s] = 0.0f;

  using QItem = std::pair<float, uint32_t>;
  std::priority_queue<QItem, std::vector<QItem>, std::greater<QItem>> queue;
  queue.push({0.0f, s});
  while (!queue.empty()) {
    auto [d, v] = queue.top();
    queue.pop();
    if (d >= res.dist[v]) {
      continue;
    }

    if (t != SENTINAL && v == t) {
      break;
    }

    for (const Edge &e : adj[v]) {
      float nd = d + e.w;
      if (nd < res.dist[e.to]) {
        res.dist[e.to] = nd;
        res.pred[e.to] = v;
        queue.push({nd, e.to});
      }
    }
  }
  return res;
}

int main() {
  n = 100;
  adj.assign(n, {});
  // read edges

  const auto [dist, pred] = dijkstra(0, 10);

}
