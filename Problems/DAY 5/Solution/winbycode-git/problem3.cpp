#include <bits/stdc++.h>  // sir i have used bit of Ai
using namespace std;

const int MOD = 998244353;
long long binpow(long long a, long long b) {
    long long res = 1;
    a %= MOD;
    while (b > 0) {
        if (b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}
long long inv(long long x) {
    return binpow(x, MOD - 2);
}

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, long long>>> seg(m + 1);
    long long all_off = 1;

    for (int i = 0; i < n; i++) {
        int l, r;
        long long p, q;
        cin >> l >> r >> p >> q;
        long long prob_on = p * inv(q) % MOD;
        long long prob_off = (1 - prob_on + MOD) % MOD;

        all_off = all_off * prob_off % MOD;

        long long w = prob_on * inv(prob_off) % MOD;
        seg[r].push_back({l, w});
    }

    vector<long long> dp(m + 1, 0);
    dp[0] = 1;
    for (int r = 1; r <= m; r++) {
        for (auto &it : seg[r]) {
            int l = it.first;
            long long w = it.second;
            dp[r] = (dp[r] + dp[l - 1] * w) % MOD;
        }
    }
    cout << dp[m] * all_off % MOD << endl;

    return 0;
}

/*
Approach:
First calculate the probability of every segment being on and off.
Store each segment according to its right endpoint.
Then use DP to calculate the required combinations.
At the end, multiply the DP result by the probability
that all segments are off.

Time Complexity: O(n + m + MOD-independent modular exponentiation costs)
Space Complexity: O(n + m)
*/
