// Problem: Codeforces 2152B - Catching the Krug
//
// Approach:
// Doran moves in any of the 8 directions (Chebyshev distance <= T after T turns),
// while the Krug only moves orthogonally (Manhattan distance <= T after T turns)
// on the grid [0, n] x [0, n].
//
// For each axis independently, if the Krug starts closer to a boundary than Doran
// (e.g. rK < rD), the Krug can flee straight to row 0 and force Doran to spend at
// least rD turns just to reach row 0 (symmetrically n - rD if rK > rD, cD if
// cK < cD, or n - cD if cK > cD). On the other hand, within T* = max of those
// boundary distances, Doran's reachable square covers every cell reachable by the
// Krug because the Krug cannot move more than T* steps in the opposite direction.
//
// Time Complexity: O(1) per test case, O(t) total.
// Space Complexity: O(1) auxiliary space.

#include <algorithm>
#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        long long n, rK, cK, rD, cD;
        cin >> n >> rK >> cK >> rD >> cD;

        long long ans = 0;
        if (rK < rD) ans = max(ans, rD);
        if (rK > rD) ans = max(ans, n - rD);
        if (cK < cD) ans = max(ans, cD);
        if (cK > cD) ans = max(ans, n - cD);

        cout << ans << '\n';
    }

    return 0;
}
