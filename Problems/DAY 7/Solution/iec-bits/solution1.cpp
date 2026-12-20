/*Approach:
A simple brute force approach
whatver number we removing, every other numbers has to do xor operation with it
so again if any number removed,then the previous number automatically cancel out each other
and hence in 2 steps every number got cancelled out
so in last only two will remain
so i found max xor of any two number
Time Complexity: O(n).
Space Complexity: O(n)*/

#include <bits/stdc++.h>
using namespace std;

int main() {
 int t;
cin >>t;
while(t--) {
       
    int n;
    cin>>n;
    vector<int>a(n);
    for(int i=0;i<n;i++){
    cin>>a[i];
    }
    int ma=-1;
    for(int i=0;i<n;i++){
        for(int j=i+1;j<n;j++){
            ma=max(ma,a[i]^a[j]);
        }
    }
    cout<<ma<<endl;
}
}

