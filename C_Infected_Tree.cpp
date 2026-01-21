// https://codeforces.com/problemset/problem/1689/C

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

vector<bool> vis;
vi num;
void dfs(int n, vi &dp, vi2 &adj, int k)
{
     int s = 0;
     num[n] = 0, dp[n] = 0;
     for (int x : adj[n])
     {
          if (x != k)
               dfs(x, dp, adj, n), s += dp[x], num[n] += num[x];
     }
     num[n] += 1;
     for (int x : adj[n])
     {
          if (x != k)
          {
               dp[n] = max(dp[n], s - dp[x] + num[x] - 1);
          }
     }
}

void solve()
{
     int n;
     cin >> n;
     // struct data
     // {
     //      /* data */ int u, v;
     // };

     // // vector<data> a(n - 1);
     // // for (int i = 0; i < n - 1; i++)
     // //      cin >> a[i].u >> a[i].v;
     // vis.resize(n + 1, false);
     vi2 adj(n + 1);
     num.resize(n + 1);
     for (int i = 0; i <= n; i++)
          num[i] = 0;
     for (int i = 0; i < n - 1; i++)
     {
          int u, v;
          cin >> u >> v;

          adj[v].pb(u);
          adj[u].pb(v);
     }
     vi dp(n + 1, 0);
     // queue<pii> q;
     // for (int i = 1; i <= n; i++)
     //      if (out[i] == 1)
     //           q.push({i, 1});
     dfs(1, dp, adj, 0);
     // vector<bool> visit(n + 1, false);
     // while (!q.empty())
     // {
     //      pii node = q.front();
     //      q.pop();
     //      visit[node.first] = true;
     //      int x = 0;
     //      for (int x : adj[node.first])
     //      {
     //      }
     // }
     cout << dp[1] << endl;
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