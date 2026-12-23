#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<vector<long long>> dist(n + 1, vector<long long>(n + 1));
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            cin >> dist[i][j];
        }
    }

    vector<int> order(n);
    for (int i = 0; i < n; ++i) {
        cin >> order[i];
    }

    vector<bool> active(n + 1, false);
    vector<long long> ans(n, 0);

    for (int idx = n - 1; idx >= 0; --idx) {
        int k = order[idx];
        active[k] = true;

        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }

        long long total = 0;
        for (int i = 1; i <= n; ++i) {
            if (!active[i]) continue;
            for (int j = 1; j <= n; ++j) {
                if (active[j]) {
                    total += dist[i][j];
                }
            }
        }
        ans[idx] = total;
    }

    for (int i = 0; i < n; ++i) {
        if (i > 0) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';

    return 0;
}
