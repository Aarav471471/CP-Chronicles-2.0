#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;

    vector<vector<long long>> dist(n + 1, vector<long long>(n + 1));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> dist[i][j];
        }
    }

    vector<int> order(n);
    for (int i = 0; i < n; i++) {
        cin >> order[i];
    }

    vector<bool> active(n + 1, false);
    vector<long long> ans(n, 0);

    for (int step = n - 1; step >= 0; step--) {
        int k = order[step];
        active[k] = true;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }

        long long total = 0;
        for (int i = 1; i <= n; i++) {
            if (!active[i]) {
                continue;
            }
            for (int j = 1; j <= n; j++) {
                if (active[j]) {
                    total += dist[i][j];
                }
            }
        }

        ans[step] = total;
    }

    for (int i = 0; i < n; i++) {
        cout << ans[i];
        if (i + 1 < n) {
            cout << " ";
        }
    }
    cout << "\n";

    return 0;
}
