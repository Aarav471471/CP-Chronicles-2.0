#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> children;
vector<int> a;
vector<int> minVal;
vector<int> maxVal;
vector<int> subSize;
bool possible;

void dfs(int u) {
    if (children[u].size() == 0) {
        minVal[u] = a[u];
        maxVal[u] = a[u];
        subSize[u] = 1;
        return;
    }

    subSize[u] = 0;
    for (int i = 0; i < children[u].size(); i++) {
        int child = children[u][i];
        dfs(child);

        if (i == 0) {
            minVal[u] = minVal[child];
            maxVal[u] = maxVal[child];
        } else {
            if (minVal[child] < minVal[u]) {
                minVal[u] = minVal[child];
            }
            if (maxVal[child] > maxVal[u]) {
                maxVal[u] = maxVal[child];
            }
        }
        subSize[u] = subSize[u] + subSize[child];
    }

    if (maxVal[u] - minVal[u] + 1 != subSize[u]) {
        possible = false;
    }

    int drops = 0;
    int k = children[u].size();
    for (int i = 0; i < k - 1; i++) {
        int cur = children[u][i];
        int nxt = children[u][i + 1];
        if (minVal[cur] > minVal[nxt]) {
            drops++;
        }
    }

    if (drops > 1) {
        possible = false;
    }
    if (drops == 1 && minVal[children[u][k - 1]] > minVal[children[u][0]]) {
        possible = false;
    }
}

int main() {
    int t;
    cin >> t;

    for (int test = 0; test < t; test++) {
        int n;
        cin >> n;

        children.clear();
        children.resize(n + 1);
        a.resize(n + 1);
        minVal.resize(n + 1);
        maxVal.resize(n + 1);
        subSize.resize(n + 1);

        for (int i = 2; i <= n; i++) {
            int p;
            cin >> p;
            children[p].push_back(i);
        }

        for (int i = 1; i <= n; i++) {
            cin >> a[i];
        }

        possible = true;
        dfs(1);

        if (possible) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }

    return 0;
}