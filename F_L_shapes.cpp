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
vector<string> g;
vi2 vis;

int dr[4] = {1, -1, 0, 0};
int dc[4] = {0, 0, 1, -1};

int ddr[8] = {1, 1, 1, 0, 0, -1, -1, -1};
int ddc[8] = {1, 0, -1, 1, -1, 1, 0, -1};

bool inside(int r, int c)
{
     return r >= 0 && r < n && c >= 0 && c < m;
}

void dfs(int r, int c, vector<pii> &cell)
{
     vis[r][c] = 1;
     cell.pb({r, c});
     for (int k = 0; k < 4; k++)
     {
          int nr = r + dr[k];
          int nc = c + dc[k];
          if (inside(nr, nc) && !vis[nr][nc] && g[nr][nc] == '*')
          {
               dfs(nr, nc, cell);
          }
     }
}

bool is_L_shape(vector<pair<int, int>> &a)
{
     if (a.size() != 3)
          return false;

     map<pii, int> deg;
     for (auto &p : a)
          deg[p] = 0;

     for (auto &p : a)
     {
          for (int k = 0; k < 4; k++)
          {
               pii q = {p.first + dr[k], p.second + dc[k]};
               if (deg.count(q))
                    deg[p]++;
          }
     }

     int cen = -1;
     for (int i = 0; i < 3; i++)
     {
          if (deg[a[i]] == 2)
               cen = i;
     }
     if (cen == -1)
          return false;

     vector<pii> arms;
     for (int i = 0; i < 3; i++)
     {
          if (i != cen)
               arms.push_back(a[i]);
     }

     int r0 = a[cen].first;
     int c0 = a[cen].second;

     return (arms[0].first == r0 && arms[1].second == c0) ||
            (arms[1].first == r0 && arms[0].second == c0);

}

bool no_touch(const vector<pii> &cell)
{
     set<pii> st(all(cell));
     for (auto &p : cell)
     {
          for (int k = 0; k < 8; k++)
          {
               int nr = p.first + ddr[k];
               int nc = p.second + ddc[k];
               if (!inside(nr, nc))
                    continue;
               if (g[nr][nc] == '*' && !st.count({nr, nc}))
                    return false;
          }
     }
     return true;
}

void solve()
{
     cin >> n >> m;
     g.resize(n);
     for (int i = 0; i < n; i++)
          cin >> g[i];

     vis.assign(n, vector<int>(m, 0));

     for (int i = 0; i < n; i++)
     {
          for (int j = 0; j < m; j++)
          {
               if (g[i][j] == '*' && !vis[i][j])
               {
                    vector<pii> cell;
                    dfs(i, j, cell);

                    if (!is_L_shape(cell) || !no_touch(cell))
                    {
                         NO;
                         return;
                    }
               }
          }
     }
     YES;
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