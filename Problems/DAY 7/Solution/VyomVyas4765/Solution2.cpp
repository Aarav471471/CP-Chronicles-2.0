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

        int xorSum = 0;
        for (int i = 1; i <= n - 3; i++) {
            cout << i << " ";
            xorSum = xorSum ^ i;
        }

        int big1 = (1 << 29);
        int big2 = (1 << 30);
        int last = xorSum ^ big1 ^ big2;

        cout << big1 << " " << big2 << " " << last << "\n";
    }

    return 0;
}
