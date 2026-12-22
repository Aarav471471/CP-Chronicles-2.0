#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int t;
    cin >> t;

    for (int test = 0; test < t; test++) {
        long long n, rk, ck, rd, cd;
        cin >> n >> rk >> ck >> rd >> cd;

        long long rowTurns = 0;
        if (rk < rd) {
            rowTurns = rd;
        } else if (rk > rd) {
            rowTurns = n - rd;
        }

        long long colTurns = 0;
        if (ck < cd) {
            colTurns = cd;
        } else if (ck > cd) {
            colTurns = n - cd;
        }

        long long ans = rowTurns;
        if (colTurns > ans) {
            ans = colTurns;
        }

        cout << ans << "\n";
    }

    return 0;
}
