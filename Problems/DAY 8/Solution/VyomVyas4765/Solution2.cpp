#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int t;
    cin >> t;

    for (int test = 0; test < t; test++) {
        int n;
        cin >> n;

        vector<long long> a(n + 1);
        long long base = 0;
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            if (i % 2 == 1) {
                base += a[i];
            } else {
                base -= a[i];
            }
        }

        long long bestGain = 0;
        if (n % 2 == 1) {
            bestGain = n - 1;
        } else {
            bestGain = n - 2;
        }

        bool hasOdd = false;
        bool hasEven = false;
        long long minOdd = 0;
        long long maxEven = 0;

        for (int i = 1; i <= n; i++) {
            if (i % 2 == 1) {
                if (hasEven) {
                    long long gain = maxEven - (2 * a[i] - i);
                    if (gain > bestGain) {
                        bestGain = gain;
                    }
                }
                long long curOdd = 2 * a[i] + i;
                if (!hasOdd || curOdd < minOdd) {
                    minOdd = curOdd;
                    hasOdd = true;
                }
            } else {
                if (hasOdd) {
                    long long gain = (2 * a[i] + i) - minOdd;
                    if (gain > bestGain) {
                        bestGain = gain;
                    }
                }
                long long curEven = 2 * a[i] - i;
                if (!hasEven || curEven > maxEven) {
                    maxEven = curEven;
                    hasEven = true;
                }
            }
        }

        cout << base + bestGain << "\n";
    }

    return 0;
}
