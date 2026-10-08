#include <bits/stdc++.h>
using namespace std;

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;
        vector<int> a(n + 2, 0);
        for (int i = 1; i <= n; i++)
            cin >> a[i];
        if(n%2==1){
            cout<<"NO\n";
            continue;
        }

        int mx = a[1], mn = a[2];
        for (int i = 3; i <= n; i += 2)
        {
            mx = min(mx, a[i]);
            mn = max(mn, a[i + 1]);
        }
        if (mn+1 >= mx)
        {
            cout << "NO\n";
            continue;
        }
        cout << "YES\n";
    }
    return 0;
}