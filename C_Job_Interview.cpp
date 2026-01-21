// https://codeforces.com/problemset/problem/1976/C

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

void solve()
{
     int n, m;
     cin >> n >> m;
     vi a(n + m + 2), b(n + m + 2);
     for (int i = 1; i <= n + m + 1; i++)
          cin >> a[i];
     for (int i = 1; i <= n + m + 1; i++)
          cin >> b[i];

     int N = n + m + 1;
     vector<char> rol(N + 1);
     vi contri(N + 1);
     for (int i = 1; i <= N; i++)
     {
          if (a[i] > b[i])
          {
               if (n > 0)
               {
                    contri[i] = a[i];
                    n--;
                    rol[i] = 'P';
               }
               else
               {
                    contri[i] = b[i];
                    rol[i] = 'T';
               }
          }
          else
          {
               if (m > 0)
               {
                    contri[i] = b[i];
                    m--;
                    rol[i] = 'T';
               }
               else
               {
                    contri[i] = a[i];
                    rol[i] = 'P';
               }
          }
     }

     vi f_p(N + 1), f_T(N + 1);
     int lp = -1;
     int lT = -1;
     for (int i = N; i > 0; i--)
     {
          f_p[i] = lp;
          f_T[i] = lT;

          if (a[i] > b[i] && rol[i] == 'T')
               lp = i;
          if (a[i] < b[i] && rol[i] == 'P')
               lT = i;
     }

     ll total = accumulate(all(contri), 0ll);
     for (int i = 1; i <= N; i++)
     {
          ll ans = total - contri[i];
          if (rol[i] == 'P')
          {
               int j = f_p[i];
               if (j != -1)
                    ans += (a[j] - b[j]);
          }
          else
          {
               int j = f_T[i];
               if (j != -1)
                    ans += (b[j] - a[j]);
          }

          cout << ans << " ";
     }
     // int k1 = n, k2 = m;
     // bool ok;
     // int idx = 1;
     // for (int i = 1; i <= n + m + 1; i++)
     // {
     //      if (k1 == 0)
     //      {
     //           idx = i;
     //           ok = true;
     //           break;
     //      }
     //      if (k2 == 0)
     //      {
     //           idx = i;
     //           ok = false;
     //           break;
     //      }
     //      if (a[i] < b[i])
     //           k1--;
     //      else
     //           k2--;
     // }
     // int l = idx;
     // int N = n + m + 1;
     // if (ok)
     // {
     //      int h = b[idx] - a[idx];
     //      for (int i = idx + 1; i <= N; i++)
     //      {
     //           if (a[i] > b[i])
     //           {
     //                idx = i;
     //                break;
     //           }
     //           if (h > b[i] - a[i])
     //                idx = i, h = b[i] - a[i];
     //      }

     //      ll sum = 0;
     //      for (int i = 1; i <= N; i++)
     //      {
     //           if (a[i] > b[i] && i <= l)
     //                sum += a[i];
     //           else if (idx == i)
     //                sum += a[i];
     //           else
     //                sum += b[i];
     //      }
     //      for (int i = 1; i <= N; i++)
     //      {
     //           if (a[i] > b[i] && i <= l)
     //                cout << sum - a[i] << ' ';
     //           else if (i == idx)
     //                cout << sum - a[i] << ' ';
     //           else
     //                cout << sum - a[idx] << ' ';
     //      }
     cout << endl;
     //      return;
     // }

     // int h = a[idx] - b[idx];
     // for (int i = idx; i <= N; i++)
     // {
     //      if (a[i] <= b[i])
     //      {
     //           idx = i;
     //           break;
     //      }
     //      if (h > a[i] - b[i])
     //           idx = i, h = a[i] - b[i];
     // }

     // ll sum = 0;

     // for (int i = 1; i <= N; i++)
     // {
     //      if (a[i] <= b[i] && i <= l)
     //           sum += b[i];
     //      else if (idx == i)
     //           sum += b[i];
     //      else
     //           sum += a[i];
     // }
     // for (int i = 1; i <= N; i++)
     // {
     //      if (a[i] <= b[i] && i <= l)
     //           cout << sum - b[i] << ' ';
     //      else if (i == idx)
     //           cout << sum - b[i] << ' ';
     //      else
     //           cout << sum - b[idx] << ' ';
     // }
     // cout << endl;
     // if (ok)
     // {

     // }
     // int p1 = n,
     //     p2 = m;
     // ll sum = 0;
     // for (int i = 1; i < n + m + 2; i++)
     // {
     //      if (a[i] > b[i] && p1 > -1)
     //      {
     //           sum += a[i];
     //           p1--;
     //      }
     //      else if (p2 > -1)
     //      {
     //           sum += b[i];
     //           p2--;
     //      }
     // }

     // for (int i = 1; i < n + m + 2; i++)
     // {
     //      ll k = sum;
     //      if (a[i] > b[i])
     //      {
     //           k -= a[i];
     //      }
     // }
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