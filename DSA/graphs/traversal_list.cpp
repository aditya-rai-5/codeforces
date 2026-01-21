#include <bits/stdc++.h>
using namespace std;

void bfs(vector<vector<int>> &adj, vector<int> &visit, int st)
{
    queue<int> q;
    q.push(st);
    visit[st] == true;
    while (!q.empty())
    {
        int node = q.front();
        q.pop();
        for (int &x : adj[node])
        {
            if (!visit[x])
            {
                q.push(x);
                visit[x] = true;
            }
        }
    }
}

void dfs(vector<vector<int>> &adj, vector<int> &visit, int st)
{
    visit[st] = true;
    for (int &x : adj[st])
    {
        if (!visit[x])
        {
            dfs(adj, visit, x);
        }
    }
}

void dfs_iterative(vector<vector<int>> &adj, int start)
{
    int n = adj.size();
    vector<bool> visit(n, false);
    stack<int> st;
    st.push(start);

    while (!st.empty())
    {
        int node = st.top();
        st.pop();

        if (!visit[node])
        {
            visit[node] = true;
        }

        for (int i = adj[node].size() - 1; i >= 0; i--)
        {
            int x = adj[node][i];
            if (!visit[x])
                st.push(x);
        }
    }
}