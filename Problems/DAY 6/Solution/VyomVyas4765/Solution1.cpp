#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<long long> cnt;

void dfs(int u, int p) {
    for (int v : adj[u]) {
        if (v != p) {
            dfs(v, u);
            cnt[u] += cnt[v];
        }
    }
    if (cnt[u] == 0) cnt[u] = 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        adj.assign(n + 1, {});
        cnt.assign(n + 1, 0);

        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        dfs(1, 0);

        int q;
        cin >> q;
        while (q--) {
            int x, y;
            cin >> x >> y;
            cout << cnt[x] * cnt[y] << '\n';
        }
    }
}