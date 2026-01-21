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

// int n;
// vi2 sparseTable(vi &a)
// {
//      vi2 table(n + 1, vi(log2(n) + 1));

//      for (int i = 0; i < n; i++)
//           table[i][0] = a[i];

//      for (int i = 1; (1 << i) <= n; i++)
//      {
//           for (int j = 0; j + (1 << i) <= n; j++)
//           {
//                table[j][i] = table[j][i - 1] + table[j + (1 << (i - 1))][i - 1];
//           }
//      }
//      return table;
// }

// void solve()
// {
//      cin >> n;
//      vi a(n);
//      for (int x : a)
//           cin >> x;
//      vi2 table = sparseTable(a);
// }

void solve()
{
     int n, k;
     cin >> n >> k;
     vi a(n + 1);
     for (int i = 1; i <= n; i++)
          cin >> a[i];

     ll idx = 0;
     ll sum = 0;
     map<ll, vi> mp;
     for (int i = 1; i <= k; i++)
     {
          idx = 1;
          sum += a[i];
     }

     // vi b(a.begin()+1)
     ll mxSum = sum;
     mp[sum].pb(idx);
     vector<pll> h(2);
     h[0] = {idx, mxSum};
     int l = 0;
     for (int i = k + 1; i <= n; i++)
     {
          // ll cur = sum;
          sum -= a[i - k];
          sum += a[i];
          mp[sum].pb(idx);
          if (sum > mxSum)
          {
               idx = i;
               mxSum = sum;
               h[(l + 1) % 2] = {idx, mxSum};
               i++;
          }
     }

     sort(all(h));
     if (h[0].first + k > h[1].first)
     {
          cout << h[0].first + 1 << ' ' << h[1].first + 1 << endl;
          return;
     }

     cout << h[0].first + 1 << ' ' << h[0].first + k << endl;

     // cout << idx << ' ';

     // vi b;
     // for (int i = 1; i < idx; i++)
     // {
     //      b.pb(a[i]);
     // }

     // vi c;
     // for(int i=idx+k;i<=n;i++){
     //      c.pb(a[i]);
     // }

     // print(b);
     // print(c);
     sum = 0;
     mxSum = 0;
     idx = 0;
     // print(b);

     // if()
     // for(int i=0;i<k;i++){
     //      sum+=a[i];
     // }
     // mxSum=a[i];
     // for (int i = 1; i <= k; i++)
     // {
     //      sum += a[i];
     //      idx = 1;
     // }
     // mxSum = sum;
     // for (int i = k + 1; i <= n;)
     // {
     //      if (idx == i)
     //      {
     //           i += k;
     //           sum = 0;
     //           continue;
     //      }
     //      sum -= a[i - k];
     //      sum += a[i];
     //      if (mxSum < sum)
     //      {
     //           mxSum = sum;
     //           idx = i;
     //      }
     //      i++;
     // }

     cout << idx << ' ';
}
int main()
{
     fast_io();
     int t = 1;
     // cin >> t;
     while (t--)
          solve();
     return 0;
}