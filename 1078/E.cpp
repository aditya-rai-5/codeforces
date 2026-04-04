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

void solve()
{
     int n, m;
     cin >> n >> m;
     vll2 a(n, vll(m));
     for (int i = 0; i < n; i++)
     {
          read(a[i]);
     }

     int dr[] = {0, 1};
     int dc[] = {1, 0};

     vll2 dp(n, vll(m)), dp1(n, vll(m)), dp2(n, vll(m)), dp3(n, vll(m));

     for (int i = 0; i < n; i++)
     {
          for (int j = 0; j < m; j++)
          {
               if (i == 0 && j == 0)
               {
                    dp[i][j] = a[i][j];
                    continue;
               }

               ll tp = (i > 0) ? dp[i - 1][j] : LLONG_MIN;
               ll lt = (j > 0) ? dp[i][j - 1] : LLONG_MIN;
               dp[i][j] = a[i][j] + max(tp, lt);
          }
     }

     vector<pii> path;
     int curr_i = n - 1, curr_j = m - 1;

     while (curr_i > 0 || curr_j > 0)
     {
          path.pb({curr_i, curr_j});

          if (curr_i == 0)
          {
               curr_j--;
          }
          else if (curr_j == 0)
          {
               curr_i--;
          }
          else
          {
               if (dp[curr_i - 1][curr_j] >= dp[curr_i][curr_j - 1])
               {
                    curr_i--;
               }
               else
               {
                    curr_j--;
               }
          }
     }

     path.pb({1, 1});

     int mx = -1;
     int i_row = -1, i_col = -1;

     for (auto [i, j] : path)
     {
          if (a[i][j] > mx)
          {
               mx = a[i][j];
               i_row = i;
               i_col = j;
          }
     }

     for (int i = 0; i < n; i++)
     {
          for (int j = 0; j < m; j++)
          {
               if (i == 0 && j == 0)
               {
                    dp1[i][j] = -a[i][j];
                    continue;
               }

               ll tp = (i > 0) ? dp1[i - 1][j] : LLONG_MIN;
               ll lt = (j > 0) ? dp1[i][j - 1] : LLONG_MIN;
               dp1[i][j] = a[i][j] + max(tp, lt);
          }
     }

     for (int i = 0; i < n; i++)
     {
          for (int j = 0; j < m; j++)
          {
               if (i == 0 && j == 0)
               {
                    dp2[i][j] = a[i][j];
                    continue;
               }
               if (i == n - 1 && j == m - 1)
               {
                    ll tp = (i > 0) ? dp2[i - 1][j] : LLONG_MIN;
                    ll lt = (j > 0) ? dp2[i][j - 1] : LLONG_MIN;
                    dp2[i][j] = max(tp, lt) - a[i][j];
                    continue;
               }

               ll tp = (i > 0) ? dp2[i - 1][j] : LLONG_MIN;
               ll lt = (j > 0) ? dp2[i][j - 1] : LLONG_MIN;
               dp2[i][j] = a[i][j] + max(tp, lt);
          }
     }

     // cout << dp[n - 1][m - 1] << endl;

     // for (int i = 0; i < n; i++)
     // {
     //      print(dp2[i]);
     // }

     if (i_col != -1 && i_row != -1)
          a[i_row][i_col] *= -1;

     for (int i = 0; i < n; i++)
     {
          for (int j = 0; j < m; j++)
          {
               if (i == 0 && j == 0)
               {
                    dp3[i][j] = a[i][j];
                    continue;
               }

               ll tp = (i > 0) ? dp3[i - 1][j] : LLONG_MIN;
               ll lt = (j > 0) ? dp3[i][j - 1] : LLONG_MIN;
               dp3[i][j] = a[i][j] + max(tp, lt);
          }
     }

     cout << min({dp1[n - 1][m - 1], dp2[n - 1][m - 1], dp3[n - 1][m - 1]}) << endl;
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