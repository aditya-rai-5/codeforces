#include <bits/stdc++.h>
using namespace std;

bool solve(vector<vector<int>> &g, vector<int> &color, int st, int col)
{
    color[st] = col;
    for (int x : g[st])
    {
        if (color[x] == -1)
        {
            if (solve(g, color, x, !col) == false)
                return false;
        }
        else if (color[x] == col)
        {
            return false;
        }
    }
    return true;
}

bool isbipartite(vector<vector<int>> &g)
{
    int n = g.size();
    vector<int> color(n, -1);
    for (int i = 0; i < n; i++)
    {
        if (color[i] == -1)
        {
            if (!solve(g, color, i, 0))
                return false;
        }
    }
    return true;
}

int main(){
    int n;
    cin>>n;
    vector<vector<int>> g(n);
    for(int i=0;i<n;i++){
        int u,v;
        cin>>u>>v;
        g[v].push_back(u);
        g[u].push_back(v);
    }
    if(isbipartite(g)){
        cout<<"Graph is Bipartite\n";
    }
    else{
        cout<<"Graph is not Bipartite\n";
    }

    return 0;
}