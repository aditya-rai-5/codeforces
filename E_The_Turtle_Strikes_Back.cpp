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
          for (int j = 0; j < m; j++)
          {
               cin >> a[i][j];
          }
     }

     vll2 pref(n, vll(m)), suff(n, vll(m)), dp2(n, vll(m)), dp3(n, vll(m));

     for (int i = 0; i < n; i++)
     {
          for (int j = 0; j < m; j++)
          {
               if (i == 0 && j == 0)
               {
                    pref[i][j] = a[i][j];
                    continue;
               }

               ll tp = (i > 0) ? pref[i - 1][j] : LLONG_MIN;
               ll lt = (j > 0) ? pref[i][j - 1] : LLONG_MIN;
               pref[i][j] = a[i][j] + max(tp, lt);
          }
     }

     for (int i = n - 1; i >= 0; i--)
     {
          for (int j = m - 1; j >= 0; j--)
          {
               if (i == n - 1 && j == m - 1)
               {
                    suff[i][j] = a[i][j];
                    continue;
               }
               ll tp = (i < n - 1) ? suff[i + 1][j] : LLONG_MIN;
               ll lt = (j < m - 1) ? suff[i][j + 1] : LLONG_MIN;
               suff[i][j] = a[i][j] + max(tp, lt);
          }
     }

     // for (int k = 0; k + 1 < n + m; k++)
     // {
     //      int sz = sz(p_val[k]);
     //      vll pref_cur(sz + 1, LLONG_MIN), suff_cur(sz + 1, LLONG_MIN);
     //      for (int i = 0; i < sz; i++)
     //           pref_cur[i + 1] = max(pref_cur[i], p_val[k][i]);
     //      for (int i = sz - 1; i >= 0; i--)
     //           suff_cur[i] = max(suff_cur[i + 1], p_val[k][i]);
     //      for (int i = 0; i < sz; i++)
     //      {
     //           ll path = p_val[k][i] - 2 * p_a[k][i];
     //           ll n_path = max(pref_cur[i], suff_cur[i + 1]);
     //           ans = min(ans, max(path, n_path));
     //      }
     // }
     // for (int i = 0; i < n; i++)
     // {
     //      for (int j = 0; j < m; j++)
     //      {
     //           cout << pref[i][j] +suff[i][j] << ' ';
     //      }
     //      cout << '\n';
     // }

     // ll ans = LLONG_MIN;
     // for (int i = 0; i < n; i++)
     // {
     //      for (int j = 0; j < m; j++)
     //      {
     //           ll x = pref[i][j] + suff[i][j];
     //           ans = max(ans, x - 3 * a[i][j]);
     //      }
     // }

     // vector<vll2> dp(n, vll2(m, vll(2)));

     // for (int i = 0; i < n; i++)
     // {
     //      for (int j = 0; j < m; j++)
     //      {
     //           if (i == 0 && j == 0)
     //           {
     //                dp[i][j][1] = -1 * a[i][j], dp[i][j][0] = a[i][j];
     //                continue;
     //           }

     //           // if not used sauces
     //           {
     //                ll tp = (i > 0) ? dp[i - 1][j][0] : LLONG_MIN;
     //                ll lt = (j > 0) ? dp[i][j - 1][0] : LLONG_MIN;
     //                dp[i][j][0] = a[i][j] + max(tp, lt);
     //           }

     //           // if sauces used or uses on current slices
     //           {
     //                ll tp = (i > 0) ? dp[i - 1][j][0] : LLONG_MIN;
     //                ll lt = (j > 0) ? dp[i][j - 1][0] : LLONG_MIN;
     //                // previous used
     //                ll tp2 = (i > 0) ? dp[i - 1][j][1] : LLONG_MIN;
     //                ll lt2 = (j > 0) ? dp[i][j - 1][1] : LLONG_MIN;

     //                dp[i][j][1] = min(a[i][j] + max(tp2, lt2), max(tp, lt) - a[i][j]);
     //           }
     //      }
     // }

     // cout << dp[n - 1][m - 1][1] << endl;

     // vector<pii> path;
     // int curr_i = n - 1, curr_j = m - 1;

     // while (curr_i > 0 || curr_j > 0)
     // {
     //      path.pb({curr_i, curr_j});

     //      if (curr_i == 0)
     //      {
     //           curr_j--;
     //      }
     //      else if (curr_j == 0)
     //      {
     //           curr_i--;
     //      }
     //      else
     //      {
     //           if (dp[curr_i - 1][curr_j] >= dp[curr_i][curr_j - 1])
     //           {
     //                curr_i--;
     //           }
     //           else
     //           {
     //                curr_j--;
     //           }
     //      }
     // }

     // path.pb({0, 0});
     // vector<pii> path;
     // int curr_i = n - 1, curr_j = m - 1;

     // while (curr_i > 0 || curr_j > 0)
     // {
     //      path.pb({curr_i, curr_j});

     //      if (curr_i == 0)
     //      {
     //           curr_j--;
     //      }
     //      else if (curr_j == 0)
     //      {
     //           curr_i--;
     //      }
     //      else
     //      {
     //           if (dp_help[curr_i - 1][curr_j] >= dp_help[curr_i][curr_j - 1])
     //           {
     //                curr_i--;
     //           }
     //           else
     //           {
     //                curr_j--;
     //           }
     //      }
     // }
     vll2 dist(n, vll(m)), dist2(n, vll(m));
     for (int i = 0; i < n; i++)
     {
          for (int j = 0; j < m; j++)
          {
               if (i < n - 1)
                    dist[i][j] = pref[i][j] + suff[i + 1][j];
               if (j < m - 1)
                    dist2[i][j] = pref[i][j] + suff[i][j + 1];
          }
     }

     for (int i = 0; i < n; i++)
     {
          for (int j = 0; j < m; j++)
          {
               if (j > 0)
                    dist[i][j] = max(dist[i][j], dist[i][j - 1]);
               if (i > 0)
                    dist2[i][j] = max(dist2[i][j], dist2[i - 1][j]);
          }
     }

     ll ans = LLONG_MAX;
     for (int i = 0; i < n; i++)
     {
          for (int j = 0; j < m; j++)
          {
               ll cur = pref[i][j] + suff[i][j] - 3 * a[i][j];

               if (i > 0)
                    cur = max(cur, dist2[i - 1][j]);
               if (j > 0)
                    cur = max(cur, dist[i][j - 1]);

               ans = min(ans, cur);
          }
     }

     cout << ans << '\n';

     // path.pb({0, 0});
     // reverse(all(path));
     // // vector<vll2> dp2(n, vll2(m, vll(2, LLONG_MAX)));
     // int k = sz(path);
     // vll2 dp2(k, vll(2));

     // for (auto p : path)
     // {
     //      cout << p.first << ' ' << p.second << endl;
     // }

     // for (int i = 0; i < k; i++)
     // {
     //      auto [l, r] = path[i];
     //      if (i == 0)
     //      {
     //           dp2[0][0] = a[0][0];
     //           dp2[0][1] = -1 * a[0][0];
     //           continue;
     //      }

     //      dp2[i][0] = dp2[i - 1][0] + a[l][r];
     //      // if(dp[i-1])
     //      dp2[i][1] = min(dp2[i - 1][0] - a[l][r], dp2[i - 1][1] + a[l][r]);
     // }

     // cout << dp2[k - 1][1] << endl;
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