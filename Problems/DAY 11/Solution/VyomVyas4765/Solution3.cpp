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
        vector<int> indeg(n + 1, 0);

        for (int row = 0; row < k; row++) {
            vector<int> line(n);
            for (int i = 0; i < n; i++) {
                cin >> line[i];
            }
            for (int i = 1; i + 1 < n; i++) {
                int u = line[i];
                int v = line[i + 1];
                adj[u].push_back(v);
                indeg[v]++;
            }
        }

        queue<int> q;
        for (int i = 1; i <= n; i++) {
            if (indeg[i] == 0) {
                q.push(i);
            }
        }

        int count = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            count++;

            for (int i = 0; i < (int)adj[u].size(); i++) {
                int v = adj[u][i];
                indeg[v]--;
                if (indeg[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (count == n) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }

    return 0;
}
