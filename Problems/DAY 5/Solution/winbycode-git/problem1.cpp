#include <bits/stdc++.h>  //Jay katariya
using namespace std;

int main() {
    double a, b, c, d;
    cin >> a >> b >> c >> d;

    double p = a / b;
    double q = c / d;

    double ans = p / (1.0 - (1.0 - p) * (1.0 - q));

    cout << fixed << setprecision(12) << ans << "\n";

    return 0;
}

/*
Approach:
Calculate the probability p = a/b and q = c/d.
Use the probability formula:
ans = p / (1 - (1-p)*(1-q)).
Print the answer with 12 decimal places.

Time Complexity: O(1)
Space Complexity: O(1)
*/
