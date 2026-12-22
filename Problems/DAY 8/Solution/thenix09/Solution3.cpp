
//approach: first count the piles containing exactly one stone
//then if all piles have one stone then the winner depends on n
//otherwise the winner depends on the parity of the count
//time complexity:O(n)
//space complexity:O(1)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        int cnt=0;
        for(int i=0;i<n;i++){
            int a;
            cin>>a;
            if(a==1){
                cnt++;
            }
        }
        if(cnt==n){
            if(n%2==1){
                cout<<"Alice\n";
            }
            else{
                cout<<"Bob\n";
            }
        }
        else{
            if(cnt%2==0){
                cout<<"Alice\n";
            }
            else{
                cout<<"Bob\n";
            }
        }
    }
}