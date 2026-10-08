#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1, vector<int>{});
    vector<int> ind(n + 1, 0);
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        ind[v]++;
    }

    queue<int> q;
    vector<int> topo_sort;
    for (int i = 1; i <= n; i++)
        if (ind[i] == 0)
            q.push(i);
    while (!q.empty())
    {
        auto node = q.front();
        q.pop();
        topo_sort.push_back(node);
        for (int x : adj[node])
        {
            if (--ind[x] == 0)
                q.push(x);
        }
    }
    if (topo_sort.size() != n){
        cout<<"grpah contains a cycle\n";
        return 0;
    }

    for (int i = 0; i < (int)topo_sort.size(); i++)
        cout << topo_sort[i] << ' ';
    cout << '\n';
    return 0;
}