#include <bits/stdc++.h>
using namespace std;

// Approach: let p = a/b be SmallR's chance to hit and q = c/d for Zanoes.
// a round where both miss happens with chance (1-p)*(1-q), and then the game starts over.
// SmallR wins in round k with (miss both)^(k-1) * p, so the answer is a geometric series:
// p * (1 + r + r^2 + ...) = p / (1 - r) where r = (1-p)*(1-q).
// Time complexity: O(1)
// Space complexity: O(1)

int main() {
    double a, b, c, d;
    cin >> a >> b >> c >> d;
    double p = a / b, q = c / d;
    double r = (1 - p) * (1 - q);
    double ans = p / (1 - r);
    printf("%.12f\n", ans);
    return 0;
}
