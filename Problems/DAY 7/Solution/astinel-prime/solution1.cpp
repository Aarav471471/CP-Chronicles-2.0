//my_template
#include<bits/stdc++.h>

using namespace std;

//my datatypes
typedef long long ll;
typedef vector<int> vi;
typedef vector<vi> vii;
typedef vector<ll> vl;
typedef vector<vl> vll;

#define pb push_back
#define all(x) begin(x), end(x)
#define endl "\n"

//shortform for loops
#define for0(i, n) for (int i = 0; i < (int)(n); ++i) // 0 based indexing
#define for1(i, n) for (int i = 1; i <= (int)(n); ++i) // 1 based indexing
#define forc(i, l, r) for (int i = (int)(l); i <= (int)(r); ++i) // closed interver from l to r r inclusive
#define forr0(i, n) for (int i = (int)(n) - 1; i >= 0; --i) // reverse 0 based.
#define forr1(i, n) for (int i = (int)(n); i >= 1; --i) // reverse 1 based
/*
Hello There, This is Astinel...
So I had already done this problem once using the same code 
will explain the soln
to find the max possible value of final element we'll start with maxi=0
then take xors of every pair of elements and compare it with maxi
maxi will be updated with the greater value and it'll be the final answer.
Time complexity : O(n*n)
*/



void solve() {
    int n;
    cin>>n;
    vl a;
    

    for0(i,n){
        ll x;
        cin>>x;
        a.pb(x);
    }
    ll maxi=0;
    for0(i,n-1){
        for(int j=1;j<n;j++){
            maxi=max(maxi,(a[i]^a[j]));
        }
    }
    cout<<maxi<<endl;
    
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(0);
    int t;
    cin>>t;
    while(t--) {
        solve();
    }
}