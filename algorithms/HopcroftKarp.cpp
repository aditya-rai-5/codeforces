#include <bits/stdc++.h>
using namespace std;

struct HopcroftKarp
{
     int n, m;
     vector<vector<int>> adj;
     vector<int> dist, matchL, matchR;

     HopcroftKarp(int n, int m) : n(n), m(m)
     {
          adj.assign(n, {});
          matchL.assign(n, -1);
          matchR.assign(m, -1);
          dist.resize(n);
     }

     void addEdge(int u, int v)
     {
          adj[u].push_back(v);
     }

     bool bfs()
     {
          queue<int> q;
          for (int i = 0; i < n; i++)
          {
               if (matchL[i] == -1)
               {
                    dist[i] = 0;
                    q.push(i);
               }
               else
               {
                    dist[i] = -1;
               }
          }

          bool reachable = false;
          while (!q.empty())
          {
               int u = q.front();
               q.pop();
               for (int v : adj[u])
               {
                    int w = matchR[v];
                    if (w != -1 && dist[w] == -1)
                    {
                         dist[w] = dist[u] + 1;
                         q.push(w);
                    }
                    if (w == -1)
                         reachable = true;
               }
          }
          return reachable;
     }

     bool dfs(int u)
     {
          for (int v : adj[u])
          {
               int w = matchR[v];
               if (w == -1 || (w != -1 && dist[w] == dist[u] + 1 && dfs(w)))
               {
                    matchL[u] = v;
                    matchR[v] = u;
                    return true;
               }
          }
          dist[u] = -1;
          return false;
     }

     bool maxMatching()
     {
          int matching = 0;
          while (bfs())
          {
               for (int i = 0; i < n; i++)
                    if (matchL[i] == -1 && dfs(i))
                         matching++;
          }
          return matching == n;
     }
};

bool checkRows(vector<vector<int>> A, vector<vector<int>> B)
{
     int n = A.size(), m = A[0].size();

     for (int i = 0; i < n; i++)
     {
          sort(A[i].begin(), A[i].end());
          sort(B[i].begin(), B[i].end());
     }

     HopcroftKarp hk(n, n);
     for (int i = 0; i < n; i++)
          for (int j = 0; j < n; j++)
               if (A[i] == B[j])
                    hk.addEdge(i, j);

     return hk.maxMatching();
}

vector<vector<int>> transpose(const vector<vector<int>> &A)
{
     int n = A.size(), m = A[0].size();
     vector<vector<int>> T(m, vector<int>(n));
     for (int i = 0; i < n; i++)
          for (int j = 0; j < m; j++)
               T[j][i] = A[i][j];
     return T;
}

int main()
{
     ios::sync_with_stdio(false);
     cin.tie(nullptr);

     int n, m;
     cin >> n >> m;

     vector<vector<int>> A(n, vector<int>(m));
     vector<vector<int>> B(n, vector<int>(m));

     for (auto &r : A)
          for (int &x : r)
               cin >> x;
     for (auto &r : B)
          for (int &x : r)
               cin >> x;

     if (!checkRows(A, B))
     {
          cout << "NO\n";
          return 0;
     }

     A = transpose(A);
     B = transpose(B);

     if (!checkRows(A, B))
     {
          cout << "NO\n";
          return 0;
     }

     cout << "YES\n";
}
