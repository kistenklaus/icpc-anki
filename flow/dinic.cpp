#include <algorithm>
#include <cstdint>
#include <limits>
#include <queue>
#include <vector>

using uint32_t = std::uint32_t;
using int64_t  = std::int64_t;

struct Edge {
  uint32_t from, to;
  int64_t flow, cap;
  Edge* twin;
};

static uint32_t n;
static std::vector<std::vector<Edge*>> adj;

static void add_edge(uint32_t a, uint32_t b, int64_t cap, bool directed = false) {
  auto ab = new Edge{a, b, 0, cap, nullptr};
  auto ba = new Edge{b, a, 0, directed ? 0 : cap, nullptr};
  ab->twin = ba;
  ba->twin = ab;
  adj[a].push_back(ab);
  adj[b].push_back(ba);
}

static std::vector<uint32_t> dist;
static std::vector<uint32_t> next_it;

static int64_t dfs(uint32_t v, int64_t aug, uint32_t t) {
  if (v == t) return aug;

  auto& i = next_it[v];
  for (; i < adj[v].size(); ++i) {
    auto e = adj[v][i];
    if (dist[e->to] != dist[v] + 1) continue;
    if (e->flow >= e->cap) continue;

    const int64_t pushed = dfs(e->to, std::min<int64_t>(aug, e->cap - e->flow), t);
    if (pushed == 0) continue;

    e->flow += pushed;
    e->twin->flow -= pushed;
    return pushed;
  }
  return 0;
}

static int64_t dinic(uint32_t s, uint32_t t) {
  const uint32_t INF_LVL = std::numeric_limits<uint32_t>::max();
  const int64_t INF_FLOW = std::numeric_limits<int64_t>::max() / 4;

  int64_t flow = 0;
  while (true) {
    dist.assign(n, INF_LVL);
    dist[s] = 0;

    std::queue<uint32_t> q;
    q.push(s);

    while (!q.empty()) {
      const auto v = q.front();
      q.pop();
      for (auto e : adj[v]) {
        if (dist[e->to] == INF_LVL && e->flow < e->cap) {
          dist[e->to] = dist[v] + 1;
          q.push(e->to);
        }
      }
    }

    if (dist[t] == INF_LVL) break;

    next_it.assign(n, 0);
    while (true) {
      const int64_t aug = dfs(s, INF_FLOW, t);
      flow += aug;
      if (aug == 0) break;
    }
  }

  return flow;
}

int main() {
  // set n and build adjacency directly here
  n = 100;
  adj.assign(n, {});

  // example:
  // add_edge(0, 1, 5, true); // directed
  // add_edge(1, 2, 5, true);
  // int64_t f = dinic(0, 2);

  return 0;
}
