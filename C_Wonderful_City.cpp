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

struct Sieve
{
     vector<int> min_prime, primes;
     Sieve(int n)
     {
          min_prime.assign(n + 1, 0);
          for (int i = 2; i <= n; ++i)
          {
               if (min_prime[i] == 0)
               {
                    min_prime[i] = i;
                    primes.push_back(i);
               }
               for (int p : primes)
               {
                    if (p > min_prime[i] || (long long)i * p > n)
                         break;
                    min_prime[i * p] = p;
               }
          }
     }
     bool is_prime(int x) { return x > 1 && min_prime[x] == x; }
     vector<int> factorize(int x)
     {
          vector<int> res;
          while (x > 1)
          {
               res.push_back(min_prime[x]);
               x /= min_prime[x];
          }
          return res;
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

void solve()
{
     int n;
     cin >> n;
     vll2 adj(n, vll(n));
     for (int i = 0; i < n; i++)
          read(adj[i]);

     vll a(n), b(n);
     read(a), read(b);

     vll2 dp(n, vll(2, LINF));
     dp[0][0] = 0;
     dp[0][1] = a[0];
     for (int i = 1; i < n; i++)
     {
          for (int l = 0; l < 2; l++)
          {
               for (int r = 0; r < 2; r++)
               {
                    if (dp[i - 1][r] == LINF)
                         continue;
                    bool ok = true;
                    for (int j = 0; j < n; j++)
                    {
                         if (adj[i - 1][j] + r == adj[i][j] + l)
                         {
                              ok = false;
                              break;
                         }
                    }
                    if (ok)
                    {
                         ll cost = (l == 1 ? a[i] : 0);
                         dp[i][l] = min(dp[i][l], dp[i - 1][r] + cost);
                    }
               }
          }
     }

     vll2 adj2(n, vll(n));

     for (int i = 0; i < n; i++)
     {
          for (int j = 0; j < n; j++)
          {
               adj2[j][i] = adj[i][j];
          }
     }
     adj = adj2;

     vll2 dp2(n, vll(2, LINF));
     dp2[0][0] = 0;
     dp2[0][1] = b[0];
     for (int i = 1; i < n; i++)
     {
          for (int l = 0; l < 2; l++)
          {
               for (int r = 0; r < 2; r++)
               {
                    if (dp2[i - 1][r] == LINF)
                         continue;
                    bool ok = true;
                    for (int j = 0; j < n; j++)
                    {
                         int prev, cur;
                         prev = adj[i - 1][j] + r;
                         cur = adj[i][j] + l;

                         if (cur == prev)
                         {
                              ok = false;
                              break;
                         }
                    }
                    if (ok)
                    {
                         dp2[i][l] = min(dp2[i][l], dp2[i - 1][r] + (l == 1 ? b[i] : 0));
                    }
               }
          }
     }

     ll ans1 = min(dp[n - 1][0], dp[n - 1][1]);
     ll ans2 = min(dp2[n - 1][0], dp2[n - 1][1]);

     if (ans1 >= LINF|| ans2 >= LINF)
     {
          cout << -1 << endl;
          return;
     }
     ll ans = ans1 + ans2;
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