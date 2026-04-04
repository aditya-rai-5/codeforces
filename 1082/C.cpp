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
     int n;
     cin >> n;
     vi a(n);
     read(a);

     if (n == 1)
     {
          cout << 1 << endl;
          return;
     }

     // int ans = 1;
     // int temp = a[0];
     // int cur = a[0];
     // for (int i = 0; i < n; i++)
     // {
     //      if (a[i] >= cur)
     //      {
     //           if (a[i] == cur || a[i] == cur + 1)
     //           {
     //                // cur = a[i];
     //                cur = a[i];
     //           }
     //           else
     //           {
     //                cur = a[i];
     //                ans++;
     //                temp = a[i];
     //           }
     //      }
     //      else
     //      {
     //           if (a[i] > temp)
     //           {
     //                temp = a[i];
     //                continue;
     //           }
     //           else
     //           {
     //                cur = a[i];
     //                ans++;
     //                temp = a[i];
     //           }
     //      }
     // }

     // int result = 0;
     // // for (int i = 0; i < n; i++)
     // // {
     // //      if (!st.count(a[i] - 1))
     // //      {
     // //           st.clear();
     // //           result++;
     // //           st.insert(a[i]);
     // //      }
     //      else
     //      {
     //           st.insert(a[i]);
     //      }
     // // }

     // set<int> st;
     // for (int i = 0; i < n; i++)
     // {
     // }

     ll ans = 0;
     deque<pll> dp;
     // vll b;
     // for (int i = 0; i < n; i++)
     // {
     //      if (dp.empty())
     //      {
     //           b.push_back(a[i]);
     //           ans++;
     //           dp.pb(a[i]);
     //      }
     //      else if (a[i] == dp.back() + 1)
     //      {
     //           dp.pb(a[i]);
     //      }
     //      else
     //      {
     //           while (!dp.empty() && dp.back() >= a[i])
     //           {
     //                dp.pop_back();
     //           }

     //           if (!dp.empty() && dp.back() + 1 == a[i])
     //           {
     //                dp.pb(a[i]);
     //           }
     //           else
     //           {
     //                b.push_back(a[i]);
     //                ans++;
     //                dp.clear();
     //                dp.pb(a[i]);
     //           }
     //      }
     // }

     // in/t m = b.size();
     // ll result = 0;
     // print(b);
     // for (int i = 0; i < m; i++)
     // {
     //      result += (i + 1) * (b[i]) * (n - i);
     // }
     // // cout << ans << '\n';
     // cout << result << '\n';
     // cout << endl;
     vi b(n, -1);

     for (int i = 0; i < n; i++)
     {
          ll cur = 1e14;
          while (!dp.empty() && a[dp.back().first] >= a[i])
          {
               /* code */
               auto node = dp.back();
               dp.pop_back();
               cur = min<ll>(cur, b[node.first]);
               cur = min<ll>(cur, node.second);
          }
          int cur_idx = dp.empty() ? -1 : dp.back().first;
          if (cur_idx == -1 || a[cur_idx] != a[i] - 1)
          {
               b[i] = -1;
          }
          else
          {
               b[i] = min<ll>(cur_idx, cur);
          }

          dp.pb({i, cur});

          ans += (ll)(i - b[i]) * (n - i);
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