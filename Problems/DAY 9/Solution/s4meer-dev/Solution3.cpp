// Problem: AtCoder ABC137 E - Coins Respawn
//
// Approach:
// Since paying P coins per minute on a walk of T edges subtracts T * P from the
// total coins collected, replace each edge's gain C_i with net weight C_i - P.
// Use Bellman-Ford from vertex 1 for N - 1 passes to find the maximum net score
// to each vertex, and BFS from vertex N on the reversed graph to find vertices
// that can reach N. If any vertex v reachable from 1 and able to reach N still
// improves on the N-th pass, a positive cycle exists so output -1; otherwise
// output max(0LL, dist[N]).
//
// Time Complexity: O(N * M)
// Space Complexity: O(N + M)

#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

struct Edge {
    int u;
    int v;
    long long w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    long long p;
    if (!(cin >> n >> m >> p)) return 0;

    vector<Edge> edges(m);
    vector<vector<int>> rev(n + 1);
    for (int i = 0; i < m; ++i) {
        long long c;
        cin >> edges[i].u >> edges[i].v >> c;
        edges[i].w = c - p;
        rev[edges[i].v].push_back(edges[i].u);
    }

    vector<bool> canReachN(n + 1, false);
    queue<int> q;
    canReachN[n] = true;
    q.push(n);
    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        for (int prev : rev[cur]) {
            if (!canReachN[prev]) {
                canReachN[prev] = true;
                q.push(prev);
            }
        }
    }

    constexpr long long inf = 100000000000000000LL;
    vector<long long> dist(n + 1, -inf);
    dist[1] = 0;

    for (int i = 0; i < n - 1; ++i) {
        bool changed = false;
        for (const auto& e : edges) {
            if (dist[e.u] != -inf && dist[e.u] + e.w > dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
                changed = true;
            }
        }
        if (!changed) break;
    }

    for (const auto& e : edges) {
        if (dist[e.u] != -inf && dist[e.u] + e.w > dist[e.v] && canReachN[e.v]) {
            cout << -1 << '\n';
            return 0;
        }
    }

    cout << max(0LL, dist[n]) << '\n';
    return 0;
}
