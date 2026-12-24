#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        const int inf = 1e9;
        vector<vector<int>> dist(n, vector<int>(n, inf));
        for (int i = 0; i < n; ++i) {
            dist[i][i] = 0;
        }
        for (const auto& e : edges) {
            int u = e[0];
            int v = e[1];
            int w = e[2];
            dist[u][v] = min(dist[u][v], w);
            dist[v][u] = min(dist[v][u], w);
        }

        for (int k = 0; k < n; ++k) {
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    if (dist[i][k] < inf && dist[k][j] < inf) {
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                    }
                }
            }
        }

        int bestCity = 0;
        int minCount = n + 1;
        for (int i = 0; i < n; ++i) {
            int count = 0;
            for (int j = 0; j < n; ++j) {
                if (i != j && dist[i][j] <= distanceThreshold) {
                    ++count;
                }
            }
            if (count <= minCount) {
                minCount = count;
                bestCity = i;
            }
        }

        return bestCity;
    }
};
