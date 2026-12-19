#include <bits/stdc++.h>
using namespace std;

// Approach: group the shifts k by the first letter s[k] that Vasya sees.
// for one group, Vasya picks one more position d (same d for every k in the group, since
// he only knows the letter). a shift k is "won" if the letter s[(k+d)%n] appears only once
// among all shifts of the group at that d. so for every d we count letters in the group,
// count how many shifts have a unique letter, and take the best d.
// answer = sum over groups of best count, divided by n.
// Time complexity: O(n^2) total, since the groups split the n shifts (n <= 5000)
// Space complexity: O(n)

int main() {
    string s;
    cin >> s;
    int n = s.size();
    vector<vector<int>> pos(26);
    for (int i = 0; i < n; i++) pos[s[i] - 'a'].push_back(i);

    int total = 0;
    for (int c = 0; c < 26; c++) {
        if (pos[c].empty()) continue;
        int best = 0;
        for (int d = 1; d < n; d++) {
            int cnt[26] = {0};
            for (int k : pos[c]) cnt[s[(k + d) % n] - 'a']++;
            int good = 0;
            for (int x = 0; x < 26; x++)
                if (cnt[x] == 1) good++;
            best = max(best, good);
        }
        total += best;
    }
    printf("%.15f\n", (double)total / n);
    return 0;
}
