#include <bits/stdc++.h>
using namespace std;

void primsMST(int n, vector<vector<pair<int, int>>> &adj)
{
    vector<int> key(n, INT_MAX);
    vector<bool> visit(n, false);
    vector<int> parent(n, -1);

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    key[0] = 0;
    pq.push({0, 0});

    while (!pq.empty())
    {
        int u = pq.top().second;
        pq.pop();

        if (visit[u])
            continue;
        visit[u] = true;

        for (auto &edge : adj[u])
        {
            int v = edge.first;
            int weight = edge.second;

            if (!visit[v] && weight < key[v])
            {
                parent[v] = u;
                key[v] = weight;
                pq.push({key[v], v});
            }
        }
    }

    int totalWeight = 0;
    cout << "Edges in MST:\n";
    for (int i = 1; i < n; i++)
    {
        cout << parent[i] << " - " << i << "  (weight = " << key[i] << ")\n";
        totalWeight += key[i];
    }

    cout << "Total weight of MST = " << totalWeight << endl;
}

int main()
{
    int n, e;
    cout << "Enter number of vertices and edges: ";
    cin >> n >> e;

    vector<vector<pair<int, int>>> adj(n);
    cout << "Enter edges (u v w):\n";
    for (int i = 0; i < e; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    primsMST(n, adj);
    return 0;
}

/*
| Algorithm                            | Time Complexity | Space Complexity |
| ------------------------------------ | --------------- | ---------------- |
| BFS                                  | O(V + E)        | O(V)             |
| DFS                                  | O(V + E)        | O(V)             |
| BFS Grid                             | O(NM)           | O(NM)            |
| DFS Grid                             | O(NM)           | O(NM)            |
| Cycle Detection (Directed BFS)       | O(V + E)        | O(V)             |
| Cycle Detection (Directed DFS)       | O(V + E)        | O(V)             |
| Cycle Detection (Undirected BFS/DFS) | O(V + E)        | O(V)             |
| Bipartite Check BFS/DFS              | O(V + E)        | O(V)             |
| Topo Sort BFS/DFS                    | O(V + E)        | O(V)             |
| Kosaraju SCC                         | O(V + E)        | O(V + E)         |
| Tarjan SCC                           | O(V + E)        | O(V)             |
| Dijkstra Heap                        | O(E log V)      | O(V + E)         |
| Dijkstra Set                         | O(E log V)      | O(V + E)         |
| Prim Heap                            | O(E log V)      | O(V + E)         |
| Kruskal                              | O(E log E)      | O(V)             |
*/