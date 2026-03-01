#include <algorithm>
#include <cstdint>
#include <limits>
#include <queue>
#include <vector>

// TODO: switch to int64_t

struct Edge {
  uint32_t from, to;
  int32_t flow, cap;
  struct Edge *twin;
};

static uint32_t n;
static std::vector<std::vector<Edge *>> adj;

static void add_edge(uint32_t a, uint32_t b, int32_t cap) {
  auto ab = new Edge{a, b, 0, cap, nullptr};
  // undirected
  auto ba = new Edge{b, a, 0, cap, nullptr};
  // directed
  // auto ba = new Edge{b,a,0,0,nullptr};
  ab->twin = ba;
  ba->twin = ab;
  adj[a].push_back(ab);
  adj[b].push_back(ba);
}

// O(nm^2)
static int32_t edmon(uint32_t s, uint32_t t) {
  if (s == t) {
    return 0;
  }

  int32_t flow = 0;
  while (true) {
    // find augmenting path
    std::vector<Edge *> inc(n, nullptr);
    std::queue<uint32_t> queue;
    queue.push(s);
    struct Edge dummy{};
    inc[s] = &dummy;
    while (!queue.empty()) {
      auto v = queue.front();
      queue.pop();
      for (Edge *e : adj[v]) {
        if (!inc[e->to] && e->flow < e->cap) {
          queue.push(e->to);
          inc[e->to] = e;
        }
      }
    }
    if (!inc[t]) {
      break;
    }
    // find bottleneck
    int32_t aug = std::numeric_limits<int32_t>::max();
    for (uint32_t v = t; v != s; v = inc[v]->from) {
      aug = std::min(aug, inc[v]->cap - inc[v]->flow);
    }
    // augment
    flow += aug;
    for (uint32_t v = t; v != s; v = inc[v]->from) {
      inc[v]->flow += aug;
      inc[v]->twin->flow -= aug;
    }
  }
  return flow;
}

struct DecompPath {
  int32_t flow;
  std::vector<uint32_t> verticies;
};

// returns verticies. (destructive)
static std::vector<DecompPath> decompose(uint32_t s, uint32_t t) {
  std::vector<DecompPath> out;
  if (s == t) {
    return out;
  }

  while (true) {
    std::vector<Edge *> inc(n, nullptr);

    std::queue<uint32_t> queue;
    queue.push(s);
    Edge dummy{};
    inc[s] = &dummy;
    while (!queue.empty() && !inc[t]) {
      uint32_t v = queue.front();
      queue.pop();
      for (Edge *e : adj[v]) {
        if (e->cap > 0 && e->flow > 0 && !inc[e->to]) {
          inc[e->to] = e;
          queue.push(e->to);
        }
      }
    }
    if (!inc[t]) {
      break;
    }
    int32_t aug = std::numeric_limits<int32_t>::max();
    for (uint32_t v = t; v != s; v = inc[v]->from) {
      aug = std::min(aug, inc[v]->flow);
    }
    DecompPath path;
    path.flow = aug;

    for (uint32_t v = t;; v = inc[v]->from) {
      path.verticies.push_back(v);
      if (v == s) {
        break;
      }
    }
    std::reverse(path.verticies.begin(), path.verticies.end());
    out.push_back(std::move(path));

    for (uint32_t v = t; v != s; v = inc[v]->from) {
      inc[v]->flow -= aug;
      inc[v]->twin->flow += aug; // keeps consistency with your representation
    }
  }
  return out;
}

int main() {
  n = 100;
  adj.assign(n, {});

  // read edges
  add_edge(0, 1, 100);

  int32_t flow = edmon(0, 1);
  decompose(0,1);
}
