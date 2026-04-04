#include <bits/stdc++.h>
using namespace std;

/* =============================================== */
/*                  आदित्य राय                        */
/*                कर्मण्येवाधिकारस्ते                       */
/* =============================================== */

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

#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define endl '\n'

void fast_io()
{
     ios::sync_with_stdio(false);
     cin.tie(nullptr);
     cout.tie(nullptr);
}

#ifdef LOCAL
template <typename T>
void _print(T x) { cerr << x; }
template <typename T, typename V>
void _print(pair<T, V> p) { cerr << '{' << p.fi << ',' << p.se << '}'; }
template <typename T>
void _print(vector<T> v)
{
     cerr << '[';
     for (auto &x : v)
     {
          _print(x);
          cerr << ' ';
     }
     cerr << ']';
}
#define debug(x)          \
     cerr << #x << " = "; \
     _print(x);           \
     cerr << endl;
#else
#define debug(x)
#endif

const int INF = 1e9;
const ll LINF = 4e18;
const int MOD = 1000000007;

template <typename T>
T gcd(T a, T b) { return b == 0 ? a : gcd(b, a % b); }
template <typename T>
T lcm(T a, T b) { return a / gcd(a, b) * b; }

ll mod_add(ll a, ll b, ll m = MOD) { return (a % m + b % m + m) % m; }
ll mod_sub(ll a, ll b, ll m = MOD) { return (a % m - b % m + m) % m; }
ll mod_mul(ll a, ll b, ll m = MOD) { return (a % m * b % m) % m; }
ll mod_pow(ll a, ll b, ll m = MOD)
{
     ll res = 1;
     a %= m;
     while (b)
     {
          if (b & 1)
               res = mod_mul(res, a, m);
          a = mod_mul(a, a, m);
          b >>= 1;
     }
     return res;
}
ll mod_inv(ll a, ll m = MOD) { return mod_pow(a, m - 2, m); }

struct Comb
{
     vector<ll> fact, inv_fact;
     Comb(int n)
     {
          fact.resize(n + 1, 1);
          inv_fact.resize(n + 1, 1);
          for (int i = 2; i <= n; ++i)
               fact[i] = mod_mul(fact[i - 1], i);
          inv_fact[n] = mod_inv(fact[n]);
          for (int i = n; i >= 1; --i)
               inv_fact[i - 1] = mod_mul(inv_fact[i], i);
     }
     ll nCr(int n, int r)
     {
          if (r < 0 || r > n)
               return 0;
          return mod_mul(fact[n], mod_mul(inv_fact[r], inv_fact[n - r]));
     }
};

#define YES cout << "YES\n"
#define NO cout << "NO\n"

template <typename T>
void read(vector<T> &v)
{
     for (auto &x : v)
          cin >> x;
}
template <typename T>
void print(const vector<T> &v)
{
     for (auto &x : v)
          cout << x << ' ';
     cout << endl;
}

int n, m;
vi2 a;
vi2 com_id;
map<int, int> siz;
vector<vector<bool>> vis;

void bfs(int r, int c, int k)
{
     queue<pii> q;
     int dr[] = {0, 0, -1, 1};
     int dc[] = {-1, 1, 0, 0};

     int count = 0;
     q.push({r, c});
     vis[r][c] = true;

     while (!q.empty())
     {
          auto [row, col] = q.front();
          q.pop();

          count++;
          com_id[row][col] = k;

          for (int i = 0; i < 4; i++)
          {
               int nrow = row + dr[i];
               int ncol = col + dc[i];

               if (nrow >= 0 && nrow < n && ncol >= 0 && ncol < m)
               {
                    if (!vis[nrow][ncol] && a[nrow][ncol] == 1)
                    {
                         vis[nrow][ncol] = true;
                         q.push({nrow, ncol});
                    }
               }
          }
     }
     siz[k] = count;
}

