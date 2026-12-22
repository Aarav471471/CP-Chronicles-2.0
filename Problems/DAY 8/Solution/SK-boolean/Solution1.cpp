/*
Approach:
Handle row and column movements independently. Krug escapes
in the direction away from Doran, so the distance is rd or
n - rd for rows, and cd or n - cd for columns. Take the maximum
of both distances.

Time Complexity: O(1) per test case, O(t) total.
Space Complexity: O(1).
*/

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        long long n, rk, ck, rd, cd;
        cin >> n >> rk >> ck >> rd >> cd;

        long long ans = 0;

        if (rk != rd)
            ans = max(ans, rk < rd ? rd : n - rd);

        if (ck != cd)
            ans = max(ans, ck < cd ? cd : n - cd);

        cout << ans << '\n';
    }

    return 0;
}
