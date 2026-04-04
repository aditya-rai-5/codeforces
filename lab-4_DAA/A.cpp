#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

struct DSU
{
     vector<int> parent;
     DSU(int n)
     {
          parent.resize(n + 1);
          iota(parent.begin(), parent.end(), 0);
     }
     int find(int i)
     {
          return (parent[i] == i) ? i : (parent[i] = find(parent[i]));
     }

     void unite(int i, int j)
     {
          parent[find(i)] = find(j);
     }
};

struct Edge
{
     int u, v, w, id, mst_pos = -1;
};
vector<pair<int, int>> adj[100005];
int depth[100005], up[100005][20], up_id[100005];

void dfs(int u, int p, int d, int id)
{
     depth[u] = d;
     up[u][0] = p;
     up_id[u] = id;
     for (int i = 1; i < 20; i++)
          up[u][i] = up[up[u][i - 1]][i - 1];
     for (auto &edge : adj[u])
     {
          if (edge.first != p)
               dfs(edge.first, u, d + 1, edge.second);
     }
}

int get_lca(int u, int v)
{
     if (depth[u] < depth[v])
          swap(u, v);
     for (int i = 19; i >= 0; i--)
          if (depth[u] - (1 << i) >= depth[v])
               u = up[u][i];

     if (u == v)
          return u;
     for (int i = 19; i >= 0; i--)
          if (up[u][i] != up[v][i])
               u = up[u][i],
               v = up[v][i];
     return up[u][0];
}

int main()
{
     int n, m;
     cin >> n >> m;
     vector<Edge> edges(m);
     for (int i = 0; i < m; i++)
     {
          cin >> edges[i].u >> edges[i].v >> edges[i].w;
          edges[i].id = i + 1;
     }

     sort(edges.begin(), edges.end(), [](Edge a, Edge b)
          { return a.w < b.w; });
     DSU mst_dsu(n);
     vector<Edge> non_mst;
     vector<Edge> mst_edges;
     for (int i = 0; i < m; i++)
     {
          if (mst_dsu.find(edges[i].u) != mst_dsu.find(edges[i].v))
          {
               mst_dsu.unite(edges[i].u, edges[i].v);
               adj[edges[i].u].push_back({edges[i].v, edges[i].id});
               adj[edges[i].v].push_back({edges[i].u, edges[i].id});
               mst_edges.push_back(edges[i]);
          }
          else
          {
               non_mst.push_back(edges[i]);
          }
     }

     dfs(1, 1, 0, -1);

     vector<int> rep(m + 1, -1);
     DSU path_dsu(n + 1);
     sort(non_mst.begin(), non_mst.end(), [](Edge a, Edge b)
          { return a.w < b.w; });

     for (auto &e : non_mst)
     {
          int u = path_dsu.find(e.u);
          int v = path_dsu.find(e.v);
          int lca = get_lca(u, v);

          while (depth[u] > depth[lca])
          {
               rep[up_id[u]] = e.w;
               path_dsu.unite(u, up[u][0]);
               u = path_dsu.find(u);
          }
          while (depth[v] > depth[lca])
          {
               rep[up_id[v]] = e.w;
               path_dsu.unite(v, up[v][0]);
               v = path_dsu.find(v);
          }
     }

     sort(mst_edges.begin(), mst_edges.end(), [](Edge a, Edge b)
          { return a.id < b.id; });
     for (auto &e : mst_edges)
     {
          cout << e.id << " " << rep[e.id] << "\n";
     }

     return 0;
}