
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, k;
    cin >> n >> k;

    // Minimum turns = n
    // Maximum turns = 2*n - 1
    if (k < n || k >= 2 * n) {
        cout << "NO\n";
        return;
    }

    cout << "YES\n";

    // x numbers will form the maximum-turn construction.
    int x = k - n + 1;

    if (x == 1) {
        // One number: matched immediately.
        cout << "1 1 ";
    }
    else {
        // Construct a sequence taking exactly 2*x - 1 turns.
        cout << "1 2 ";

        for (int i = 1; i <= x - 2; i++) {
            cout << i + 2 << " " << i << " ";
        }

        cout << x - 1 << " " << x << " ";
    }

    // Remaining numbers are placed in adjacent equal pairs.
    // Each such pair takes exactly one turn.
    for (int i = 1; i <= n - x; i++) {
        cout << x + i << " " << x + i << " ";
    }

    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}

/*
Logic:
1. Minimum possible turns = n.
2. Maximum possible turns = 2*n - 1.
3. If k is outside this range, print NO.

4. Let x = k - n + 1.

5. Construct the first x numbers using:
   1 2 3 1 4 2 5 3 ... (x-1) x

   This construction takes exactly 2*x - 1 turns.

6. Append the remaining numbers as adjacent pairs:
   (x+1) (x+1), (x+2) (x+2), ...

   Each adjacent pair takes exactly one turn.

Total turns:
   (2*x - 1) + (n - x)
 = n + x - 1
 = k

Time Complexity:  O(n) per test case.
Space Complexity: O(1) auxiliary space.
*/
