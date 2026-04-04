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

int n, k;
vi a;

bool f(int mid)
{
     int op = 0;
     set<int> st;
     int idx = mid;
     for (int i = 1; i <= n; i++)
     {
          if (i <= mid)
          {
               st.insert(a[i]);
          }
          else
          {
               st.erase(a[i - mid - 1]);
               if (st.count(a[i]))
               {
                    idx = i;
                    st.insert(a[i]);
               }
               else if (i - idx > mid)
               {
                    op++;
                    idx = i;
               }
          }
     }

     if (idx == n && op <= 1)
     {
          return true;
     }
     return false;
}

void solve()
{
     cin >> n >> k;
     a.resize(n + 1);
     for (int i = 1; i <= n; i++)
          cin >> a[i];

     vi2 freq(k + 1, {0});
     for (int i = 1; i <= n; i++)
     {
          freq[a[i]].pb(i);
     }

     int ans = INT_MAX;
     for (auto arr : freq)
     {
          arr.push_back(n + 1);

          int m = sz(arr);
          int idx = 0;
          int mx = -1;
          for (int i = 1; i < m; i++)
          {
               if (arr[i] - arr[i - 1] > mx)
               {
                    mx = max(arr[i] - arr[i - 1], mx);
                    idx = i;
               }
          }

          // cout << idx << endl;
          // print(arr);

          int sub = 0;
          vi pref(m + 2, 0);
          for (int i = 1; i < m; i++)
          {
               if (i == idx)
               {
                    // int f = arr[i];
                    // int g = arr[i - 1];
                    // // pref[i] = ;
                    int q = (arr[i] - arr[i - 1] - 1) / 2;
                    // cout << arr[i] - arr[i - 1] << " " << i << endl;
                    sub = max(sub, q);
               }
               else
               {
                    sub = max(sub, arr[i] - arr[i - 1] - 1);
                    pref[i] = arr[i] - arr[i - 1] - 1;
               }
          }

          ans = min(ans, sub);
     }
     // print(arr);
     // cout << ans << endl;
     // sort(all(pref));
     // print(pref);
     // int mx = pref[sz(pref) - 1];
     // int sec_mx = pref[sz(pref) - 2];
     // int new_mx = mx / 2;
     // int sub = max(new_mx, sec_mx);
     // cout << new_mx << ' ' << sec_mx << ' ' << sub << ' ';
     // ans = min(ans, sub);
     // vi pref(sz(arr) + 2, 0);
     // if (sz(arr) > 0)
     // {
     //      pref[1] = arr[0];
     // }
     // for (int i = 1; i < sz(arr); i++)
     // {
     //      pref[i + 1] = arr[i] - arr[i - 1] - 1;
     // }
     // if (sz(arr) > 1)
     //      pref[sz(arr) + 1] = n - arr[sz(arr) - 1];
     // ll ans = 1;

     // int st = 0;
     // int end = n;

     // while (end >= st)
     // {
     //      int mid = (end + st) / 2;
     //      if (f(mid))
     //      {
     //           ans = mid;
     //           end = mid - 1;
     //      }
     //      else
     //      {
     //           st = mid + 1;
     //      }
     // }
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