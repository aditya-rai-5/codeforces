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

     int ans = 0;
     for (int i = 0; i < n; i++)
     {
          set<int> st;
          int cur = 0;

          for (int j = 0; j < m; j++)
          {
               for (int r = i - 1; r <= i + 1; r++)
               {
                    if (r >= 0 && r < n)
                    {
                         int id = com_id[r][j];
                         if (id > 0 && st.find(id) == st.end())
                         {
                              st.insert(id);
                              cur += siz[id];
                         }
                    }
               }

               if (a[i][j] == 0)
               {
                    cur++;
               }
          }
          ans = max(ans, cur);
     }

     int ans_col = 0;
     for (int j = 0; j < m; j++)
     {
          set<int> st;
          int cur = 0;

          for (int i = 0; i < n; i++)
          {
               for (int c = j - 1; c <= j + 1; c++)
               {
                    if (c >= 0 && c < m)
                    {
                         int id = com_id[i][c];
                         if (id > 0 && st.find(id) == st.end())
                         {
                              st.insert(id);
                              cur += siz[id];
                         }
                    }
               }

               if (a[i][j] == 0)
               {
                    cur++;
               }
          }
          ans = max(ans, cur);
     }

     int final_ans = max(ans, ans_col);
     cout << final_ans << endl;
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