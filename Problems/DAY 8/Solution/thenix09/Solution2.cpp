//approach:calculate the alternating sum and find
//the maximum possible gain from a single swap
//time complexity:o(n)
//space complexity:o(1)
#include <bits/stdc++.h>
using namespace std;
 
int main() {
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        long long sum=0, ans =0;
        long long x= LLONG_MIN,y =LLONG_MIN;
        for (int i=0;i<n;i++){
            long long a;
            cin>>a;
            if(i%2==0){
                sum+=a;
                if(y!=LLONG_MIN){
                    ans=max(ans,y+i-2*a);
                }
                x =max(x,-2 *a-i);
            }
            else{
                sum-=a;
                if(x!=LLONG_MIN){
                    ans = max(ans,x+i+2*a);
                }
                y=max(y,2*a-i);
            }
        }
        ans= max(ans,2LL*((n-1)/2));
 
        cout<<sum+ans<<endl;
    }
}