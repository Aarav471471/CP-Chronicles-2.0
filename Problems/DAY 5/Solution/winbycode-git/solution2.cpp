#include <bits/stdc++.h> //Jay katariya
using namespace std;

int main() {
    string s;
    cin >> s;

    int l = s.size(), wins = 0;
    int cnt[6000][30];

    for (char c = 'a'; c <= 'z'; ++c) {
        memset(cnt, 0, sizeof(cnt));

        for (int i = 0; i < l; ++i) {
            if (s[i] == c) {
                for (int j = 1; j < l; ++j) {
                    cnt[j][s[(i + j) % l] - 'a']++;
                }
            }
        }

        int best = 0;

        for (int j = 1; j < l; ++j) {
            int uniq = 0;

            for (int d = 0; d < 30; ++d) {
                if (cnt[j][d] == 1)
                    uniq++;
            }

            best = max(best, uniq);
        }

        wins += best;
    }

    cout << fixed << setprecision(12)
         << (double)wins / l << endl;

    return 0;
}

/*
Approach:
    We check each character from 'a' to 'z'.For every occurrence of that character, we countthe characters present at each circular distance.Then we count how many characters appear exactly once.We take the maximum count for each character andadd it to wins. Finally, we divide wins by the length of the string
Time Complexity: O(26 * L * L)
Space Complexity: O(6000 * 30)
*/
