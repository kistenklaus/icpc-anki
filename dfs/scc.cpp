#include <cstdint>
#include <limits>
#include <vector>
#include <algorithm>

static constexpr uint32_t SENTINAL = std::numeric_limits<uint32_t>::max();

static uint32_t n;
static std::vector<std::vector<uint32_t>> adj;

static std::vector<uint32_t> stack;
static std::vector<bool> in_stack;
static std::vector<uint32_t> disc;
static uint32_t timer;
static std::vector<uint32_t> comp;
static uint32_t cc;

static uint32_t scc_dfs(uint32_t v) {
  stack.push_back(v);
  in_stack[v] = true;
  uint32_t low = disc[v] = timer++;
  for (uint32_t u : adj[v]) {
    if (disc[u] == SENTINAL) {
      low = std::min(low, scc_dfs(u));
    }
    if (in_stack[u]) {
      low = std::min(low, disc[u]);
    }
  }
  if (low == disc[v]) {
    uint32_t c = cc++;
    uint32_t u;
    do {
      u = stack.back();
      in_stack[u] = false;
      stack.pop_back();
      comp[u] = c;
    } while (u != v);
  }
  return low;
}

static std::vector<std::vector<uint32_t>> scc_adj;

static void scc() {
  stack.clear();
  in_stack.assign(n, false);
  disc.assign(n, SENTINAL);
  timer = 0;
  comp.assign(n, SENTINAL);
  cc = 0;

  for (uint32_t v = 0; v < n; ++v) {
    if (disc[v] == SENTINAL) {
      scc_dfs(v);
    }
  }

  std::vector<uint32_t> seen(cc, SENTINAL);
  scc_adj.assign(cc, {});
  for (uint32_t v = 0; v < n; ++v) {
    uint32_t cv = comp[v];
    for (uint32_t u : adj[v]) {
      uint32_t cu = comp[u];
      if (cv == cu) {
        continue;
      }
      if (seen[cu] != cv) {
        seen[cu] = cv;
        scc_adj[cv].push_back(cu);
      }
    }

  }
}

int main() { 
  n = 100; 
  adj.assign(n, {});
  // read edges

  scc();

  // scc_adj <- now represents the scc graph
}
