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

bool f(string s, int n)
{
     int m = s.length();

     for (int i = 0; i < m; i++)
     {
          if (s[i] == '0')
          {
               if (i + n >= m)
               {
                    return false;
               }
               for (int j = 0; j < n && i + j < m; j++)
               {
                    s[i + j] = (s[i + j] == '0' ? '1' : '0');
               }
          }
     }

     return s == string(m, '1');
}

void solve()
{
     int n;
     cin >> n;
     string s;
     cin >> s;

     // if (s == string(n, '1'))
     // {
     //      cout << 0 << endl;
     //      return;
     // }
     if (s == string(n, '0') || s == string(n, '1'))
     {
          cout << n << endl;
          return;
     }

     // int st = 0;
     // int end = 1e5;
     // int ans = 0;
     // while (end >= st)
     // {
     //      int mid = (end + st) / 2;
     //      if (f(s, mid))
     //      {
     //           ans = mid;
     //           st = mid + 1;
     //      }
     //      else
     //      {
     //           end = mid - 1;
     //      }
     // }
     ll ans = 0;

     for (int i = n; i >= 1; i--)
     {
          vi a;
          for (char c : s)
               a.pb(c - '0');
          vi cur(n + 1, 0);

          int sub = 0;
          bool pos = true;
          for (int j = 0; j < n; j++)
          {
               sub -= cur[j];
               a[j] ^= sub & 1;

               if (a[j] == 0)
                    if (j + i <= n)
                    {
                         cur[j + i]++;
                         sub++;
                         a[j] = 1;
                    }
                    else
                    {
                         pos = false;
                         break;
                    }
          }

          if (!pos)
               continue;

          bool ok = true;
          for (int j = 0; j < n; j++)
          {
               if (a[j] == 0)
               {
                    ok = false;
                    break;
               }
          }

          if (ok)
          {
               cout << i << endl;
               return;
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