void solve()
{
     cin >> n >> m;
     a.assign(n, vi(m));
     vis.assign(n, vector<bool>(m, false));
     com_id.assign(n, vi(m, 0));
     siz.clear();

     for (int i = 0; i < n; i++)
     {
          string s;
          cin >> s;
          for (int j = 0; j < m; j++)
          {
               a[i][j] = (s[j] == '#' ? 1 : 0);
          }
     }

     int k = 1;
     for (int i = 0; i < n; i++)
     {
          for (int j = 0; j < m; j++)
          {
               if (a[i][j] == 1 && !vis[i][j])
               {
                    bfs(i, j, k);
                    k++;
               }
          }
     }
     // cout << 1 << endl;

     // for (auto const &[id, s] : siz)
     // {
     //      cout << id << ' ' << s << endl;
     // }

     // vi col_op(m, 0);
     // for (int j = 0; j < m; j++)
     // {
     //      set<int> st;
     //      int cur = 0;

     //      for (int i = 0; i < n; i++)
     //      {
     //           for (int c = j - 1; c <= j + 1; c++)
     //           {
     //                if (c >= 0 && c < m)
     //                {
     //                     int id = com_id[i][c];
     //                     if (id > 0 && st.find(id) == st.end())
     //                     {
     //                          st.insert(id);
     //                          cur += siz[id];
     //                     }
     //                }
     //           }

     //           if (a[i][j] == 0)
     //           {
     //                cur++;
     //           }
     //      }
     //      row_op[j] = cur;
     // }
     // vector<set<int>> row_sets(n);
     // vi row_op(n, 0);
     // for (int i = 0; i < n; i++)
     // {
     //      int cur = 0;
     //      for (int j = 0; j < m; j++)
     //      {
     //           for (int r = i - 1; r <= i + 1; r++)
     //           {
     //                if (r >= 0 && r < n)
     //                {
     //                     int id = com_id[r][j];
     //                     if (id > 0 && !row_sets[i].count(id))
     //                     {
     //                          row_sets[i].insert(id);
     //                          cur += siz[id];
     //                     }
     //                }
     //           }
     //           if (a[i][j] == 0)
     //                cur++;
     //      }
     //      row_op[i] = cur;
     // }

     // vector<set<int>> col_sets(m);
     // vi col_op(m, 0);
     // for (int j = 0; j < m; j++)
     // {
     //      int cur = 0;
     //      for (int i = 0; i < n; i++)
     //      {
     //           for (int c = j - 1; c <= j + 1; c++)
     //           {
     //                if (c >= 0 && c < m)
     //                {
     //                     int id = com_id[i][c];
     //                     if (id > 0 && !col_sets[j].count(id))
     //                     {
     //                          col_sets[j].insert(id);
     //                          cur += siz[id];
     //                     }
     //                }
     //           }
     //           if (a[i][j] == 0)
     //                cur++;
     //      }
     //      col_op[j] = cur;
     // }

     // int ans = 0;
     // for (int i = 0; i < n; i++)
     // {
     //      for (int j = 0; j < m; j++)
     //      {
     //           int total = row_op[i] + col_op[j];
     //           if (a[i][j] == 0)
     //                total--;

     //           if (sz(row_sets[i]) < sz(col_sets[j]))
     //           {
     //                for (int id : row_sets[i])
     //                {
     //                     if (col_sets[j].count(id))
     //                          total -= siz[id];
     //                }
     //           }
     //           else
     //           {
     //                for (int id : col_sets[j])
     //                {
     //                     if (row_sets[i].count(id))
     //                          total -= siz[id];
     //                }
     //           }
     //           ans = max(ans, total);
     //      }
     // }
     // cout << ans << endl;

     vi r_min(k, n), r_max(k, -1), c_min(k, m), c_max(k, -1);
     for (int i = 0; i < n; i++)
          for (int j = 0; j < m; j++)
          {
               int id = com_id[i][j];
               if (id > 0)
               {
                    r_min[id] = min(r_min[id], i);
                    r_max[id] = max(r_max[id], i);
                    c_min[id] = min(c_min[id], j);
                    c_max[id] = max(c_max[id], j);
               }
          }

     vi row_op(n, 0), col_op(m, 0);
     for (int i = 0; i < n; i++)
     {
          for (int j = 0; j < m; j++)
          {
               if (a[i][j] == 0)
                    row_op[i]++;
               if (a[i][j] == 0)
                    col_op[j]++;
          }
     }

     vi d_row(n + 1, 0), d_col(m + 1, 0);
     for (int i = 1; i < k; i++)
     {
          int r1 = max(0, r_min[i] - 1), r2 = min(n - 1, r_max[i] + 1);
          d_row[r1] += siz[i];
          d_row[r2 + 1] -= siz[i];

          int c1 = max(0, c_min[i] - 1), c2 = min(m - 1, c_max[i] + 1);
          d_col[c1] += siz[i];
          d_col[c2 + 1] -= siz[i];
     }

     int cur_r = 0;
     for (int i = 0; i < n; i++)
     {
          cur_r += d_row[i];
          row_op[i] += cur_r;
     }

     int cur_c = 0;
     for (int j = 0; j < m; j++)
     {
          cur_c += d_col[j];
          col_op[j] += cur_c;
     }

     vi2 overlap(n + 2, vi(m + 2, 0));
     for (int i = 1; i < k; i++)
     {
          int r1 = max(0, r_min[i] - 1), r2 = min(n - 1, r_max[i] + 1);
          int c1 = max(0, c_min[i] - 1), c2 = min(m - 1, c_max[i] + 1);

          overlap[r1][c1] += siz[i];
          overlap[r1][c2 + 1] -= siz[i];
          overlap[r2 + 1][c1] -= siz[i];
          overlap[r2 + 1][c2 + 1] += siz[i];
     }

     int ans = 0;
     for (int i = 0; i < n; i++)
     {
          for (int j = 0; j < m; j++)
          {
               if (i > 0)
                    overlap[i][j] += overlap[i - 1][j];
               if (j > 0)
                    overlap[i][j] += overlap[i][j - 1];
               if (i > 0 && j > 0)
                    overlap[i][j] -= overlap[i - 1][j - 1];

               int total = row_op[i] + col_op[j] - overlap[i][j];
               if (a[i][j] == 0)
                    total--;
               ans = max(ans, total);
          }
     }

     cout << ans << endl;
}

int main()
{
     fast_io();
     int t = 1;
     cin >> t;
     while (t--)
          solve();
     return 0;
}