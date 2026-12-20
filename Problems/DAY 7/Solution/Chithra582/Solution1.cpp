
/*
Approach:
1. The final remaining element is the XOR of two original elements.
2. By choosing which two elements remain until the end,
   we can obtain the XOR of any pair.
3. Therefore, the answer is the maximum pairwise XOR.
4. Use a Binary Trie to store the binary representation
   of previously processed elements.
5. For every element, find the maximum XOR with an earlier
   element by preferring the opposite bit.
6. Update the maximum answer and insert the current element.

Time Complexity:
- Trie insertion: O(31)
- Maximum XOR query: O(31)
- Processing all elements: O(31 * N)

Total: O(31 * N) per test case.

Space Complexity:
- Binary Trie: O(31 * N)
- Input array: O(N)

Total: O(31 * N).
*/

#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    TrieNode* child[2];

    TrieNode() {
        child[0] = child[1] = nullptr;
    }
};

class BinaryTrie {
private:
    TrieNode* root;

public:
    BinaryTrie() {
        root = new TrieNode();
    }

    void insert(int x) {
        TrieNode* node = root;

        for (int i = 30; i >= 0; i--) {
            int bit = (x >> i) & 1;

            if (node->child[bit] == nullptr) {
                node->child[bit] = new TrieNode();
            }

            node = node->child[bit];
        }
    }

    int getMaxXor(int x) {
        TrieNode* node = root;
        int result = 0;

        for (int i = 30; i >= 0; i--) {
            int bit = (x >> i) & 1;
            int opposite = bit ^ 1;

            if (node->child[opposite] != nullptr) {
                result |= (1 << i);
                node = node->child[opposite];
            } else {
                node = node->child[bit];
            }
        }

        return result;
    }
};

void solve() {
    int n;
    cin >> n;

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    BinaryTrie trie;

    int ans = 0;

    trie.insert(a[0]);

    for (int i = 1; i < n; i++) {
        ans = max(ans, trie.getMaxXor(a[i]));
        trie.insert(a[i]);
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
