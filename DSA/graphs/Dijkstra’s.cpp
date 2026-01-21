#include <bits/stdc++.h>
using namespace std;

void dijkstra(int n, vector<vector<pair<int, int>>> &adj, int src)
{
    vector<int> dist(n, INT_MAX);
    dist[src] = 0;

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, src});

    while (!pq.empty())
    {
        int d = pq.top().first;
        int node = pq.top().second;
        pq.pop();

        if (d > dist[node])
            continue;

        for (auto &edge : adj[node])
        {
            int next = edge.first;
            int weight = edge.second;

            if (dist[node] + weight < dist[next])
            {
                dist[next] = dist[node] + weight;
                pq.push({dist[next], next});
            }
        }
    }

    cout << "Shortest distances from source " << src << ":\n";
    for (int i = 0; i < n; i++)
    {
        if (dist[i] == INT_MAX)
            cout << i << " -> INF\n";
        else
            cout << i << " -> " << dist[i] << "\n";
    }
}

vector<int> dijkstra_set(int n, vector<vector<pair<int, int>>> &adj, int src)
{
    vector<int> dist(n, INT_MAX);
    set<pair<int, int>> st;

    dist[src] = 0;
    st.insert({0, src});

    while (!st.empty())
    {
        auto it = *st.begin();
        st.erase(st.begin());

        int node = it.second;
        int nodeDist = it.first;

        for (auto &edge : adj[node])
        {
            int v = edge.first;
            int wt = edge.second;

            if (nodeDist + wt < dist[v])
            {

                if (dist[v] != INT_MAX)
                {
                    st.erase(st.find({dist[v], v}));
                }

                dist[v] = nodeDist + wt;
                st.insert({dist[v], v});
            }
        }
    }

    return dist;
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
        adj[v].push_back({u, w}); // remove if directed
    }

    int src;
    cout << "Enter source vertex: ";
    cin >> src;

    dijkstra(n, adj, src);
    return 0;
}
