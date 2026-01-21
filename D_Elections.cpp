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

#define all(x) (x).begin() + 1, (x).end()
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
     for (int i = 0; i < (int)sz(v); i++)
          cout << v[i] << ' ';
     cout << endl;
}

void solve()
{
     int n, c;
     cin >> n >> c;
     vi a(n);
     // vector<pii> b(n + 1);
     int mx = 0;
     int jdx = 0;
     for (int i = 0; i < n; i++)
     {
          cin >> a[i];
          if (mx < a[i])
               mx = max(mx, a[i]), jdx = i;
     }

     a[0] += c;
     if (a[0] >= mx)
          mx = max(mx, a[0]), jdx = 0;
     vi ans(n, 0);
     vi pref(n);
     ll sum = 0;
     for (int i = 0; i < n; i++)
     {
          sum += a[i];
          if (i == jdx)
          {
               cout << 0 << ' ';
               continue;
          }
          if (mx > sum)
          {
               cout << i + 1 << ' ';
          }
          else
          {
               cout << i << ' ';
          }
          // int j = 0;
          // int k = pref[i];
          // int op = i;
          // while (j <= i)
          // {
          //      k += a[j];
          //      op++;
          // }
          // if (k >= mx)
          // {
          //      // if (k == mx)
          //      // if (i < jdx)
          //      //      ans[i] = op;
          //      // else
          //      //      ans[i] = op + 1;
          //      // else if (k > mx)
          //      ans[i] = op;
          //      continue;
          // }
          // ans[i] = op + 1;
          // // int j = n - 1;
          // while (k < a[i])
          //      k += a[j], j--, k++;

          // if (k == mx)
          //      if (i < jdx)
          //           ans[i] = op;
          //      else
          //           ans[i] = op + 1;
          // else if (k > mx)
          //      ans[i] = op;
     }
     cout << endl;
     // vi num(
     // sort(all(b));
     // sort(all(a));
     // for (int i = 1; i <= n - 1; i++)
     // {
     //      auto [fan, idx] = b[i];
     //      if (i == 1)
     //      {
     //           int h = c + fan;
     //           if (h >= mx)
     //           {
     //                ans[i] = 0;
     //           }
     //           else
     //           {
     //                while (h >= mx)
     //                {

     //                }
     //           }
     //           continue;
     //      }
     //      // int h = 0;
     //      // int k = 0;
     //      // int j = 1;
     //      // while (j < i)
     //      //      h += b[j].first, j++, k++;
     //      // h += c;

     //      // j = n;
     //      // while (mx > h)
     //      // {
     //      //      h += b[j].first;
     //      //      k++;
     //      //      j--;
     //      // }

     //      // ans[idx] = k;

     //      // if (h == mx)
     //      // {
     //      //      if (idx > jdx)
     //      //      {
     //      //           ans[idx] = k + 1;
     //      //      }
     //      //      else
     //      //      {
     //      //           ans[idx] = k;
     //      //      }
     //      // }
     //      // j = n;
     //      // while (fan + h < mx)
     //      // {
     //      // }
     //      // if (h + c > mx)
     //      //      ans[idx] = j;
     //      // else if (h + c < mx)
     //      //      ans[idx] = j + 1;
     //      // else
     //      // {
     //      //      if (jdx > idx)
     //      //           ans[idx] = j;
     //      //      else
     //      //           ans[idx] = j + 1;
     //      // }
     // }

     // ans[n] = j - 1;
     // print(ans);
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