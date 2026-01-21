#include <bits/stdc++.h>
using namespace std;

vector<int> topoSortKahn(int n, vector<vector<int>> &adj)
{
    vector<int> indegree(n, 0);

    for (int u = 0; u < n; u++)
        for (int v : adj[u])
            indegree[v]++;

    queue<int> q;
    for (int i = 0; i < n; i++)
        if (indegree[i] == 0)
            q.push(i);

    vector<int> topo;
    while (!q.empty())
    {
        int node = q.front();
        q.pop();
        topo.push_back(node);

        for (int v : adj[node])
        {
            indegree[v]--;
            if (indegree[v] == 0)
                q.push(v);
        }
    }

    if (topo.size() != n)
        cout << "Graph is not a DAG (contains a cycle)\n";

    return topo;
}

int main()
{
    int n, e;
    cout << "Enter number of vertices and edges: ";
    cin >> n >> e;

    vector<vector<int>> adj(n);
    cout << "Enter directed edges (u v):\n";
    for (int i = 0; i < e; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
    }

    vector<int> topo = topoSortKahn(n, adj);

    cout << "Topological Order: ";
    for (int v : topo)
        cout << v << " ";
    cout << endl;

    return 0;
}
