#include <iostream>
#include <vector>

using namespace std;

void solve() {
    // Approach: Build directed edges between consecutive non-author elements in each screenshot, then detect cycles via array-based Kahn's topological sort.
    // Time Complexity: O(n * k) per test case, O(sum of n * k) overall.
    // Space Complexity: O(n * k) per test case.
    int n, k;
    cin >> n >> k;

    vector<vector<int>> adj(n + 1);
    vector<int> indeg(n + 1, 0);

    for (int i = 0; i < k; ++i) {
        int author;
        cin >> author;
        int prev = -1;
        for (int j = 1; j < n; ++j) {
            int cur;
            cin >> cur;
            if (prev != -1) {
                adj[prev].push_back(cur);
                indeg[cur]++;
            }
            prev = cur;
        }
    }

    if (k == 1) {
        cout << "YES\n";
        return;
    }

    vector<int> q;
    q.reserve(n);
    for (int i = 1; i <= n; ++i) {
        if (indeg[i] == 0) {
            q.push_back(i);
        }
    }

    size_t head = 0;
    while (head < q.size()) {
        int u = q[head++];
        for (int v : adj[u]) {
            if (--indeg[v] == 0) {
                q.push_back(v);
            }
        }
    }

    cout << ((int)q.size() == n ? "YES\n" : "NO\n");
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