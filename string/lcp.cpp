#include <cstdint>
#include <string>
#include <vector>

struct SuffixArrayResult {
  // sa[k] = starting index (0..n-1) of the k-th suffix in lexicographic order.
  std::vector<uint32_t> sa;

  // rank[i] = position of suffix starting at i in `sa`.
  // I.e. sa[ rank[i] ] == i.
  std::vector<uint32_t> rank;

  // lcp[k] = length of the longest common prefix of the two adjacent suffixes
  //          sa[k] and sa[k-1].
  // Convention: lcp[0] == 0.
  std::vector<uint32_t> lcp;
};

static void counting_sort(std::vector<uint32_t>& p, const std::vector<uint32_t>& c, uint32_t classes) {
  uint32_t n = (uint32_t)p.size();
  std::vector<uint32_t> cnt(classes, 0);
  for (uint32_t x : p) ++cnt[c[x]];

  std::vector<uint32_t> pos(classes, 0);
  for (uint32_t i = 1; i < classes; ++i) pos[i] = pos[i - 1] + cnt[i - 1];

  std::vector<uint32_t> p_new(n);
  for (uint32_t x : p) {
    uint32_t cls = c[x];
    p_new[pos[cls]] = x;
    ++pos[cls];
  }
  p.swap(p_new);
}

static SuffixArrayResult compute_suffix_array(const std::string& s) {
  uint32_t n = (uint32_t)s.size();

  // Build suffix array via cyclic shifts on t = s + '\0' (unique smallest sentinel).
  std::string t = s;
  t.push_back('\0');
  uint32_t N = n + 1;

  std::vector<uint32_t> p(N, 0); // order
  std::vector<uint32_t> c(N, 0); // classes

  // Initial sort by character (counting sort over bytes).
  std::vector<uint32_t> cnt(256, 0);
  for (uint32_t i = 0; i < N; ++i) {
    uint32_t ch = (uint32_t)(uint8_t)t[i];
    ++cnt[ch];
  }
  std::vector<uint32_t> pos(256, 0);
  for (uint32_t i = 1; i < 256; ++i) pos[i] = pos[i - 1] + cnt[i - 1];

  for (uint32_t i = 0; i < N; ++i) {
    uint32_t ch = (uint32_t)(uint8_t)t[i];
    p[pos[ch]] = i;
    ++pos[ch];
  }

  uint32_t classes = 1;
  c[p[0]] = 0;
  for (uint32_t i = 1; i < N; ++i) {
    if (t[p[i]] != t[p[i - 1]]) ++classes;
    c[p[i]] = classes - 1;
  }

  // Doubling.
  uint32_t len = 1;
  while (len < N) {
    for (uint32_t i = 0; i < N; ++i) {
      uint32_t x = p[i];
      p[i] = (x + N - len) % N;
    }

    counting_sort(p, c, classes);

    std::vector<uint32_t> c_new(N, 0);
    c_new[p[0]] = 0;
    uint32_t new_classes = 1;

    for (uint32_t i = 1; i < N; ++i) {
      uint32_t cur = p[i];
      uint32_t prev = p[i - 1];

      uint32_t cur2 = (cur + len) % N;
      uint32_t prev2 = (prev + len) % N;

      if (c[cur] != c[prev] || c[cur2] != c[prev2]) ++new_classes;
      c_new[cur] = new_classes - 1;
    }

    c.swap(c_new);
    classes = new_classes;
    len <<= 1;
  }

  // Drop the sentinel suffix at position p[0] == n.
  SuffixArrayResult res;
  res.sa.assign(n, 0);
  for (uint32_t i = 0; i < n; ++i) res.sa[i] = p[i + 1];

  // Build rank (inverse suffix array).
  res.rank.assign(n, 0);
  for (uint32_t k = 0; k < n; ++k) res.rank[res.sa[k]] = k;

  // Kasai LCP in O(n).
  res.lcp.assign(n, 0); // lcp[0] = 0 by convention
  uint32_t k = 0;
  for (uint32_t i = 0; i < n; ++i) {
    uint32_t r = res.rank[i];
    if (r == 0) {
      k = 0;
      continue;
    }
    uint32_t j = res.sa[r - 1];
    while (i + k < n && j + k < n && s[i + k] == s[j + k]) ++k;
    res.lcp[r] = k;
    if (k != 0) --k;
  }

  return res;
}
