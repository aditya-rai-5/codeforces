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
     ll n, m;
     cin >> n >> m;
     vector<pii> a;

     ll mx = 0, m2 = 0;
     for (int i = 0; i < n; i++)
     {
          int l;
          cin >> l;

          vi b(l);
          read(b);

          vector<bool> present(l + 2, false);

          for (int x : b)
          {
               if (x <= l + 1)
               {
                    present[x] = true;
               }
          }

          int mex = -1, second_mex = -1;

          for (int x = 0; x <= l + 1; x++)
          {
               if (!present[x])
               {
                    if (mex == -1)
                         mex = x;
                    else
                    {
                         second_mex = x;
                         break;
                    }
               }
          }

          m2 = max<ll>(m2, mex);
          mx = max<ll>(mx, mex);
          mx = max<ll>(mx, second_mex);
          a.pb({mex, second_mex});
     }

     // for (auto [x, y] : a)
     // {
     //      cout << x << ' ' << y << endl;
     // }
     set<ll> st;
     for (int i = 0; i < n; i++)
     {
          st.insert(a[i].first);
     }
     for (int i = 0; i < n; i++)
     {
          if (st.count(a[i].first))
               st.insert(a[i].second);
     }
     sort(all(a));

     map<ll, ll> mp;
     ll MAX = 0;
     for (auto [x, y] : a)
     {
          mp[x] = y;
          if (st.count(x))
          {
               MAX = max<ll>(MAX, y);
          }
          else
          {
               MAX = max<ll>(MAX, x);
          }
     }

     ll ans = 0;
     if (MAX >= m)
     {
          cout << (m + 1) * MAX << endl;
     }
     else
     {
          cout << MAX * (MAX+ 1) + ((m - (MAX + 1) + 1) * ((MAX + 1) + m)) / 2 << endl;
     }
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