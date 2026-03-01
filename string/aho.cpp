#include <array>
#include <cstdint>
#include <queue>
#include <string>
#include <vector>

struct AhoCorasick {
  static constexpr uint32_t A = 26; // 'a'..'z'

  struct Vert {
    // next[c] = next state on character c (0 means root / not-yet-created during trie build)
    std::array<uint32_t, A> next{};

    // suffix link (a.k.a. failure link)
    uint32_t link = 0;

    // dictionary/output link: next state on suffix chain (excluding self) that has out != empty
    uint32_t dict = 0;

    // pattern ids ending exactly at this node
    std::vector<uint32_t> out;

    // aggregated flag: true if this state or any suffix-linked state has a pattern end
    bool marked = false;
  };

  std::vector<Vert> trie = {Vert{}}; // root at index 0

  static uint32_t code(char ch) {
    return (uint32_t)(ch - 'a');
  }

  // Insert a pattern; `id` is your pattern index (0..k-1).
  void add_string(const std::string& s, uint32_t id) {
    uint32_t v = 0;
    for (char ch : s) {
      uint32_t c = code(ch);
      if (trie[v].next[c] == 0) {
        trie[v].next[c] = (uint32_t)trie.size();
        trie.emplace_back();
      }
      v = trie[v].next[c];
    }
    trie[v].out.push_back(id);
    trie[v].marked = true;
  }

  // Build automaton transitions + suffix links (BFS order), and aggregate marked/dict.
  void finalize() {
    struct QItem { uint32_t v, p, plink, pch; };
    std::queue<QItem> q;
    q.push({0, 0, 0, 0});

    while (!q.empty()) {
      QItem cur = q.front();
      q.pop();

      uint32_t v = cur.v;
      uint32_t p = cur.p;
      uint32_t plink = cur.plink;
      uint32_t pch = cur.pch;

      uint32_t link = (p == 0) ? 0 : trie[plink].next[pch];
      trie[v].link = link;

      // Fill transitions; push real trie-edges to BFS.
      for (uint32_t c = 0; c < A; ++c) {
        if (trie[v].next[c] == 0) {
          trie[v].next[c] = trie[link].next[c];
        } else {
          q.push({trie[v].next[c], v, link, c});
        }
      }

      // Aggregates (as in the slides: propagate info along suffix links).
      if (v != 0) trie[v].marked = trie[v].marked || trie[link].marked;

      if (v == 0) {
        trie[v].dict = 0;
      } else if (!trie[link].out.empty()) {
        trie[v].dict = link;
      } else {
        trie[v].dict = trie[link].dict;
      }
    }
  }

  // Transition from state v by character ch (expects ch in 'a'..'z').
  uint32_t step(uint32_t v, char ch) const {
    return trie[v].next[code(ch)];
  }

  // Enumerate all matches in `text`.
  // Calls `on_match(end_pos, pattern_id)` where end_pos is the index in text (0-based) of the last char.
  template <class F>
  void find_all(const std::string& text, F&& on_match) const {
    uint32_t v = 0;
    uint32_t n = (uint32_t)text.size();

    for (uint32_t i = 0; i < n; ++i) {
      v = step(v, text[i]);

      // Walk output chain: v, dict[v], dict[dict[v]], ...
      for (uint32_t u = v; u != 0; u = trie[u].dict) {
        for (uint32_t id : trie[u].out) {
          on_match(i, id);
        }
      }
    }
  }
};
