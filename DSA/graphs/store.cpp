#include <bits/stdc++.h>
using namespace std;

int main()
{
    int vertices, edges;
    // cout << "Enter number of vertices: ";
    cin >> vertices;
    // cout << "Enter number of edges: ";
    cin >> edges;

    vector<vector<int>> adjMatrix(vertices, vector<int>(vertices, 0));
    vector<vector<int>> adjList(vertices);

    // cout << "Enter edges (u v):\n";
    for (int i = 0; i < edges; i++)
    {
        int u, v;
        cin >> u >> v;
        adjMatrix[u][v] = 1;
        adjMatrix[v][u] = 1;
        adjList[u].push_back(v);
        adjList[v].push_back(u);
    }

    cout << "\nAdjacency Matrix:\n";
    for (int i = 0; i < vertices; i++)
    {
        for (int j = 0; j < vertices; j++)
        {
            cout << adjMatrix[i][j] << " ";
        }
        cout << endl;
    }

    cout << "\nAdjacency List:\n";
    for (int i = 0; i < vertices; i++)
    {
        cout << i << " -> ";
        for (int v : adjList[i])
        {
            cout << v << " ";
        }
        cout << endl;
    }

    return 0;
}
