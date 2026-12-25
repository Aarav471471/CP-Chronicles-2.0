#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main() {
    // Approach: Kahn's algorithm (BFS topological sort) using in-degrees; if fewer than n nodes are processed, a cycle exists.
    // Time Complexity: O(n + m)
    // Space Complexity: O(n + m)
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<vector<int>> adj(n + 1);
    vector<int> indeg(n + 1, 0);

    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        indeg[b]++;
    }

    queue<int> q;
    for (int i = 1; i <= n; ++i) {
        if (indeg[i] == 0) {
            q.push(i);
        }
    }

    vector<int> order;
    order.reserve(n);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);

        for (int v : adj[u]) {
            if (--indeg[v] == 0) {
                q.push(v);
            }
        }
    }

    if ((int)order.size() != n) {
        cout << "IMPOSSIBLE\n";
    } else {
        for (int i = 0; i < n; ++i) {
            if (i > 0) cout << ' ';
            cout << order[i];
        }
        cout << '\n';
    }

    return 0;
}