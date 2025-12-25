#include <bits/stdc++.h>
using namespace std;

void solve()
{
    int n;
    cin >> n;
    vector<long long> a(n);
    bool odd = false, even = false;

    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        if (a[i] % 2)
            odd = true;
        else
            even = true;
    }

    if (odd && even)
    {
        sort(a.begin(), a.end());
    }

    for (auto &x : a)
        cout << x << " ";
    cout << "\n";
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--)
        solve();
}
