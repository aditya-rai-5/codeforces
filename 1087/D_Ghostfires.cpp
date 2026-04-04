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
     vi a(3);
     read(a);

     vector<char> ch = {'R', 'G', 'B'};
     int mx = max_element(all(a)) - a.begin();

     ll rem = 0;
     for (int i = 0; i < 3; i++)
          if (i != mx)
               rem += a[i];

     a[mx] = min<ll>(a[mx], rem + 1);

     string ans = "";
     while (true)
     {
          int n = ans.size();
          int f1 = -1, f3 = -1, f2 = -1;
          if (n >= 1)
          {
               char c = ans[n - 1];
               if (c == 'R')
                    f1 = 0;
               else if (c == 'G')
                    f1 = 1;
               else
                    f1 = 2;
          }
          if (n >= 3)
          {
               char c = ans[n - 3];
               if (c == 'R')
                    f3 = 0;
               else if (c == 'G')
                    f3 = 1;
               else
                    f3 = 2;
          }
          if (n >= 2)
          {
               char c = ans[n - 2];
               if (c == 'R')
                    f2 = 0;
               else if (c == 'G')
                    f2 = 1;
               else
                    f2 = 2;
          }

          ll cur = -1;
          int sub = -1;
          for (int i = 0; i < 3; i++)
          {
               if (!a[i] || i == f1 || i == f3)
                    continue;
               if (a[i] > cur)
               {
                    cur = a[i];
                    sub = i;
               }
               else if (a[i] == cur)
                    if (i == f2)
                         sub = i;
          }
          if (sub == -1)
               break;
          ans += ch[sub];
          a[sub]--;
     }

     // print(a);
     // for (int i = 0; i < 9; i++)
     // {
     //      for (int j = 0; j < 3; j++)
     //      {
     //           if (a[j] > 0)
     //           {
     //                char c = ch[j];
     //                bool ok = true;
     //                if (ans.size() >= 1 || ans[ans.size() - 1] == c)
     //                {
     //                     ok = false;
     //                }
     //                if (ans.size() >= 3 || ans[ans.size() - 3] == c)
     //                {
     //                     ok = false;
     //                }
     //                if (ok)
     //                {
     //                     ans += c;
     //                     a[j]--;
     //                }
     //           }
     //      }
     // }
     cout << ans << "\n";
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