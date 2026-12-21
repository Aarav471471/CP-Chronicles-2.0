// Problem: Codeforces 2181F - Fragmented Nim
//
// Approach:
// Count how many piles have size 1 (c1) and how many have size >= 2 (c2).
// - If c2 == 0, every move takes a pile of size 1 with no choice, so the first
//   player (Alice) wins if and only if c1 is odd.
// - If c2 >= 1, any pile >= 2 lets its active player either clear it completely
//   or reduce it to 1, flipping the parity of 1-piles seen by the opponent.
//   By induction, a state with c2 >= 1 is winning for the active player if
//   and only if c1 is even (when c1 is odd and c2 >= 1, the opponent simply
//   forces a 1-pile move and hands back (c1 - 1, c2) with even 1-piles).
//
// Time Complexity: O(n) per test case, O(sum of n) total.
// Space Complexity: O(1) auxiliary space.

#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        int n;
        cin >> n;

        long long c1 = 0;
        long long c2 = 0;
        for (int i = 0; i < n; ++i) {
            long long a;
            cin >> a;
            if (a == 1) {
                ++c1;
            } else {
                ++c2;
            }
        }

        bool aliceWins = (c2 == 0) ? (c1 % 2 == 1) : (c1 % 2 == 0);
        cout << (aliceWins ? "Alice\n" : "Bob\n");
    }

    return 0;
}
