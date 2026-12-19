// Approach:
// Root the tree at vertex 1 and compute cnt[u], the number of leaves in the subtree of u,
// using an iterative post-order traversal. A node u != 1 with no children is a leaf (cnt[u] = 1).
// For each query (x, y), the two apples can reach any pair of leaves independently, so the
// total number of destination pairs is cnt[x] * cnt[y].
//
// Time Complexity: O(n + q) per test case
// Space Complexity: O(n)

#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> parent(n + 1, 0);
    vector<int> order;
    order.reserve(n);
    vector<int> st = {1};
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);
        for (int v : adj[u]) {
            if (v != parent[u]) {
                parent[v] = u;
                st.push_back(v);
            }
        }
    }

    vector<long long> cnt(n + 1, 0);
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        int children = 0;
        for (int v : adj[u]) {
            if (v != parent[u]) {
                children++;
                cnt[u] += cnt[v];
            }
        }
        if (children == 0) {
            cnt[u] = 1;
        }
    }

    int q;
    cin >> q;
    while (q--) {
        int x, y;
        cin >> x >> y;
        cout << cnt[x] * cnt[y] << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}
