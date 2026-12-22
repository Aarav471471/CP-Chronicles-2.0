// Problem: CSES 1673 - High Score
//
// Approach:
// Run Bellman-Ford from room 1 for n - 1 passes to find the maximum score
// to every reachable room. In parallel, run a BFS from room n on the reversed
// graph to know which rooms can reach n. On the n-th relaxation pass, if any
// reachable room v still improves and can reach n, a positive cycle lies on
// some 1 -> n walk, so the answer is -1; otherwise print dist[n].
//
// Time Complexity: O(n * m)
// Space Complexity: O(n + m)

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
    if (!(cin >> n >> m)) return 0;

    vector<Edge> edges(m);
    vector<vector<int>> rev(n + 1);
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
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

    cout << dist[n] << '\n';
    return 0;
}
