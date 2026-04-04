#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 100005;
vector<int> adj[MAXN];
ll cost[MAXN];
ll dp[MAXN][2];

void solve(int u, int p)
{
     dp[u][0] = 0;
     dp[u][1] = cost[u];

     for (int v : adj[u])
     {
          if (v == p)
               continue;

          solve(v, u);
          dp[u][0] += dp[v][1];
          dp[u][1] += min(dp[v][0], dp[v][1]);
     }
}

int main()
{
     ios_base::sync_with_stdio(false);
     cin.tie(NULL);

     int n;
     cin >> n;

     for (int i = 1; i <= n; i++)
          cin >> cost[i];

     for (int i = 0; i < n - 1; i++)
     {
          int u, v;
          cin >> u >> v;
          adj[u].push_back(v);
          adj[v].push_back(u);
     }
     if (n == 0)
     {
          cout << 0 << endl;
          return 0;
     }

     solve(1, -1);
     cout << min(dp[1][0], dp[1][1]) << endl;
     return 0;
}
