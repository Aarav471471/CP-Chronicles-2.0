//approach: find the maximum survival time by moving away from Doran towards a grid boundary.
//time complexity: o(1)per test case
//space complexity:o(1)
 
#include <bits/stdc++.h>
using namespace std;
 
int main() {
    int t;
    cin>>t;
    while(t--){
        int n,rk,ck,rd,cd;
        cin>>n>>rk>>ck>>rd>>cd;
        int ans=0;
        if (rk<rd)
            ans=max(ans,rd);
        if (rk>rd)
            ans = max(ans,n-rd);
        if (ck<cd)
            ans = max(ans,cd);
        if (ck>cd)
            ans = max(ans,n-cd);
        cout<<ans<<endl;
    }
}