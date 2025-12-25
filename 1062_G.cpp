#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve()
{
    int n;
    cin >> n;
    vector<ll> a(n), c(n);
    for (ll &x : a)
        cin >> x;
    for (ll &x : c)
        cin >> x;

    vector<ll> dp(n);
    ll total, best = 0;
    total = accumulate(c.begin(), c.end(), 0LL);
    for (int i = 0; i < n; i++)
    {
        dp[i] = c[i];
        for (int j = 0; j < i; j++)
        {
            if (a[j] <= a[i])
            {
                dp[i] = max(dp[i], dp[j] + c[i]);
            }
        }
        best = max(best, dp[i]);
    }

    cout << total - best << endl;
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
