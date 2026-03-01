#include <iostream>
#include <vector>
using namespace std;

// Fenwick over indices [0..n-1] (here: distance)
struct Fenwick {
    int n = 0;
    vector<int> bit;
    Fenwick() = default;
    explicit Fenwick(int n_) { init(n_); }
    void init(int n_) {
        n = max(1, n_);
        bit.assign(n + 1, 0);
    }
    void add(int idx, int delta) {
        if (idx < 0) return;
        if (idx >= n) return; // should not happen if sized correctly
        for (int i = idx + 1; i <= n; i += i & -i) bit[i] += delta;
    }
    int sum_prefix(int idx) const { // sum [0..idx]
        if (idx < 0) return 0;
        if (idx >= n) idx = n - 1;
        int res = 0;
        for (int i = idx + 1; i > 0; i -= i & -i) res += bit[i];
        return res;
    }
};

struct CentroidIE {
    int n;
    vector<vector<int>> g;

    vector<int> sz, cpar, clevel;
    vector<char> blocked;

    // For each node u:
    // cent[u][lvl] = centroid at that level
    // dist[u][lvl] = distance(u, cent[u][lvl])
    vector<vector<int>> cent, dist;

    // max distance used to size BITs
    vector<int> maxAll;  // max distance to centroid c among all nodes
    vector<int> maxSub;  // for centroid node x (as child in centroid tree):
                         // max distance from nodes in subtree(x) to parent(x)

    vector<Fenwick> bitAll; // per centroid c: counts of active nodes by dist to c
    vector<Fenwick> bitSub; // per centroid-child x: counts by dist to parent(x)
    vector<char> active;

    explicit CentroidIE(int n_=0) { init(n_); }

    void init(int n_) {
        n = n_;
        g.assign(n, {});
        sz.assign(n, 0);
        cpar.assign(n, -1);
        clevel.assign(n, 0);
        blocked.assign(n, 0);
        cent.assign(n, {});
        dist.assign(n, {});
        maxAll.assign(n, 0);
        maxSub.assign(n, 0);
        bitAll.assign(n, Fenwick());
        bitSub.assign(n, Fenwick());
        active.assign(n, 0);
    }

    void add_edge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    int dfs_sz(int u, int p) {
        sz[u] = 1;
        for (int v : g[u]) if (v != p && !blocked[v]) sz[u] += dfs_sz(v, u);
        return sz[u];
    }

    int dfs_centroid(int u, int p, int tot) {
        for (int v : g[u]) if (v != p && !blocked[v]) {
            if (sz[v] > tot / 2) return dfs_centroid(v, u, tot);
        }
        return u;
    }

    void dfs_record(int u, int p, int d, int lvl, int c) {
        if ((int)cent[u].size() <= lvl) {
            cent[u].resize(lvl + 1);
            dist[u].resize(lvl + 1);
        }
        cent[u][lvl] = c;
        dist[u][lvl] = d;
        maxAll[c] = max(maxAll[c], d);

        for (int v : g[u]) if (v != p && !blocked[v]) {
            dfs_record(v, u, d + 1, lvl, c);
        }
    }

    void build(int entry = 0) { build_rec(entry, -1, 0); finalize_bits(); }

    void build_rec(int entry, int parent, int lvl) {
        int tot = dfs_sz(entry, -1);
        int c = dfs_centroid(entry, -1, tot);

        cpar[c] = parent;
        clevel[c] = lvl;

        // record centroid-distance info for all nodes in this component at level lvl
        dfs_record(c, -1, 0, lvl, c);

        blocked[c] = 1;
        for (int v : g[c]) if (!blocked[v]) build_rec(v, c, lvl + 1);
    }

    void finalize_bits() {
        // compute maxSub[child] by scanning node chains:
        // for node u, for each ancestor centroid at level i-1, the child is centroid at level i
        for (int u = 0; u < n; u++) {
            int L = (int)cent[u].size();
            for (int i = 1; i < L; i++) {
                int child = cent[u][i];       // deeper centroid
                int parentLvl = i - 1;
                int d_to_parent = dist[u][parentLvl];
                maxSub[child] = max(maxSub[child], d_to_parent);
            }
        }

        // init BITs
        for (int c = 0; c < n; c++) {
            bitAll[c].init(maxAll[c] + 1);
            bitSub[c].init(maxSub[c] + 1); // ok if maxSub[c]=0 (Fenwick size >=1)
        }
    }

    // toggle active state of node u
    void toggle(int u) {
        int delta = active[u] ? -1 : +1;
        active[u] ^= 1;

        int prevChild = -1;
        // iterate from deepest centroid to root centroid (increasing inclusion-exclusion clarity)
        for (int i = (int)cent[u].size() - 1; i >= 0; i--) {
            int c = cent[u][i];
            int d = dist[u][i];

            bitAll[c].add(d, delta);
            if (prevChild != -1) {
                // prevChild is the centroid-child directly below c on u's centroid-chain
                bitSub[prevChild].add(d, delta);
            }
            prevChild = c;
        }
    }

    // count active nodes within distance <= k from u
    int query(int u, int k) const {
        int res = 0;
        int prevChild = -1;

        for (int i = (int)cent[u].size() - 1; i >= 0; i--) {
            int c = cent[u][i];
            int d = dist[u][i];
            int rem = k - d;

            res += bitAll[c].sum_prefix(rem);
            if (prevChild != -1) {
                res -= bitSub[prevChild].sum_prefix(rem);
            }
            prevChild = c;
        }
        return res;
    }
};

// -------- Example main --------
// Input mode:
//   n q
//   n-1 edges (1-indexed)
//   q lines:
//      1 v       (toggle v)
//      2 v k     (count active within dist<=k)
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    if (!(cin >> n >> q)) {
        // Hardcoded demo if no input
        // Tree: 1-2, 2-3, 2-4, 4-5, 4-6
        CentroidIE cd(6);
        auto ae = [&](int a, int b){ cd.add_edge(a-1, b-1); };
        ae(1,2); ae(2,3); ae(2,4); ae(4,5); ae(4,6);
        cd.build();

        cd.toggle(0); // activate 1
        cd.toggle(5); // activate 6

        // from node 5 (id=4), within k=2: nodes {6} at dist2, (1 at dist3) => 1
        cout << cd.query(4, 2) << "\n"; // expect 1
        // within k=3: {6,1} => 2
        cout << cd.query(4, 3) << "\n"; // expect 2
        return 0;
    }

    CentroidIE cd(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v; cin >> u >> v; --u; --v;
        cd.add_edge(u, v);
    }
    cd.build();

    while (q--) {
        int t; cin >> t;
        if (t == 1) {
            int v; cin >> v; --v;
            cd.toggle(v);
        } else {
            int v, k; cin >> v >> k; --v;
            cout << cd.query(v, k) << "\n";
        }
    }
    return 0;
}
