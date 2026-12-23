#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int t;
    cin >> t;

    for (int test = 0; test < t; test++) {
        int n;
        cin >> n;

        int ones = 0;
        int bigger = 0;

        for (int i = 0; i < n; i++) {
            int x;
            cin >> x;
            if (x == 1) {
                ones++;
            } else {
                bigger++;
            }
        }

        bool aliceWins = false;
        if (bigger > 0) {
            if (ones % 2 == 0) {
                aliceWins = true;
            }
        } else {
            if (ones % 2 == 1) {
                aliceWins = true;
            }
        }

        if (aliceWins) {
            cout << "Alice\n";
        } else {
            cout << "Bob\n";
        }
    }

    return 0;
}
