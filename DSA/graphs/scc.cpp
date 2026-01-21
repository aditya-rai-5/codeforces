#include <bits/stdc++.h>
using namespace std;

void dfs1(int node, vector<vector<int>> &adj, vector<bool> &visit, stack<int> &st)
{
    visit[node] = true;
    for (int &x : adj[node])
        if (!visit[x])
            dfs1(x, adj, visit, st);
    st.push(node);
}

void dfs2(int node, vector<vector<int>> &rev, vector<bool> &visit, vector<int> &component)
{
    visit[node] = true;
    component.push_back(node);
    for (int &x : rev[node])
        if (!visit[x])
            dfs2(x, rev, visit, component);
}

void findSCCs(int n, vector<vector<int>> &adj)
{
    vector<bool> visit(n, false);
    stack<int> st;

    for (int i = 0; i < n; i++)
        if (!visit[i])
            dfs1(i, adj, visit, st);

    vector<vector<int>> rev(n);
    for (int i = 0; i < n; i++)
        for (int &x : adj[i])
            rev[x].push_back(i);

    fill(visit.begin(), visit.end(), false);
    cout << "Strongly Connected Components:\n";
    while (!st.empty())
    {
        int node = st.top();
        st.pop();

        if (!visit[node])
        {
            vector<int> component;
            dfs2(node, rev, visit, component);

            for (int v : component)
                cout << v << " ";
            cout << endl;
        }
    }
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

    findSCCs(n, adj);
    return 0;
}
