#include <iostream>
#include <vector>
using namespace std;

int main() {
    int t;
    cin >> t;

    for (int test = 0; test < t; test++) {
        int n;
        cin >> n;

        vector<int> parent(n + 1, 0);
        vector<int> max1(n + 1, 0);
        vector<int> max2(n + 1, 0);

        for (int i = 2; i <= n; i++) {
            cin >> parent[i];
        }

        for (int i = n; i >= 2; i--) {
            int height = max1[i] + 1;
            int par = parent[i];

            if (height > max1[par]) {
                max2[par] = max1[par];
                max1[par] = height;
            } else if (height > max2[par]) {
                max2[par] = height;
            }
        }

        long long ans = n;
        for (int i = 1; i <= n; i++) {
            ans = ans + max2[i];
        }

        cout << ans << "\n";
    }

    return 0;
}