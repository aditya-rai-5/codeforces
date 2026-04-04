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
// vi2 adj;
// vector<pii> a;
// vll ch;
// void dfs(int node, int par)
// {
//      for (int x : adj[node])
//      {
//           if (x == par)
//                continue;

//           dfs(x, node);

//           ch[node] = mod_add(ch[node], ch[x]);
//      }
// }

void solve()
{
     int n;
     cin >> n;
     // vi2 adj(n + 1);
     // adj.resize(n + 1);
     // a.resize(n + 1);

     // ch.resize(n + 1);
     // adj[0].pb(1), adj[1].pb(0);

     // // vector<pii> a(n + 1);
     // vi inde(n + 1, 0);
     // for (int i = 0; i < n; i++)
     // {
     //      int l, r;
     //      cin >> l >> r;
     //      a[i] = {l, r};
     //      if (l == 0 && r == 0)
     //           continue;
     //      adj[i].pb(r);
     //      adj[i].pb(r);
     //      adj[r].pb(i);
     //      adj[l].pb(i);
     // }

     vi left(n + 1, 0), right(n + 1, 0), parent(n + 1, 0);
     for (int i = 1; i <= n; i++)
     {
          int l, r;
          cin >> l >> r;
          left[i] = l, right[i] = r;

          if (l)
               parent[l] = i;
          if (r)
               parent[r] = i;
     }

     vll cost(n + 1, 0);
     vll child(n + 1, 0);
     vll sum(n + 1, 0);
     queue<int> q;
     // q.push(1);
     // // while(!q.empty)

     // vi sig(n + 1, 0);
     for (int i = 1; i <= n; i++)
     {
          if (left[i] == 0)
          {
               cost[i] = 1;
               q.push(i);
          }
     }

     while (!q.empty())
     {
          int node = q.front();
          q.pop();
          int par = parent[node];
          if (par != 0)
          {
               child[par]++;
               sum[par] = mod_add(sum[par], cost[node]);
               if (child[par] == 2)
               {
                    cost[par] = mod_add(sum[par], 3);
                    q.push(par);
               }
          }
     }

     vll ans(n + 1, 0);
     queue<int> q2;
     // q2.push(1);
     for (int i = 1; i <= n; i++)
          if (parent[i] == 0)
               q2.push(i), ans[i] = cost[i];
     while (!q2.empty())
     {
          /* code */
          int node = q2.front();
          q2.pop();
          if (left[node])
          {
               ans[left[node]] = mod_add(cost[left[node]], ans[node]);
               q2.push(left[node]);
          }
          if (right[node])
          {
               ans[right[node]] = mod_add(cost[right[node]], ans[node]);
               q2.push(right[node]);
          }
     }

     for (int i = 1; i <= n; i++)
          cout << ans[i] << ' ';
     cout << endl;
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