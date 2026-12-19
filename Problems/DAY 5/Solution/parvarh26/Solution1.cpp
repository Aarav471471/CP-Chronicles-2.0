// Approach:
// SmallR shoots first with hit probability p = a / b, and Zanoes shoots second with q = c / d.
// Either SmallR hits on the first shot (probability p), or both miss (probability (1 - p) * (1 - q))
// and the game returns to the exact initial state. Thus W = p + (1 - p) * (1 - q) * W,
// giving W = p / (1 - (1 - p) * (1 - q)).
//
// Time Complexity: O(1)
// Space Complexity: O(1)

#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    double a, b, c, d;
    if (cin >> a >> b >> c >> d) {
        double p = a / b;
        double q = c / d;
        double r = (1.0 - p) * (1.0 - q);
        double ans = p / (1.0 - r);
        cout << fixed << setprecision(12) << ans << '\n';
    }
    return 0;
}
