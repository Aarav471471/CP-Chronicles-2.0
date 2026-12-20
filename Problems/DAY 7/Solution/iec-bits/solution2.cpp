/*Approach:
since xor of odd and even equal ,so xor of total is 0
taking 2^29 and 2^30 as our last seond and third element,since our xor wouldn't reach there
and last element xor of all numbers to make overall xor zero 
Time Complexity: O(n).
Space Complexity: O(n)*/


#include <bits/stdc++.h>
using namespace std;

       
int main(){
    
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;

        int x=0;
        for(int i=1;i<=n-3;i++){
            cout<<i<<" ";
            x^=i;
        }

        int b1=1<<29;
        int b2=1<<30;
        int b3=x^b1^b2;

        cout<<b1<<" "<<b2<<" "<<b3<<endl;
    }
}



