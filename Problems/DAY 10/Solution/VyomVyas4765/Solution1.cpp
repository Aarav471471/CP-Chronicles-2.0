#include <vector>
#include <set>
using namespace std;

class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        const long long INF = 1000000000000LL;
        vector<vector<long long>> dist(n, vector<long long>(n, INF));

        for (int i = 0; i < n; i++) {
            dist[i][i] = 0;
        }

        for (int i = 0; i < (int)edges.size(); i++) {
            int u = edges[i][0];
            int v = edges[i][1];
            int w = edges[i][2];
            dist[u][v] = w;
            dist[v][u] = w;
        }

        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (dist[i][k] < INF && dist[k][j] < INF) {
                        if (dist[i][k] + dist[k][j] < dist[i][j]) {
                            dist[i][j] = dist[i][k] + dist[k][j];
                        }
                    }
                }
            }
        }

        int bestCity = -1;
        int bestCount = n + 1;

        for (int i = 0; i < n; i++) {
            set<int> reachable;
            for (int j = 0; j < n; j++) {
                if (i != j && dist[i][j] <= distanceThreshold) {
                    reachable.insert(j);
                }
            }
            int count = reachable.size();
            if (count <= bestCount) {
                bestCount = count;
                bestCity = i;
            }
        }

        return bestCity;
    }
};
