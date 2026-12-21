#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int t;
    cin >> t;

    for (int test = 0; test < t; test++) {
        int n;
        cin >> n;

        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }

        vector<int> zeroChild;
        vector<int> oneChild;
        zeroChild.push_back(-1);
        oneChild.push_back(-1);

        int ans = 0;

        for (int i = 0; i < n; i++) {
            if (i > 0) {
                int cur = 0;
                int curXor = 0;
                for (int bit = 29; bit >= 0; bit--) {
                    int b = (a[i] >> bit) & 1;
                    int want = 1 - b;
                    if (want == 1) {
                        if (oneChild[cur] != -1) {
                            curXor = curXor | (1 << bit);
                            cur = oneChild[cur];
                        } else {
                            cur = zeroChild[cur];
                        }
                    } else {
                        if (zeroChild[cur] != -1) {
                            curXor = curXor | (1 << bit);
                            cur = zeroChild[cur];
                        } else {
                            cur = oneChild[cur];
                        }
                    }
                }
                if (curXor > ans) {
                    ans = curXor;
                }
            }

            int cur = 0;
            for (int bit = 29; bit >= 0; bit--) {
                int b = (a[i] >> bit) & 1;
                if (b == 0) {
                    if (zeroChild[cur] == -1) {
                        zeroChild[cur] = zeroChild.size();
                        zeroChild.push_back(-1);
                        oneChild.push_back(-1);
                    }
                    cur = zeroChild[cur];
                } else {
                    if (oneChild[cur] == -1) {
                        oneChild[cur] = zeroChild.size();
                        zeroChild.push_back(-1);
                        oneChild.push_back(-1);
                    }
                    cur = oneChild[cur];
                }
            }
        }

        cout << ans << "\n";
    }

    return 0;
}
