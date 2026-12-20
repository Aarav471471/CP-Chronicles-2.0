//my_template
#pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt") // Uncomment for extra vectorization on modern judges

#include<bits/stdc++.h>

using namespace std;

//my datatypes
#define ll long long
#define vi vector<int>
#define vii vector<vi>
#define vl vector<ll>
#define vll vector<vl>

#define pb push_back
#define all(x) begin(x), end(x)
#define rev(x) reverse(all(x))
#define endl "\n"

#define vin(a)                        \
 for (int i = 0; i < (a).size(); i++) \
        cin >> a[i];
#define vout(a)                     \
 for (int i = 0; i < a.size(); i++) \
        cout << a[i] << ' ';              \
 cout << endl;
#define r(x)         \
 {                   \
        cout << x << endl; \
        return;            \
 }
#define pyes {cout << "YES" << endl; return;}
#define pno {cout << "NO" << endl; return;}

//shortcut for maths
#define gcd(a,b) __gcd((long long)(a),(long long)(b))
#define lcm(a,b) ((long long)(a) / gcd((a),(b)) * (long long)(b))
long long fastExpo(long long x, long long y, long long m) {
    long long res = 1; x %= m;
    while (y > 0) { if (y & 1) res = res*x%m; y >>= 1; x = x*x%m; }
    return res;
}

//shortform for loops
#define for0(i, n) for (ll i = 0; i < (ll)(n); ++i) // 0 based indexing
#define for1(i, n) for (ll i = 1; i <= (ll)(n); ++i) // 1 based indexing
#define forc(i, l, r) for (ll i = (ll)(l); i <= (ll)(r); ++i) // closed interver from l to r r inclusive
#define forr0(i, n) for (ll i = (ll)(n) - 1; i >= 0; --i) // reverse 0 based.
#define forr1(i, n) for (ll i = (ll)(n); i >= 1; --i) // reverse 1 based

//constants
const long long MOD = 1e9 + 7;
const long long MOD1 = 998244353;
const long long INF = 2e18;

// ╔══════════════════════════════════════════════════════════╗
// ║                    DISJOINT SET UNION                    ║
// ╚══════════════════════════════════════════════════════════╝
struct DSU {
    vector<int> parent, sz;
    int comps;
    DSU(int n) {
        parent.resize(n);
        sz.assign(n, 1);
        comps = n;
        iota(all(parent), 0);
    }
    int find(int v) {
        if (v == parent[v]) return v;
        return parent[v] = find(parent[v]); // Path compression
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a != b) {
            if (sz[a] < sz[b]) swap(a, b); // Union by size
            parent[b] = a;
            sz[a] += sz[b];
            comps--;
            return true;
        }
        return false;
    }
    bool same(int a, int b) { return find(a) == find(b); }
    int size(int v) { return sz[find(v)]; }
};

// ╔══════════════════════════════════════════════════════════╗
// ║                 SPF SIEVE (MATH/PRIMES)                  ║
// ╚══════════════════════════════════════════════════════════╝
struct Sieve {
    vector<int> spf;
    Sieve(int n) : spf(n + 1) {
        iota(all(spf), 0);
        for (int i = 2; i * i <= n; i++) {
            if (spf[i] == i) {
                for (int j = i * i; j <= n; j += i)
                    if (spf[j] == j) spf[j] = i;
            }
        }
    }
    vector<int> getFactors(int n) {
        vector<int> factors;
        while (n > 1) {
            factors.pb(spf[n]);
            n /= spf[n];
        }
        return factors;
    }
};

/*
Hello There, This is Astinel...
My approach is to do dfs and find no of roots of every vertex and then the required answer
will be product of the no of leaves of the given two vertices.
Time Complexity: O(n+q);
*/
ll dfs(ll root,vll &a, vl &leaf, vl &vis){
    if(vis[root]==1){
        return 0; 
    }
    vis[root]=1;
    ll ans=0;
    for0(i,a[root].size()){
       
        ans+=dfs(a[root][i],a,leaf,vis);

    
    }
    if(ans==0){
        leaf[root]=1;
        return 1;
    }
    else leaf[root]+=ans;
    return ans;

}

void solve() {
    ll n;
    cin>>n;
    vll a(n+1);
    for0(i,n-1){
        ll x,y;
        cin>>x>>y;
        a[x].pb(y);
        a[y].pb(x);
    }
    vl leaf(n+1),vis(n+1,0);
    
    dfs(1,a,leaf,vis);
    
    ll q;
    cin>>q;
    for0(i,q){
        ll x,y;
        cin>>x>>y;
        cout<<leaf[x]*leaf[y]<<endl;
    }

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