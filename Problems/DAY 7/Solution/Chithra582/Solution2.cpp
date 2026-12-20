
/*
Approach:
1. Read the number of elements N.
2. Print the first N-3 positive integers.
3. Calculate their XOR and store it in x.
4. Choose two large distinct powers of 2:
   case1 = 2^29
   case2 = 2^30
5. Calculate the last number using:
   case3 = x ^ case1 ^ case2
6. Print the three remaining numbers.

Time Complexity:
- Printing and calculating XOR for N-3 elements: O(N)
- Calculating the last three elements: O(1)

Total: O(N) per test case.

Space Complexity:
- Only a few variables are used.
- No additional array or data structure is used.

Total: O(1).
*/

#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    cin >> n;

    long long x = 0;

    for (int i = 1; i <= n - 3; ++i) {
        cout << i << " ";
        x ^= i;
    }

    long long case1 = (1LL << 29);
    long long case2 = (1LL << 30);
    long long case3 = x ^ case1 ^ case2;

    cout << case1 << " " << case2 << " " << case3 << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}
