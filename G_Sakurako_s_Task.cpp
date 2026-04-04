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
     int n, k;
     cin >> n >> k;
     vi a(n);
     read(a);
     int g = 0;
     for (int i = 0; i < n; i++)
          g = gcd(g, a[i]);

     // sort(all(a));
     // int mn = INT_MAX;
     if (n == 1)
     {
          if (k > a[0])
          {
               cout << k << '\n';
               return;
          }
          cout << k - 1 << endl;
          return;
     }

     // vi b(n, 0);
     // for (int i = 1; i < n; i++)
     //      b[i] = b[i - 1] + g;
     // int ans = 0;
     // k--;
     // for (int i = 0; i < n; i++)
     // {
     //      if (k < g)
     //           break;
     //      k -= (g - 1);
     //      ans = b[i];
     // }
     // cout << k + ans << endl;
     ll cur = 0;
     ll mis = 0;

     ll gap = (n - 1) * (g - 1);

     if (k <= gap)
     {
          ll pass = (k - 1) / (g - 1);
          ll rem = (k - 1) % (g - 1) + 1;
          cout << (pass * g) + rem << endl;
     }
     else
          cout << (n - 1) * g + (k - gap) << endl;
     // for (int i = 0; i < n - 1; i++)
     // {
     //      if (a[i] == a[i + 1])
     //           continue;
     //      mn = min(a[i + 1] - a[i], mn);
     // }
     // bool mini = false;
     // if (mn >= *min_element(all(a)))
     // {
     //      mini = true;
     //      mn = min(mn, *min_element(all(a)));
     // }
     // // if(mn2)
     // if (mn == INT_MAX)
     // {
     //      cout << k + 1 << endl;
     //      return;
     // }
     // vi freq(mn, 0);
     // // int m = 0;
     // for (int i = 0; i < n; i++)
     // {
     //      freq[a[i] % mn]++;
     // }
     // int m = *max_element(all(freq));
     // freq[0]--;

     // int ans = -1;
     // sort(all(freq));
     // int cur = 0;
     // for (int i = 0; i < n; i++)
     // {
     // }
     // ans += (k - cur + 1);
     // cout << ans << endl;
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