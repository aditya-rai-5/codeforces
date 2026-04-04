#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1000000007;

void gen_transition(int col, int cur_mask, int next_mask, int M, vector<int> &next_masks)
{
     if (col == M)
     {
          next_masks.push_back(next_mask);
          return;
     }

     if ((cur_mask & (1 << col)) != 0)
          gen_transition(col + 1, cur_mask, next_mask, M, next_masks);
     else
     {
          gen_transition(col + 1, cur_mask, next_mask | (1 << col), M, next_masks);
          if (col + 1 < M && (cur_mask & (1 << (col + 1))) == 0)
               gen_transition(col + 2, cur_mask, next_mask, M, next_masks);
     }
}

int main()
{

     ios_base::sync_with_stdio(false);
     cin.tie(NULL);

     int N, M;
     cin >> N >> M;

     if ((N * M) % 2 != 0)
     {
          cout << 0 << "\n";
          return 0;
     }

     if (N < M)
          swap(N, M);

     int num_masks = 1 << M;

     vector<vector<int>> adj(num_masks);
     for (int mask = 0; mask < num_masks; ++mask)
          gen_transition(0, mask, 0, M, adj[mask]);

     vector<long long> dp(num_masks, 0);
     dp[0] = 1;

     for (int row = 0; row < N; ++row)
     {
          vector<long long> next_dp(num_masks, 0);
          for (int mask = 0; mask < num_masks; ++mask)
          {
               if (dp[mask] > 0)
               {

                    for (int next_mask : adj[mask])
                    {
                         next_dp[next_mask] = (next_dp[next_mask] + dp[mask]) % MOD;
                    }
               }
          }
          dp = next_dp;
     }

     cout << dp[0] << "\n";

     return 0;
}