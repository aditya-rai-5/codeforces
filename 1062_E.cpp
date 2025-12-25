#include <bits/stdc++.h>
using namespace std;

void solve()
{
    int n, k, x;
    cin >> n >> k >> x;
    vector<int> a(n);
    int mx = 0;
    int mn = INT_MAX;
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        mx = max(mx, a[i]);
        mn = min(mn, a[i]);
    }

    sort(a.begin(), a.end());
    vector<int> b;
    int md = 0;
    for (int i = 1; i < n; i++)
    {
        b.push_back(a[i] - a[i - 1]);
        md = max(md, a[i] - a[i - 1]);
    }
    vector<int> ans;
    while (md < mn)
    {
        ans.push_back(mn);
        mn--;
    }
    while (md < x - mx)
    {
        ans.push_back(mx);
        mx++;
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--)
    {
        solve();
    }
}