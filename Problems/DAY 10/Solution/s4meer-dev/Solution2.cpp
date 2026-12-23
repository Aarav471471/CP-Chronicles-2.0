#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

struct Edge {
    int u;
    int v;
    int w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    const int inf = 1e9;
    vector<vector<int>> dist(n + 1, vector<int>(n + 1, inf));
    for (int i = 1; i <= n; ++i) {
        dist[i][i] = 0;
    }

    vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        dist[edges[i].u][edges[i].v] = min(dist[edges[i].u][edges[i].v], edges[i].w);
        dist[edges[i].v][edges[i].u] = min(dist[edges[i].v][edges[i].u], edges[i].w);
    }

    for (int k = 1; k <= n; ++k) {
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (dist[i][k] < inf && dist[k][j] < inf) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }

    int unused = 0;
    for (const auto& e : edges) {
        if (dist[e.u][e.v] < e.w) {
            ++unused;
        }
    }

    cout << unused << '\n';
    return 0;
}
