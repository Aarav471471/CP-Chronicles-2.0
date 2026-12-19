#include <stdio.h>
#include <string.h>

#define MAXN 5005

char s[MAXN];
char t[2 * MAXN];
int pos[26][MAXN];
int sz[26];

int main() {
    if (scanf("%s", s) != 1) return 0;

    int n = strlen(s);
    memcpy(t, s, n);
    memcpy(t + n, s, n);

    for (int i = 0; i < n; i++) {
        int c = s[i] - 'a';
        pos[c][sz[c]++] = i;
    }

    int wins = 0;
    for (int c = 0; c < 26; c++) {
        if (sz[c] == 0) continue;

        int best = 0;
        for (int d = 1; d < n; d++) {
            int cnt[26] = {0};
            int uniq = 0;
            for (int j = 0; j < sz[c]; j++) {
                int ch = t[pos[c][j] + d] - 'a';
                if (cnt[ch] == 0) uniq++;
                else if (cnt[ch] == 1) uniq--;
                cnt[ch]++;
            }
            if (uniq > best) best = uniq;
        }
        wins += best;
    }

    printf("%.12f\n", (double)wins / n);
    return 0;
}
