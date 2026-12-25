#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int t;
    cin >> t;

    for (int test = 0; test < t; test++) {
        int n, k;
        cin >> n >> k;

        vector<vector<int>> adj(n + 1);
        vector<int> deg(n + 1, 0);

        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
            deg[u]++;
            deg[v]++;
        }

        queue<int> q;
        vector<bool> removed(n + 1, false);
        for (int i = 1; i <= n; i++) {
            if (deg[i] <= 1) {
                q.push(i);
                removed[i] = true;
            }
        }

        int alive = n;
        for (int step = 0; step < k; step++) {
            if (q.empty()) {
                break;
            }
            int sz = q.size();
            for (int i = 0; i < sz; i++) {
                int u = q.front();
                q.pop();
                alive--;

                for (int j = 0; j < (int)adj[u].size(); j++) {
                    int v = adj[u][j];
                    if (removed[v]) {
                        continue;
                    }
                    deg[v]--;
                    if (deg[v] == 1) {
                        q.push(v);
                        removed[v] = true;
                    }
                }
            }
        }

        cout << alive << "\n";
    }

    return 0;
}
