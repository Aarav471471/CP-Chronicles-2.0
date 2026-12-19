#include <bits/stdc++.h>
using namespace std;
/*I have simply used the bayes theoram
 and derived the formula for probability
 Time complexity : O(1)
 Space complexity : O(1)*/
int main() {
    int a,b,c,d;
    cin >> a >> b >> c >> d;
    double prob;
    double p1 = (double)a/b;
    double p2 = (double)c/d;
    prob = p1/(p1+p2-p1*p2);
    cout << fixed << setprecision(12) << prob << endl;
    return 0;
}