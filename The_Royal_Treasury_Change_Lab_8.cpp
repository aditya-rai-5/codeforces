#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve()
{
     int n, s;
     cin >> n >> s;
     vector<int> coins(n);
     for (int &p : coins)
          cin >> p;

     vector<int> dp(s + 1, 1e8);
     dp[0] = 0;
     for (int i = 1; i <= s; i++)
          for (int c = 0; c < n; c++)
               if (i >= coins[c])
                    dp[i] = min(dp[i], dp[i - coins[c]] + 1);

     if (dp[s] >= 1e8)
          cout << -1 << endl;
     else
          cout << dp[s] << endl;
}
int main()
{
     ios::sync_with_stdio(false);
     cin.tie(nullptr);
     solve();
     return 0;
}