/*
let the xor of even indices be A and the xor of odd indices be B
so according to the question A=B
so A^B = 0 = xor of whole array
also vice versa if the xor xor of entire array is =0, 
then a^b=0
so,  a^b^b=0^b
so,  a=b

so, it follows that we only need to somehow make the xor of entire array=0
we can think the array consisting having 1,2,3,....,n-1 and the xor of last element 
to be equal to the xor of the starting n-1 elements. let x be the xor of starting elements
but in this case x can match with the starting elements

so , we think of forming a sequence which would have its last elemtent as largest
we can think of 1,2,3,...,n-3, 2^24,2^25,x^2^24^2^25,
since 2^24 xor 2^25 will always be the greatest, this seqence satisfies
Time complexity: O(n)
*/
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int t; cin >> t;
    while(t--){
        int n; cin >> n;
        int x=0;
        for(int i=1; i<=n-3; i++){
            cout<<i<<" ";
            x=x^i;
        }
        int a=(1<<24); int b=(1<<25);
        int r=x^a^b;
        cout<<(a)<<" "<<b<<" "<<r<<"\n";
    }
    return 0;
}  