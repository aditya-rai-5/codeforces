#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve()
{
     int n;
     cin >> n;
     vector<int> costs(n + 2, 0);
     for (int i = 0; i < n; i++)
          cin >> costs[i];

     vector<int> dp(n + 3);
     dp[0] = 0;
     dp[1] = costs[0];
     for (int i = 2; i < n + 3; i++)
          dp[i] = costs[i - 1] + min(dp[i - 1], dp[i - 2]);
     cout << min(dp[n + 1], dp[n + 2]);
}
int main()
{
     ios::sync_with_stdio(false);
     cin.tie(nullptr);
     solve();
     return 0;
}