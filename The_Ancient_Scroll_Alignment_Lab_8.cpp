#include <bits/stdc++.h>
using namespace std;

string x, y;
vector<vector<int>> dp;

int dfs(int i, int j)
{
     if (i < 0 || j < 0)
          return 0;

     if (dp[i][j] != -1)
          return dp[i][j];

     if (x[i] == y[j])
          return dp[i][j] = 1 + dfs(i - 1, j - 1);
     return dp[i][j] = max(dfs(i - 1, j), dfs(i, j - 1));
}

void solve()
{
     cin >> x >> y;
     int n = x.length();
     int m = y.length();
     dp.assign(n, vector<int>(m, -1));

     if (n == 0 || m == 0)
          cout << 0 << endl;
     else
          cout << dfs(n - 1, m - 1) << endl;
}

int main()
{
     ios::sync_with_stdio(false);
     cin.tie(nullptr);
     solve();
     return 0;
}