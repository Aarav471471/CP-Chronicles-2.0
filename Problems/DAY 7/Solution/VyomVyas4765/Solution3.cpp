#include <iostream>
#include <queue>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int t;
    cin >> t;

    for (int test = 0; test < t; test++) {
        int n, m;
        cin >> n >> m;

        priority_queue<int> pqA;
        priority_queue<int> pqB;

        for (int i = 0; i < n; i++) {
            int val;
            cin >> val;
            pqA.push(val);
        }

        for (int i = 0; i < m; i++) {
            int val;
            cin >> val;
            pqB.push(val);
        }

        bool possible = true;

        while (!pqB.empty()) {
            if (pqA.empty() || pqB.size() > pqA.size()) {
                possible = false;
                break;
            }

            int x = pqA.top();
            int y = pqB.top();

            if (y == x) {
                pqA.pop();
                pqB.pop();
            } else if (y < x) {
                possible = false;
                break;
            } else {
                pqB.pop();
                if (y == 1) {
                    possible = false;
                    break;
                }
                int half1 = y / 2;
                int half2 = y - half1;
                pqB.push(half1);
                pqB.push(half2);
            }
        }

        if (!pqA.empty()) {
            possible = false;
        }

        if (possible) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }

    return 0;
}
