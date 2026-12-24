#include <iostream>
#include <queue>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<vector<int>> adj(n + 1);
        vector<int> deg(n + 1, 0);
        for (int i = 0; i < n - 1; ++i) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
            ++deg[u];
            ++deg[v];
        }

        queue<int> q;
        for (int i = 1; i <= n; ++i) {
            if (deg[i] <= 1) {
                q.push(i);
            }
        }

        int remaining = n;
        while (!q.empty() && k > 0) {
            int layer = static_cast<int>(q.size());
            remaining -= layer;
            while (layer--) {
                int u = q.front();
                q.pop();
                for (int v : adj[u]) {
                    if (--deg[v] == 1) {
                        q.push(v);
                    }
                }
            }
            --k;
        }

        cout << remaining << '\n';
    }
    return 0;
}
