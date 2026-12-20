
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;

    map<long long, int> cnt;
    long long sum_a = 0;

    for (int i = 0; i < n; ++i) {
        long long x;
        cin >> x;
        cnt[x]++;
        sum_a += x;
    }

    vector<long long> b(m);
    long long sum_b = 0;

    for (int i = 0; i < m; ++i) {
        cin >> b[i];
        sum_b += b[i];
    }

    if (sum_a != sum_b) {
        cout << "No\n";
        return;
    }

    queue<long long> q;

    for (long long x : b) {
        q.push(x);
    }

    int splits = 0;
    int max_splits = n - m;

    while (!q.empty()) {
        long long x = q.front();
        q.pop();

        auto it = cnt.find(x);

        if (it != cnt.end() && it->second > 0) {
            it->second--;

            if (it->second == 0) {
                cnt.erase(it);
            }
        } else {
            if (x <= 1 || splits >= max_splits) {
                cout << "No\n";
                return;
            }

            splits++;

            long long left = x / 2;
            long long right = (x + 1) / 2;

            q.push(left);
            q.push(right);
        }
    }

    cout << (cnt.empty() ? "Yes\n" : "No\n");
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
Approach:
1. Store the elements of array A in a map with their frequencies.
2. Calculate the sum of both arrays.
3. If the sums are different, print No.
4. Insert all elements of array B into a queue.
5. Process each element from the queue:
   - If the element exists in the map, decrease its frequency.
   - Otherwise, split it into two parts:
       left = x / 2
       right = (x + 1) / 2
   - Insert both parts into the queue.
6. Stop if splitting is impossible or exceeds n - m.
7. If all required elements are matched and the map is empty,
   print Yes. Otherwise, print No.

Time Complexity:
- Building the frequency map: O(N log N)
- Processing queue elements: O(N log N)
- Total: O(N log N).

Space Complexity:
- Frequency map: O(N)
- Queue: O(N)
- Array B: O(M)
- Total: O(N + M).
*/
