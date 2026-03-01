#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <queue>
#include <random>
#include <vector>

struct Edge {
  uint32_t from, to;
  int32_t flow, cap;
  Edge *twin;
};

static uint32_t n;
static std::vector<std::vector<Edge *>> adj;
static std::vector<Edge *> all_edges; // for cleanup between tests

static void reset_graph(uint32_t N) {
  for (Edge *e : all_edges)
    delete e;
  all_edges.clear();
  n = N;
  adj.assign(n, {});
}

// Directed: capacity only a->b (reverse edge cap 0)
static void add_edge_directed(uint32_t a, uint32_t b, int32_t cap) {
  assert(a < n && b < n);
  assert(cap >= 0);
  auto ab = new Edge{a, b, 0, cap, nullptr};
  auto ba = new Edge{b, a, 0, 0, nullptr};
  ab->twin = ba;
  ba->twin = ab;
  adj[a].push_back(ab);
  adj[b].push_back(ba);
  all_edges.push_back(ab);
  all_edges.push_back(ba);
}

// Undirected pipe: |f| <= cap (your original add_edge semantics)
static void add_edge_pipe(uint32_t a, uint32_t b, int32_t cap) {
  assert(a < n && b < n);
  assert(cap >= 0);
  auto ab = new Edge{a, b, 0, cap, nullptr};
  auto ba = new Edge{b, a, 0, cap, nullptr};
  ab->twin = ba;
  ba->twin = ab;
  adj[a].push_back(ab);
  adj[b].push_back(ba);
  all_edges.push_back(ab);
  all_edges.push_back(ba);
}

