#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
    int t;
    cin >> t;

    while(t--)
    {
        int n;
        cin >> n;
        vector<int> a(n);

        for(int i = 0;i <n;i++)
        {
            cin>>a[i];
        }
        int ans = 0;

        for(int i = 0;i < n;i++)
        {
            for(int j = i+1;j <n;j++)
            {
                int value =a[i] ^ a[j];

                ans = max(ans,value);
            }
        }

        cout<<ans<< '\n';
    }
    return 0;
}
