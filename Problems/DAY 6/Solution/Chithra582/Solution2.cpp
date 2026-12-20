
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<int> parent(n + 1, 0);
    vector<int> depth(n + 1, 0);
    vector<int> maxDepth(n + 1, 0);

    for (int i = 2; i <= n; i++) {
        cin >> parent[i];
        depth[i] = depth[parent[i]] + 1;
    }

    maxDepth = depth;

    // Calculate maximum depth in each subtree.
    for (int i = n; i >= 2; i--) {
        maxDepth[parent[i]] = max(maxDepth[parent[i]], maxDepth[i]);
    }

    vector<int> first(n + 1, -1);
    vector<int> second(n + 1, -1);

    // Find the two largest subtree depths among each node's children.
    for (int i = 2; i <= n; i++) {
        int p = parent[i];
        int val = maxDepth[i];

        if (val > first[p]) {
            second[p] = first[p];
            first[p] = val;
        } else if (val > second[p]) {
            second[p] = val;
        }
    }

    long long ans = n;

    // Count additional distinct guilds.
    for (int i = 1; i <= n; i++) {
        if (second[i] != -1) {
            ans += second[i] - depth[i];
        }
    }

    cout << ans << '\n';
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
1. Calculate the depth of every node using its parent.
2. Process nodes in reverse order to calculate the maximum
   depth in each subtree.
3. Find the two largest subtree maximum depths among
   the children of every node.
4. Initialize the answer with N because every node
   contributes one unique guild.
5. If a node has at least two children, add the number
   of additional guilds using:
   second[i] - depth[i].
6. Print the final answer.

Time Complexity:
- Calculate depths: O(N)
- Calculate subtree maximum depths: O(N)
- Find two largest child depths: O(N)
- Calculate answer: O(N)

Total: O(N) per test case.

Space Complexity:
- Parent array: O(N)
- Depth arrays: O(N)
- First and second maximum arrays: O(N)

Total: O(N) per test case.
*/
