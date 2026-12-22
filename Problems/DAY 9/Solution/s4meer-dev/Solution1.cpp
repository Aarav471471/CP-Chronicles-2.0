// Problem: LeetCode 787 - Cheapest Flights Within K Stops
//
// Approach:
// At most k stops means a path can use at most k + 1 edges. Run Bellman-Ford
// for k + 1 iterations starting with dist[src] = 0. In each iteration, copy
// dist into nextDist and relax every flight [u, v, w] using only dist[u] from
// the previous round so multiple edges are never chained within one pass.
//
// Time Complexity: O(k * E), where E is the number of flights.
// Space Complexity: O(n) for the distance arrays.

#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        const int inf = 1e9;
        vector<int> dist(n, inf);
        dist[src] = 0;

        for (int i = 0; i <= k; ++i) {
            vector<int> nextDist = dist;
            for (const auto& f : flights) {
                int u = f[0];
                int v = f[1];
                int w = f[2];
                if (dist[u] != inf && dist[u] + w < nextDist[v]) {
                    nextDist[v] = dist[u] + w;
                }
            }
            dist = std::move(nextDist);
        }

        return dist[dst] == inf ? -1 : dist[dst];
    }
};
