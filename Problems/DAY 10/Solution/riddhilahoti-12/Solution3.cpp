#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    // Approach: Reverse deletion order + Floyd-Warshall, summing active prefix 0..k after each added vertex.
    // Time Complexity: O(n^3)
    // Space Complexity: O(n^2)
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<vector<int>> orig(n, vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> orig[i][j];
        }
    }

    vector<int> order(n);
    for (int i = n - 1; i >= 0; --i) {
        int x;
        cin >> x;
        order[i] = x - 1;
    }

    vector<vector<int>> dist(n, vector<int>(n));
    for (int i = 0; i < n; ++i) {
        int u = order[i];
        for (int j = 0; j < n; ++j) {
            dist[i][j] = orig[u][order[j]];
        }
    }

    vector<long long> ans(n);
    for (int k = 0; k < n; ++k) {
        const auto& dk = dist[k];
        for (int i = 0; i < n; ++i) {
            auto& di = dist[i];
            int dik = di[k];
            for (int j = 0; j < n; ++j) {
                int val = dik + dk[j];
                if (val < di[j]) {
                    di[j] = val;
                }
            }
        }

        long long total = 0;
        for (int i = 0; i <= k; ++i) {
            const auto& di = dist[i];
            for (int j = 0; j <= k; ++j) {
                total += di[j];
            }
        }
        ans[n - 1 - k] = total;
    }

    for (int i = 0; i < n; ++i) {
        if (i > 0) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';

    return 0;
}