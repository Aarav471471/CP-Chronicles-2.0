
#include <iostream>
#include <vector>
using namespace std;

void dfs(int u, int parent, const vector<vector<int>>& adj,
         vector<long long>& leaves) {

    bool has_child = false;
    leaves[u] = 0;

    for (int v : adj[u]) {
        if (v == parent) continue;

        has_child = true;
        dfs(v, u, adj, leaves);
        leaves[u] += leaves[v];
    }

    if (!has_child) {
        leaves[u] = 1;
    }
}

void solve() {
    int n;
    cin >> n;

    vector<vector<int>> adj(n + 1);

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<long long> leaves(n + 1, 0);

    dfs(1, 0, adj, leaves);

    int q;
    cin >> q;

    while (q--) {
        int x, y;
        cin >> x >> y;

        cout << leaves[x] * leaves[y] << '\n';
    }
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
1. Construct an adjacency list to represent the tree.
2. Perform DFS starting from node 1.
3. If a node has no children, consider it a leaf and assign
   leaves[node] = 1.
4. For every non-leaf node, calculate the sum of leaf counts
   of all its children.
5. For each query (x, y), print leaves[x] * leaves[y].

Time Complexity:
- Building the adjacency list: O(N)
- DFS traversal: O(N)
- Each query: O(1)
- Total: O(N + Q) per test case.

Space Complexity:
- Adjacency list: O(N)
- Leaf count array: O(N)
- DFS recursion stack: O(N)
- Total: O(N) per test case.
*/
