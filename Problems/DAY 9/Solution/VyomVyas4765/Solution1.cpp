#include <vector>
using namespace std;

class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        const long long INF = 1000000000000LL;
        vector<vector<long long>> dp(k + 2, vector<long long>(n, INF));
        dp[0][src] = 0;

        for (int step = 1; step <= k + 1; step++) {
            for (int i = 0; i < n; i++) {
                dp[step][i] = dp[step - 1][i];
            }
            for (int i = 0; i < (int)flights.size(); i++) {
                int u = flights[i][0];
                int v = flights[i][1];
                int w = flights[i][2];
                if (dp[step - 1][u] < INF && dp[step - 1][u] + w < dp[step][v]) {
                    dp[step][v] = dp[step - 1][u] + w;
                }
            }
        }

        if (dp[k + 1][dst] >= INF) {
            return -1;
        }
        return (int)dp[k + 1][dst];
    }
};
