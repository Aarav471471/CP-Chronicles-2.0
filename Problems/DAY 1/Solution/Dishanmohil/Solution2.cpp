#include <bits/stdc++.h>
using namespace std;
 
void solve() {
    int n;
    cin >> n;
 
    /*
     * LOGIC:
     *
     * Goal: Maximize the number of distinct Manhattan distances.
     *
     * For n >= 4:
     * 1. Place n-2 points on the main diagonal:
     *       (1,1), (2,2), ..., (n-2,n-2)
     *
     * 2. Add two points:
     *       (n-1,n) and (n,n)
     *
     * This construction generates every distance from
     * 1 to 2*n-2:
     * - Diagonal pairs generate even distances.
     * - Diagonal points with (n-1,n) generate odd distances.
     * - Diagonal points with (n,n) generate remaining even distances.
     * - The last two points generate distance 1.
     *
     * Special cases:
     * n = 2 and n = 3 have simpler constructions.
     */
 
    if (n == 2) {
        cout << "1 1\n";
        cout << "1 2\n";
        return;
    }
 
    if (n == 3) {
        cout << "2 1\n";
        cout << "2 3\n";
        cout << "3 1\n";
        return;
    }
 
    // Place n-2 points on the main diagonal.
    for (int i = 1; i <= n - 2; i++) {
        cout << i << " " << i << '\n';
    }
 
    // Add the two remaining points.
    cout << n - 1 << " " << n << '\n';
    cout << n << " " << n << '\n';
 
    /*
     * TIME COMPLEXITY: O(n) per test case
     * We print exactly n points.
     *
     * SPACE COMPLEXITY: O(1) auxiliary space
     * We do not use any additional arrays or data structures.
     */
}
 
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
 
    int t;
    cin >> t;
 
    while (t--) {
        solve();
    }
 
    return 0;
}
