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

int n;
string s;
ll ans = 0;

vector<pii> a;

void operation(int st, int end, int mid, bool ok)
{
     int i = st, j = mid + 1;
     ll l_cnt = 0, l_sum = 0;

     vector<pii> p;
     while (i <= mid && j <= end)
     {
          if (ok)
          {
               if (a[i].second < a[j].second)
               {
                    l_cnt++;
                    l_sum += a[i].first;
                    p.pb(a[i++]);
               }
               else
               {
                    ans += (l_cnt * a[j].first - l_sum);
                    p.pb(a[j++]);

                    // j++;
               }
          }
          else
          {
               if (a[i].second <= a[j].second)
               {
                    l_cnt++;
                    l_sum += a[i].first;
                    // i++;
                    p.pb(a[i++]);
               }
               else
               {
                    ans += (l_cnt * a[j].first - l_sum);
                    p.pb(a[j++]);
               }
          }
     }

     while (j <= end)
     {
          ans += (l_cnt * a[j].first - l_sum);
          p.pb(a[j++]);
     }

     while (i <= mid)
     {
          p.pb(a[i++]);
     }

     for (int i = 0; i < sz(p); i++)
     {
          a[st + i] = p[i];
     }
}

void divide(int st, int end, bool ok)
{
     if (end <= st)
          return;
     int mid = (end + st) / 2;

     divide(st, mid, ok);
     divide(mid + 1, end, ok);

     operation(st, end, mid, ok);
}

void merge(bool ok)
{
     a.resize(n + 1);
     a[0] = {0, 0};
     int one = 0, zero = 0;
     for (int i = 0; i < n; i++)
     {
          if (s[i] == '0')
               zero++;
          else
               one++;

          if (ok)
               a[i + 1] = {zero, zero - one};
          else
               a[i + 1] = {one, one - zero};
     }

     divide(0, n, ok);
}

void solve()
{
     cin >> n >> s;
     ans = 0;
     // vi pref0(n + 1, 0), pref1(n + 1, 0);

     // for (int i = 0; i < n; i++)
     // {
     //      pref0[i + 1] = pref0[i];
     //      pref1[i + 1] = pref1[i];
     //      if (s[i] == '0')
     //           pref0[i + 1]++;
     //      else
     //           pref1[i + 1]++;
     // }

     // // brute force solution
     // for (int i = 1; i <= n; i++)
     // {
     //      for (int j = 0; j < i; j++)
     //      {
     //           int one = pref1[i] - pref1[j];
     //           int zero = pref0[i] - pref0[j];
     //           ans += max(zero, one);
     //      }
     // }

     // cout << ans << endl;

     // // ans = 0;
     // // int st = 0, end = n - 1, one = 0, zero = 0;
     // // divide(st, end, one, zero);

     ll result = 0;
     ans = 0;
     merge(false); // for zero
     result += ans;
     ans = 0;
     merge(true); // for one
     result += ans;
     cout << result << endl;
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
