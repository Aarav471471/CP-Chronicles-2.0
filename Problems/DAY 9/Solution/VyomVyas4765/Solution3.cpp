#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Edge {
    int u;
    int v;
    long long w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    long long p;
    cin >> n >> m >> p;

    vector<Edge> edges(m);
    vector<vector<int>> revAdj(n + 1);
    for (int i = 0; i < m; i++) {
        long long c;
        cin >> edges[i].u >> edges[i].v >> c;
        edges[i].w = c - p;
        revAdj[edges[i].v].push_back(edges[i].u);
    }

    vector<bool> canReachN(n + 1, false);
    queue<int> q;
    canReachN[n] = true;
    q.push(n);

    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        for (int i = 0; i < (int)revAdj[cur].size(); i++) {
            int prev = revAdj[cur][i];
            if (!canReachN[prev]) {
                canReachN[prev] = true;
                q.push(prev);
            }
        }
    }

    const long long NEG_INF = -1000000000000000000LL;
    vector<long long> dist(n + 1, NEG_INF);
    dist[1] = 0;

    for (int step = 0; step < n - 1; step++) {
        for (int i = 0; i < m; i++) {
            int u = edges[i].u;
            int v = edges[i].v;
            long long w = edges[i].w;
            if (dist[u] != NEG_INF && dist[u] + w > dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    bool infinite = false;
    for (int i = 0; i < m; i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        long long w = edges[i].w;
        if (dist[u] != NEG_INF && dist[u] + w > dist[v]) {
            if (canReachN[v]) {
                infinite = true;
                break;
            }
        }
    }

    if (infinite) {
        cout << -1 << "\n";
    } else if (dist[n] < 0) {
        cout << 0 << "\n";
    } else {
        cout << dist[n] << "\n";
    }

    return 0;
}