// O(n*m^2)
static int32_t edmon(uint32_t s, uint32_t t) {
  if (s == t)
    return 0;

  int32_t flow = 0;
  while (true) {
    std::vector<Edge *> inc(n, nullptr);
    std::queue<uint32_t> q;
    q.push(s);
    Edge dummy{};
    inc[s] = &dummy;

    while (!q.empty() && !inc[t]) {
      uint32_t v = q.front();
      q.pop();
      for (Edge *e : adj[v]) {
        if (!inc[e->to] && e->flow < e->cap) {
          inc[e->to] = e;
          q.push(e->to);
        }
      }
    }

    if (!inc[t])
      break;

    int32_t aug = std::numeric_limits<int32_t>::max();
    for (uint32_t v = t; v != s; v = inc[v]->from)
      aug = std::min(aug, inc[v]->cap - inc[v]->flow);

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
  std::vector<uint32_t> vertices;
};

// destructive: subtracts extracted s->t path flows from current flow
static std::vector<DecompPath> decompose(uint32_t s, uint32_t t) {
  if (s == t)
    return {};
  std::vector<DecompPath> out;

  while (true) {
    std::vector<Edge *> inc(n, nullptr);
    std::queue<uint32_t> q;
    q.push(s);
    Edge dummy{};
    inc[s] = &dummy;

    while (!q.empty() && !inc[t]) {
      uint32_t v = q.front();
      q.pop();
      for (Edge *e : adj[v]) {
        if (e->cap > 0 && e->flow > 0 && !inc[e->to]) {
          inc[e->to] = e;
          q.push(e->to);
        }
      }
    }

    if (!inc[t])
      break;

    int32_t aug = std::numeric_limits<int32_t>::max();
    for (uint32_t v = t; v != s; v = inc[v]->from)
      aug = std::min(aug, inc[v]->flow);

    DecompPath p;
    p.flow = aug;
    for (uint32_t v = t;; v = inc[v]->from) {
      p.vertices.push_back(v);
      if (v == s)
        break;
    }
    std::reverse(p.vertices.begin(), p.vertices.end());
    out.push_back(std::move(p));

    for (uint32_t v = t; v != s; v = inc[v]->from) {
      inc[v]->flow -= aug;
      inc[v]->twin->flow += aug;
    }
  }

  return out;
}

// ---------- Assertions / Validators (directed model) ----------

static bool is_original_directed(const Edge *e) {
  return e->cap > 0 && e->twin && e->twin->cap == 0;
}

static void assert_flow_invariants_directed(uint32_t s, uint32_t t) {
  // antisymmetry + capacity range on original edges
  for (uint32_t v = 0; v < n; ++v) {
    for (Edge *e : adj[v]) {
      assert(e->twin);
      assert(e->twin->twin == e);
      assert(e->flow == -e->twin->flow);
      assert(e->flow <= e->cap); // residual representation only needs upper
                                 // bound for all edges
      if (is_original_directed(e)) {
        assert(e->flow >= 0);
        assert(e->flow <= e->cap);
      }
    }
  }

  // flow conservation on original edges
  std::vector<int64_t> bal(n, 0);
  for (uint32_t v = 0; v < n; ++v) {
    for (Edge *e : adj[v]) {
      if (!is_original_directed(e))
        continue;
      bal[e->from] += e->flow;
      bal[e->to] -= e->flow;
    }
  }
  for (uint32_t v = 0; v < n; ++v) {
    if (v == s || v == t)
      continue;
    assert(bal[v] == 0);
  }
}

static int32_t bruteforce_min_cut_directed(uint32_t s, uint32_t t) {
  assert(n <= 20); // just to avoid nonsense usage

  // collect original edges
  struct OE {
    uint32_t a, b;
    int32_t cap;
  };
  std::vector<OE> edges;
  edges.reserve(all_edges.size() / 2);
  for (Edge *e : all_edges) {
    if (is_original_directed(e))
      edges.push_back({e->from, e->to, e->cap});
  }

  int32_t best = std::numeric_limits<int32_t>::max();

  // enumerate subsets S containing s and not containing t
  // bit i indicates vertex i in S
  const uint32_t N = n;
  const uint32_t full = (N == 32) ? 0xFFFFFFFFu : ((1u << N) - 1u);
  (void)full;

  // if N may exceed 31, use uint64_t, but we keep random tests small
  assert(N <= 31);

  const uint32_t Sbit = 1u << s;
  const uint32_t Tbit = 1u << t;

  for (uint32_t mask = 0; mask < (1u << N); ++mask) {
    if ((mask & Sbit) == 0)
      continue;
    if ((mask & Tbit) != 0)
      continue;

    int64_t cut = 0;
    for (auto [a, b, cap] : edges) {
      if ((mask & (1u << a)) && !(mask & (1u << b)))
        cut += cap;
    }
    if (cut < best)
      best = (int32_t)cut;
  }

  if (best == std::numeric_limits<int32_t>::max())
    return 0;
  return best;
}

static bool has_original_edge(uint32_t a, uint32_t b) {
  for (Edge *e : adj[a])
    if (is_original_directed(e) && e->to == b)
      return true;
  return false;
}

static bool exists_positive_flow_path_directed(uint32_t s, uint32_t t) {
  std::vector<char> vis(n, 0);
  std::queue<uint32_t> q;
  q.push(s);
  vis[s] = 1;
  while (!q.empty()) {
    uint32_t v = q.front();
    q.pop();
    if (v == t)
      return true;
    for (Edge *e : adj[v]) {
      if (!is_original_directed(e))
        continue;
      if (e->flow <= 0)
        continue;
      if (!vis[e->to]) {
        vis[e->to] = 1;
        q.push(e->to);
      }
    }
  }
  return false;
}

static void assert_decomposition_directed(uint32_t s, uint32_t t,
                                          int32_t maxflow) {
  auto paths = decompose(s, t);

  int64_t sum = 0;
  for (auto &p : paths) {
    assert(p.flow > 0);
    assert(!p.vertices.empty());
    assert(p.vertices.front() == s);
    assert(p.vertices.back() == t);
    for (size_t i = 0; i + 1 < p.vertices.size(); ++i)
      assert(has_original_edge(p.vertices[i], p.vertices[i + 1]));
    sum += p.flow;
  }
  assert(sum == maxflow);

  // after subtracting s->t paths, no s->t positive-flow path remains
  assert(!exists_positive_flow_path_directed(s, t));
}

int main() {
  // ---- Basic edge cases ----
  {
    reset_graph(5);
    // disconnected => 0
    add_edge_directed(0, 1, 3);
    add_edge_directed(2, 3, 4);
    int32_t f = edmon(0, 4);
    assert(f == 0);
    assert_flow_invariants_directed(0, 4);
  }

  {
    reset_graph(3);
    // s==t => 0 (guard)
    add_edge_directed(0, 1, 10);
    assert(edmon(1, 1) == 0);
  }

  {
    reset_graph(2);
    // zero capacity => 0
    add_edge_directed(0, 1, 0);
    int32_t f = edmon(0, 1);
    assert(f == 0);
    assert_flow_invariants_directed(0, 1);
    assert_decomposition_directed(0, 1, f);
  }

  // ---- Known-value directed graphs ----
  {
    reset_graph(2);
    add_edge_directed(0, 1, 5);
    int32_t f = edmon(0, 1);
    assert(f == 5);
    assert_flow_invariants_directed(0, 1);
    assert_decomposition_directed(0, 1, f);
  }

  {
    reset_graph(2);
    add_edge_directed(0, 1, 3);
    add_edge_directed(0, 1, 2); // parallel edges
    int32_t f = edmon(0, 1);
    assert(f == 5);
    assert_flow_invariants_directed(0, 1);
    assert_decomposition_directed(0, 1, f);
  }

  {
    reset_graph(4);
    // two disjoint paths: 0->1->3 (3) and 0->2->3 (2) => 5
    add_edge_directed(0, 1, 3);
    add_edge_directed(1, 3, 3);
    add_edge_directed(0, 2, 2);
    add_edge_directed(2, 3, 2);
    int32_t f = edmon(0, 3);
    assert(f == 5);
    assert_flow_invariants_directed(0, 3);
    assert_decomposition_directed(0, 3, f);
  }

  {
    reset_graph(4);
    // classic small network: maxflow = 5
    // 0->1 (3), 0->2(2), 1->2(1), 1->3(2), 2->3(3)
    add_edge_directed(0, 1, 3);
    add_edge_directed(0, 2, 2);
    add_edge_directed(1, 2, 1);
    add_edge_directed(1, 3, 2);
    add_edge_directed(2, 3, 3);
    int32_t f = edmon(0, 3);
    assert(f == 5);
    assert_flow_invariants_directed(0, 3);
    assert_decomposition_directed(0, 3, f);
  }

  {
    reset_graph(6);
    // multi-layer: maxflow = 7
    // 0->1 4, 0->2 3
    // 1->3 3, 1->4 2
    // 2->3 2, 2->4 2
    // 3->5 4, 4->5 3
    add_edge_directed(0, 1, 4);
    add_edge_directed(0, 2, 3);
    add_edge_directed(1, 3, 3);
    add_edge_directed(1, 4, 2);
    add_edge_directed(2, 3, 2);
    add_edge_directed(2, 4, 2);
    add_edge_directed(3, 5, 4);
    add_edge_directed(4, 5, 3);
    int32_t f = edmon(0, 5);
    assert(f == 7);
    assert_flow_invariants_directed(0, 5);
    assert_decomposition_directed(0, 5, f);
  }

  // ---- Random directed graphs validated by brute-force min-cut (strong check)
  // ----
  {
    std::mt19937 rng(1234567);
    std::uniform_int_distribution<int> n_dist(2, 8);
    std::uniform_int_distribution<int> cap_dist(0, 6);

    for (int it = 0; it < 300; ++it) {
      uint32_t N = (uint32_t)n_dist(rng);
      reset_graph(N);
      uint32_t s = 0, t = N - 1;

      // generate a random directed graph (no self-loops)
      for (uint32_t a = 0; a < N; ++a) {
        for (uint32_t b = 0; b < N; ++b) {
          if (a == b)
            continue;
          // ~35% density
          if ((rng() % 100) < 35) {
            int32_t cap = (int32_t)cap_dist(rng);
            add_edge_directed(a, b, cap);
          }
        }
      }

      int32_t f = edmon(s, t);
      assert_flow_invariants_directed(s, t);

      int32_t cut = bruteforce_min_cut_directed(s, t);
      assert(f == cut);
    }
  }

  // ---- (Optional) A quick pipe-semantics sanity check ----
  {
    reset_graph(3);
    // triangle: 0-2 direct (1) + 0-1-2 (1) => 2 for pipe model
    add_edge_pipe(0, 1, 1);
    add_edge_pipe(1, 2, 1);
    add_edge_pipe(0, 2, 1);
    int32_t f = edmon(0, 2);
    assert(f == 2);
  }

  reset_graph(0); // cleanup
}
