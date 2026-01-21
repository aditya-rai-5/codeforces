#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

template <typename T>
using ordered_set =
    tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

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
const int MOD = 998244353;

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
     int n, q;
     cin >> n >> q;
     vll a(n + 1, 0), b(n + 1, 0), c(n + 1, 0), d(n + 1, 0);
     // ordered_set<pll> st;
     for (int i = 1; i <= n; i++)
     {
          ll x;
          cin >> x;
          a[i] = x;
          c[i] = x;
          // // a[i] = {i, x};
          // st.insert({x,i});
     }
     for (int i = 1; i <= n; i++)
     {
          ll x;
          cin >> x;
          b[i] = x;
          d[i] = x;
          // // a[i] = {i, x};
          // st.insert({x,i});
     }

     vll ans;
     ll mul = 1;
     sort(all(c));
     sort(all(d));
     for (int i = 1; i <= n; i++)
          mul = mod_mul(mul, min(c[i], d[i]));
     ans.pb(mul);
     while (q--)
     {
          int o, x;
          cin >> o >> x;
          if (o == 1)
          {
               int it = upper_bound(c.begin(), c.end(), a[x]) - c.begin() - 1;
               if (c[it] < d[it])
                    mul = mod_mul(mod_mul(mul, mod_inv(c[it])), c[it] + 1);
               // c[it] += 1;
               // sort(all(c));
               a[x] += 1;
               c[it]++;
          }
          else
          {
               int it = upper_bound(d.begin(), d.end(), b[x]) - d.begin() - 1;
               if (d[it] < c[it])
                    mul = mod_mul(mod_mul(mul, mod_inv(d[it])), d[it] + 1);
               // c[it] += 1;
               // sort(all(c));
               b[x]++;
               d[it]++;
          }
          ans.pb(mul);
     }
     print(ans);
}

// void solve()
// {
//      int n, q;
//      cin >> n >> q;
//      vll a(n + 1, 0), b(n + 1, 0);
//      // read(a);
//      // read(b);
//      for (int i = 1; i <= n; i++)
//           cin >> a[i];
//      for (int i = 1; i <= n; i++)
//           cin >> b[i];
//      for(int )
//      map<int, pll> mp;
//      vll ans;
//      ll mul = 1;
//      sort(all(a));
//      sort(all(b));
//      for (int i = 1; i <= n; i++)
//      {
//           mp[i + 1] = {a[i], b[i]};
//           mul = mod_mul(mul, min(a[i], b[i]));
//      }

//      ans.pb(mul);
//      while (q--)
//      {
//           int o, x;
//           cin >> o >> x;

//           ll cur = 1;
//           if (o == 1)
//           {
//                // mul = mod_mul(mul, mod_inv(min(a[x], b[x])));
//                a[x] += 1;
//                int j = x;
//                while (j < n && a[j + 1] < a[j])
//                {
//                     swap(a[j + 1], a[j]);
//                     // mul = mod_mul(mul, min(a[j], b[j]));
//                     j++;
//                     // mul = mod_mul(mul, mod_inv(min(a[j], b[j])));
//                }
//                // mul = mod_mul(mul, min(a[j], b[j]));
//           }
//           else
//           {
//                // mul = mod_mul(mul, mod_inv(min(b[x], a[x])));
//                b[x] += 1;
//                int j = x;
//                while (j < n && b[j + 1] < b[j])
//                {
//                     swap(b[j + 1], b[j]);
//                     j++;
//                }
//                // mul = mod_mul(mul, min(a[j], b[j]));
//                // mul = mod_mul(mul, min(a[j], b[j]));
//           }
//           for (int i = 1; i <= n; i++)
//           {
//                cur = mod_mul(cur, min(a[i], b[i]));
//           }
//           ans.pb(cur);
//      }
//      print(ans);
// }

int main()
{
     fast_io();
     int t = 1;
     cin >> t;
     while (t--)
          solve();
     return 0;
}