
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<vector<int>> adj(n + 1);

    for (int i = 2; i <= n; ++i) {
        int p;
        cin >> p;
        adj[p].push_back(i);
    }

    vector<int> a(n + 1);
    int k = 0;

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        if (a[i] > 0) ++k;
    }

    if (k <= 1) {
        cout << "YES\n";
        return;
    }

    bool ok = true;

    vector<int> cnt(n + 1, 0);
    vector<int> mn(n + 1, INT_MAX);
    vector<int> mx(n + 1, 0);

    auto dfs = [&](auto& self, int u) -> void {
        if (!ok) return;

        if (a[u] > 0) {
            cnt[u] = 1;
            mn[u] = mx[u] = a[u];
            return;
        }

        struct Seg {
            int l, r;
        };

        vector<Seg> segs;

        for (int v : adj[u]) {
            self(self, v);

            if (!ok) return;

            if (cnt[v] > 0) {
                cnt[u] += cnt[v];
                mn[u] = min(mn[u], mn[v]);
                mx[u] = max(mx[u], mx[v]);

                segs.push_back({mn[v], mx[v]});
            }
        }

        if (cnt[u] == 0) return;

        // Leaf values in the subtree must form a contiguous range.
        if (mx[u] - mn[u] + 1 != cnt[u]) {
            ok = false;
            return;
        }

        // Sort child intervals by their starting values.
        int m = (int)segs.size();

        if (m <= 1) return;

        sort(segs.begin(), segs.end(),
             [](const Seg& x, const Seg& y) {
                 if (x.l != y.l) return x.l < y.l;
                 return x.r < y.r;
             });

        // Check that sorted intervals do not overlap.
        for (int i = 0; i < m; ++i) {
            const auto& cur = segs[i];
            const auto& nxt = segs[(i + 1) % m];

            if (i + 1 < m && cur.r >= nxt.l) {
                ok = false;
                return;
            }
        }

        // Check cyclic adjacency in the original child order.
        vector<Seg> ordered;

        for (int v : adj[u]) {
            if (cnt[v] > 0) {
                ordered.push_back({mn[v], mx[v]});
            }
        }

        int breaks = 0;

        for (int i = 0; i < (int)ordered.size(); ++i) {
            const auto& cur = ordered[i];
            const auto& nxt = ordered[(i + 1) % ordered.size()];

            if (cur.r + 1 != nxt.l &&
                !(cur.r == mx[u] && nxt.l == mn[u])) {
                // Allow non-adjacent intervals.
            }

            if (cur.r > nxt.l) {
                ++breaks;
            }
        }

        if (breaks > 1) {
            ok = false;
        }
    };

    dfs(dfs, 1);

    cout << (ok ? "YES\n" : "NO\n");
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}

/*
Approach:
1. Construct the tree using an adjacency list.
2. Count the number of positive values.
3. If there is at most one positive value, print YES.
4. Perform DFS from the root.
5. For each subtree, maintain:
   - cnt: number of positive values.
   - mn: minimum positive value.
   - mx: maximum positive value.
6. Check whether the values form a contiguous range.
7. Sort the child intervals and check for overlaps.
8. Check cyclic adjacency in the original child order.
9. Print YES if all conditions are satisfied; otherwise NO.

Time Complexity:
- Building the adjacency list: O(N)
- DFS traversal: O(N)
- Sorting child intervals: O(N log N) overall
- Checking intervals: O(N)

Total: O(N log N) per test case.

Space Complexity:
- Adjacency list: O(N)
- Auxiliary arrays: O(N)
- DFS recursion stack: O(N)
- Temporary interval vectors: O(N)

Total: O(N) per test case.
*/
