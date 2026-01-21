#include <bits/stdc++.h>
using namespace std;

void bfs(vector<vector<int>> &grid, vector<vector<bool>> &visit, int row, int col)
{
    int n = grid.size();
    int m = grid[0].size();
    visit[row][col] = true;
    queue<pair<int, int>> q;
    q.push({row, col});

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    while (!q.empty())
    {
        int r = q.front().first;
        int c = q.front().second;
        q.pop();
        for (int i = 0; i < 4; i++)
        {
            int nrow = r + dr[i];
            int ncol = c + dr[i];
            if (nrow >= 0 && nrow < n && ncol >= 0 && ncol < m &&
                !visit[nrow][ncol] && grid[nrow][ncol] == 1)
            {
                q.push({nrow, ncol});
                visit[nrow][ncol] = true;
            }
        }
    }
}

void dfs(vector<vector<int>> &grid, vector<vector<bool>> &visit, int row, int col)
{
    int n = grid.size();
    int m = grid[0].size();

    visit[row][col] = true;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    for (int i = 0; i < 4; i++)
    {
        int nrow = row + dr[i];
        int ncol = col + dr[i];
        if (nrow >= 0 && nrow < n && ncol >= 0 && ncol < m &&
            !visit[nrow][ncol] && grid[nrow][ncol] == 1)
        {
            dfs(grid, visit, nrow, ncol);
        }
    }
}

void dfs_iterative(vector<vector<int>> &grid, vector<vector<bool>> &visit, int row, int col)
{
    int n = grid.size();
    int m = grid[0].size();

    stack<pair<int, int>> st;
    st.push({row, col});
    visit[row][col] = true;

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    while (!st.empty())
    {
        auto [r, c] = st.top();
        st.pop();

        for (int i = 0; i < 4; i++)
        {
            int nrow = r + dr[i];
            int ncol = c + dc[i];

            if (nrow >= 0 && nrow < n &&
                ncol >= 0 && ncol < m &&
                !visit[nrow][ncol] &&
                grid[nrow][ncol] == 1)
            {
                visit[nrow][ncol] = true;
                st.push({nrow, ncol});
            }
        }
    }
}