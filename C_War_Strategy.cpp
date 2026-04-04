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
int n, m, k, mn, mx;

bool f(int mid)
{
     if (mid == 0)
          return true;
     int x = (mid + 1) / 2;
     x = max(x, mid - mx);
     x = max(x, mid - mn);

     return mid + x - 1 <= m;
}

void solve()
{
     cin >> n >> m >> k;

     mn = min(n - k, k - 1);
     mx = max(n - k, k - 1);

     int st = 0, end = n - 1;
     int ans = -1;
     while (end > st)
     {
          int mid = (st + end + 1) / 2;
          if (f(mid))
          {
               st = mid;
          }
          else
          {
               end = mid - 1;
          }
     }
     // int ans = 0;
     // // for min
     // {
     //      int req = min(mn + (mn - 1), m - m % 2);
     //      m -= req;
     //      ans += (req + 3) / 2;
     // }

     // if (m > 0)
     // {
     //      int rem = ans - 1;
     //      if (m % 2 == 0)
     //      {

     //      }
     // }
     // int ans = 0;
     // int cur_m = m;
     // while (cur_m > 0 && mn > 0)
     // {
     //      if (cur_m == m)
     //      {
     //           ans++, cur_m--, mn--;
     //      }
     //      else
     //      {
     //           if (cur_m > 1)
     //           {
     //                ans++;
     //                cur_m -= 2;
     //           }
     //           else
     //                break;
     //           mn--;
     //      }
     // }

     // m = cur_m;
     // int cur = ans;
     // if (ans == 0)
     //      cur++;
     // while (m > 0 && mx > 0)
     // {
     //      if (cur > 0)
     //      {
     //           ans++;
     //           m--, mx--, cur--;
     //      }
     //      else
     //      {
     //           if (m > 1)
     //                ans++;
     //           m -= 2, mx--;
     //      }
     // }

     cout << st + 1 << '\n';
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