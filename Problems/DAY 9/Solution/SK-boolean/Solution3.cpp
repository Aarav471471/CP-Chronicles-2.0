/*
Bellman-Ford:
Finds shortest paths from one source by relaxing every edge up to V-1 times.
It works with negative weights and can detect negative cycles.

Approach:
Set each edge weight to C - P. Use reverse BFS to find vertices
that can reach N, then Bellman-Ford to detect positive cycles
reachable from 1 that can affect N.

Time Complexity: O(N * M)
Space Complexity: O(N + M)
*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

struct Edge {
    int u, v;
    ll w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    ll p;
    cin >> n >> m >> p;

    vector<Edge> edges;
    vector<vector<int>> rev(n + 1);

    for (int i = 0; i < m; i++) {
        int a, b;
        ll c;
        cin >> a >> b >> c;

        edges.push_back({a, b, c - p});
        rev[b].push_back(a);
    }

    vector<bool> canReach(n + 1, false);
    queue<int> q;

    q.push(n);
    canReach[n] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : rev[u]) {
            if (!canReach[v]) {
                canReach[v] = true;
                q.push(v);
            }
        }
    }

    const ll INF = -(1LL << 60);
    vector<ll> dist(n + 1, INF);

    dist[1] = 0;

    for (int i = 0; i < n; i++) {
        bool updated = false;

        for (auto e : edges) {
            if (dist[e.u] == INF) continue;

            if (dist[e.v] < dist[e.u] + e.w) {
                dist[e.v] = dist[e.u] + e.w;
                updated = true;

                if (i == n - 1 && canReach[e.v]) {
                    cout << -1 << '\n';
                    return 0;
                }
            }
        }

        if (!updated) break;
    }

    cout << max(0LL, dist[n]) << '\n';

    return 0;
}
