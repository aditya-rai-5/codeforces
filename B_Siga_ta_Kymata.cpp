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
     int n;
     cin >> n;
     vi p(n);
     read(p);
     string x;
     cin >> x;
     // x = ' ' + x;
     string s = string(n, '0');
     // cout << s << endl;
     vector<pii> ans;
     int idx1, idxn;
     for (int i = 0; i < n; i++)
     {
          if (p[i] == 1)
               idx1 = i;
          if (p[i] == n)
               idxn = i;
     }

     if (x[idx1] == '1' || x[idxn] == '1' || x[0] == '1' || x[n - 1] == '1')
     {
          cout << -1 << endl;
          return;
     }

     cout << 5 << endl;
     cout << 1 << ' ' << idxn + 1 << endl;
     cout << 1 << ' ' << idx1 + 1 << endl;
     cout << min(idx1, idxn) + 1 << ' ' << max(idx1, idxn) + 1 << endl;
     cout << idxn + 1 << ' ' << n << endl;
     cout << idx1 + 1 << ' ' << n << endl;
     // if (x[idx1] == '1' || x[idxn] == 1)
     // {
     //      cout << -1 << endl;
     //      return;
     // }
     // ans.pb({min(idx1, idxn) + 1, max(idx1, idxn) + 1});
     // for (int i = min(idx1, idxn) + 1; i < max(idx1, idxn); i++)
     //      s[i] = '1';

     // if (idx1 < idxn)
     // {
     //      int mxidx = idx1;
     //      for (int i = idx1; i >= 0; i--)
     //      {
     //           if (p[i] > p[mxidx])
     //           {
     //                mxidx = i;
     //           }
     //      }
     //      ans.pb({mxidx + 1, idx1 + 1});
     //      for (int i = mxidx + 1; i < idx1; i++)
     //      {
     //           s[i] = '1';
     //      }

     //      int mnidx = idxn;
     //      for (int i = idxn; i < n; i++)
     //      {
     //           if (p[i] < p[mxidx])
     //                mxidx = i;
     //      }

     //      for (int i = idxn + 1; i < mnidx; i++)
     //           s[i] = '1';

     //      ans.pb({mxidx + 1, idxn + 1});

     //      int m1 = mxidx, m2 = mnidx;
     //      for (int i = mxidx; i >= 0; i--)
     //      {
     //           if (p[i] < p[m1])
     //                m1 = i;
     //      }

     //      for (int i = m1 + 1; i < mxidx; i++)
     //           s[i] = '1';

     //      ans.pb({m1 + 1, mxidx + 1});

     //      for (int i = mnidx; i < n; i++)
     //      {
     //           if (p[i] > p[m2])
     //                m2 = i;
     //      }
     //      for (int i = mnidx + 1; i < m2; i++)
     //           s[i] = '1';
     //      ans.pb({mnidx + 1, m2 + 1});
     // }
     // else
     // {
     //      // cout << "j";
     //      int mxidx = idx1;
     //      for (int i = idx1; i < n; i++)
     //           if (p[i] > p[mxidx])
     //                mxidx = i;
     //      for (int i = idx1 + 1; i < mxidx; i++)
     //           s[i] = '1';
     //      int mnidx = idxn;
     //      for (int i = idxn; i >= 0; i--)
     //           if (p[i] < p[mnidx])
     //                mnidx = i;
     //      for (int i = mnidx + 1; i < idxn; i++)
     //           s[i] = '1';
     //      ans.pb({mnidx + 1, idxn + 1});
     //      ans.pb({idx1 + 1, mxidx + 1});

     //      int m1 = mxidx, m2 = mnidx;
     //      for (int i = mxidx; i < n; i++)
     //           if (p[i] < p[m1])
     //                m1 = i;
     //      for (int i = mxidx + 1; i < m1; i++)
     //           s[i] = '1';
     //      for (int i = mnidx; i >= 0; i--)
     //           if (p[i] > p[m2])
     //                m2 = i;
     //      for (int i = m2 + 1; i < mnidx; i++)
     //           s[i] = '1';

     //      ans.pb({m2 + 1, mnidx + 1});
     //      ans.pb({mnidx + 1, m1 + 1});
     // }

     // for (int i = 0; i < n; i++)
     // {
     //      if (x[i] == '0')
     //           continue;
     //      if (x[i] != s[i])
     //      {
     //           cout << -1 << endl;
     //           return;
     //      }
     // }
     // cout << sz(ans) << endl;
     // for (auto p : ans)
     //      cout << p.first << ' ' << p.second << endl;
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