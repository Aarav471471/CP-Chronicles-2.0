// Problem: Codeforces 2140C - Ultimate Value
//
// Approach:
// Because Alice can undo any swap made by Bob and gain an extra +2*(r - l) cost,
// Bob will never choose to swap and will immediately end the game after Alice's
// first move. Thus Alice either ends the game immediately (gain = 0) or picks
// one pair (l, r) with l < r to maximize delta(altSum) + (r - l):
// - Same parity swap: alternating sum does not change, gain is just r - l
//   (maximum is ((n - 1) / 2) * 2 when n >= 3).
// - Odd l < Even r: gain is (2*a[r] + r) - (2*a[l] + l). Track min(2*a[l] + l).
// - Even l < Odd r: gain is (2*a[l] - l) - (2*a[r] - r). Track max(2*a[l] - l).
//
// Time Complexity: O(n) per test case, O(sum of n) total.
// Space Complexity: O(1) auxiliary space per test case.

#include <algorithm>
#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    constexpr long long kInf = 4000000000000000000LL;

    while (t--) {
        int n;
        cin >> n;

        long long baseSum = 0;
        long long bestGain = (n >= 3) ? static_cast<long long>((n - 1) / 2) * 2 : 0;
        long long minOdd = kInf;
        long long maxEven = -kInf;

        for (int i = 1; i <= n; ++i) {
            long long x;
            cin >> x;

            if (i & 1) {
                baseSum += x;
                if (maxEven > -kInf) {
                    bestGain = max(bestGain, maxEven - (2 * x - i));
                }
                minOdd = min(minOdd, 2 * x + i);
            } else {
                baseSum -= x;
                if (minOdd < kInf) {
                    bestGain = max(bestGain, (2 * x + i) - minOdd);
                }
                maxEven = max(maxEven, 2 * x - i);
            }
        }

        cout << baseSum + bestGain << '\n';
    }

    return 0;
}
