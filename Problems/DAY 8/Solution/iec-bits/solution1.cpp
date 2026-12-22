/*
We compare Krug's and Doran's positions in both row and column directions. 
Since Doran can move diagonally while Krug cannot, 
the maximum survival time depends on how far Doran is from the boundary in the direction Krug needs to escape. 
We calculate this for both coordinates and take the maximum.

Time Complexity: O(1) 
Space Complexity: O(1)*/
#include <bits/stdc++.h>
using namespace std;

int main(){
    int t;
    cin>>t;
    while(t--){
        int n,rK,cK,rD,cD;
        cin>>n>>rK>>cK>>rD>>cD;
        int ans=-1;
        if(rD>rK)ans=max(ans,rD);
        else if(rD<rK)ans=max(ans,n-rD);
        if(cD>cK)ans=max(ans,cD);
        else if(cD<cK)ans=max(ans,n-cD);
        cout<<ans<<endl;
    }
}