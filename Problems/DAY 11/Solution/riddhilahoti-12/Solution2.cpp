#include <iostream>
#include <vector>
#include <queue>

using namespace std;

void solve() {
    // Approach: Multi-source BFS (layer-by-layer leaf peeling) using vertex degrees; stop after k layers or when no vertices remain.
    // Time Complexity: O(n) per test case, O(sum of n) overall.
    // Space Complexity: O(n) per test case.
    int n, k;
    cin >> n >> k;

    vector<vector<int>> adj(n + 1);
    vector<int> deg(n + 1, 0);

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
        deg[u]++;
        deg[v]++;
    }

    if (n <= 2) {
        cout << 0 << '\n';
        return;
    }

    queue<int> q;
    for (int i = 1; i <= n; ++i) {
        if (deg[i] == 1) {
            q.push(i);
        }
    }

    int remaining = n;
    for (int step = 0; step < k && remaining > 0; ++step) {
        int sz = q.size();
        if (sz == 0) break;
        remaining -= sz;

        while (sz--) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (--deg[v] == 1) {
                    q.push(v);
                }
            }
        }
    }

    cout << remaining << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        solve();
    }

    return 0;
}