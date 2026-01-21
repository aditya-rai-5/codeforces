#include <bits/stdc++.h>
using namespace std;

bool hasCycleDirectedBFS(int n, vector<vector<int>> &adj)
{
    vector<int> indegree(n, 0);

    for (int i = 0; i < n; i++)
    {
        for (int &x : adj[i])
        {
            indegree[x]++;
        }
    }

    queue<int> q;
    for (int i = 0; i < n; i++)
    {
        if (indegree[i] == 0)
            q.push(i);
    }

    int cnt = 0;

    while (!q.empty())
    {
        int node = q.front();
        q.pop();
        cnt++;

        for (int &x : adj[node])
        {
            indegree[x]--;
            if (indegree[x] == 0)
                q.push(x);
        }
    }
    return (cnt != n);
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

    if (hasCycleDirectedBFS(n, adj))
        cout << "Cycle detected in directed graph.\n";
    else
        cout << "No cycle in directed graph.\n";

    return 0;
}
