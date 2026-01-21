#include <bits/stdc++.h>
using namespace std;

bool bfsUndirected(int start, vector<vector<int>> &adj, vector<bool> &visit)
{
    queue<pair<int, int>> q;
    q.push({start, -1});
    visit[start] = true;

    while (!q.empty())
    {
        auto [node, parent] = q.front();
        q.pop();

        for (int &x : adj[node])
        {
            if (!visit[x])
            {
                visit[x] = true;
                q.push({x, node});
            }
            else if (x != parent)
            {
                return true;
            }
        }
    }
    return false;
}

bool hasCycleUndirectedBFS(int n, vector<vector<int>> &adj)
{
    vector<bool> visit(n, false);

    for (int i = 0; i < n; i++)
    {
        if (!visit[i])
        {
            if (bfsUndirected(i, adj, visit))
                return true;
        }
    }
    return false;
}

int main()
{
    int n, e;
    cout << "Enter number of vertices and edges: ";
    cin >> n >> e;

    vector<vector<int>> adj(n);
    cout << "Enter edges (u v):\n";
    for (int i = 0; i < e; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u); // undirected
    }

    if (hasCycleUndirectedBFS(n, adj))
        cout << "Cycle detected in undirected graph.\n";
    else
        cout << "No cycle in undirected graph.\n";

    return 0;
}
