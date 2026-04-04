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

string s;

void binary(int n)
{
     while (n > 0)
     {
          s.pb(n % 2 + '0');
          n /= 2;
     }
     // reverse(all(s));
}
// ll ans = 0;
// for (int i = m - 1; i >= 0; i--)
// {
//      if (s[i] == '0')
//           continue;

//      int cnt = one;
//      string cur = s;
//      int sub = 0;
//      for (int j = i; j >= 0;)
//      {
//           while (j >= 0 && cur[j] == '1')
//                j--, one--;
//           cur[j] = '1';
//      }
// }

// int iter = min<int>(k, 31);
// for (int i = 0; i < iter; i++)
// {
//      string cur = s;
//      for (int j = m - 1; j >= 0; j--)
//      {
//      }
// }

void solve()
{
     ll n, k;
     cin >> n >> k;
     s = "";
     binary(n);
     // cout << s << '\n';
     s.pb('0');
     s.pb('0');
     int m = sz(s);

     int one = 0;
     // int switch_ = 0;
     for (int i = 0; i < m; i++)
     {
          if (s[i] == '1')
               one++;
          // if (s[i] != s[i + 1])
          //      switch_++;
     }
     // one += (s[m - 1] == '1' ? 1 : 0);
     if (one == 1)
     {
          cout << k << endl;
          return;
     }

     if (m <= k)
     {
          string cur = s;
          ll ans = 0;
          for (int i = m - 1; i >= 0;)
          {
               if (cur[i] == '1')
               {
                    while (i >= 0 && cur[i] == '1')
                    {
                         i--;
                         ans++;
                    }
                    if (i >= 0)
                         cur[i] = '1';
               }
               else
                    i--, ans++;
               k--;
          }

          ans += k;

          cout << ans << endl;
          return;
     }

     vector<vi2> dp(m + 1, vi2(k + 1, vi(2, 1e9)));

     dp[0][0][0] = 0;
     for (int i = 0; i < m; i++)
     {
          for (int j = 0; j <= k; j++)
          {
               for (int l = 0; l <= 1; l++)
               {
                    int val = s[i] - '0';

                    int sum0 = val + l;
                    int nc0 = sum0 / 2;
                    dp[i + 1][j][nc0] = min(dp[i + 1][j][nc0], dp[i][j][l] + (sum0 % 2));

                    if (j + 1 <= k)
                    {
                         int sum1 = val + l + 1;
                         int nc1 = sum1 / 2;
                         dp[i + 1][j + 1][nc1] = min(dp[i + 1][j + 1][nc1], dp[i][j][l] + (sum1 % 2));
                    }
               }
          }
     }

     int r = INT_MAX;
     for (int i = 0; i <= k; i++)
          r = min(r, dp[m][i][0]);

     cout << k + one - r << endl;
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