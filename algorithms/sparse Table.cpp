#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ld = long double;
using vi = vector<int>;
using vll = vector<ll>;
using vi2 = vector<vector<int>>;
using vll2 = vector<vector<ll>>;
using mapi = map<int, int>;
using mapil = map<ll, int>;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

int n;
vi2 sparseTable(vi &a)
{
     vi2 table(n + 1, vi(log2(n) + 1));

     for (int i = 0; i < n; i++)
          table[i][0] = a[i];

     // int k = 0;
     for (int i = 1; (1 << i) <= n; i++)
     {
          for (int j = 0; j + (1 << i) <= n; j++)
          {
               table[j][i] = min(table[j][i - 1], table[j + (1 << (i - 1))][i - 1]);
          }
     }
     return table;
}

void solve()
{
     cin >> n;
     vi a(n);
     for (int x : a)
          cin >> x;
     vi2 table=sparseTable(a);
     
}

int main()
{
}
