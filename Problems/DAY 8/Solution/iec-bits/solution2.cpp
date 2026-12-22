/*
I thought if Alice want to win ,he would remove stone from a pile and leave only 1
and then will give same pile to Bob only ,so bob have only one option 
and for the last pile ,alice will remove all stones
but if there is 1 stone before only in the pile odd no. of times,then bob wins
also if every pile contains 1 stone then if no. of pile is odd then alice win 
otherwise bob

Time Complexity: O(n) 
Space Complexity: O(1)*/
#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        int p=0;
        for(int i=0;i<n;i++){
            long long int x;
            cin>>x;
            if(x==1)p++;
        }
        if(p==n){
        if(n%2==1){
            cout<<"Alice\n";
        }
        else {
            cout<<"Bob\n";
        }}
        else{
            if(p%2==0){
            cout<<"Alice\n";
        }
        else {
            cout<<"Bob\n";
        }
        }
        }
    }