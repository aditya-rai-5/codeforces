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
     int n, k;
     cin >> n >> k;
     string s;
     cin >> s;

     if (k >= 26)
     {
          cout << string(n, 'a') << endl;
          return;
     }

     if (s[0] - 'a' >= k)
     {
          char ch = s[0] - k;
          char t = s[0];
          // cout<<ch<<endl;
          for (int i = 0; i < n; i++)
          {
               if (s[i] >= ch && s[i] <= t)
               {
                    s[i] = ch;
               }
          }
          cout << s << endl;
          return;
     }

     char mx = s[0];
     int j = 0;
     for (int i = 0; i < n; i++)
     {
          if (s[i] - 'a' > k)
          {
               j = i;
               break;
          }
          mx = max(mx, s[i]);
     }
     // cout << mx << ' ' << j << endl;
     for (int i = 0; i < n; i++)
     {
          if (mx >= s[i])
          {
               s[i] = 'a';
          }
     }

     // cout << s << endl;
     char ch1 = s[j];
     char ch2 = s[j] - k + mx - 'a';
     if (s == string(n,'a'))
     {
          cout << s << endl;
          return;
     }
     for (int i = j; i < n; i++)
     {
          if (s[i] <= ch1)
          {
               s[i] = min(ch2, s[i]);
          }
     }
     // int st = 0;
     // while (k > 0)
     // {
     //      if (s[st] == 'a')
     //           continue;
     //      char ch = s[st];
     //      int need = ch - 'a';
     //      if(need>0)
     //      for (int i = st; i < n; i++)
     //      {
     //      }
     // }

     // for (int i = 0; i < n; i++)
     // {
     //      if (k <= 0)
     //           break;
     //      char ch = s[i];
     //      if (ch == 'a')
     //           continue;
     //      int need = s[i] - 'a';
     //      if(need>=k)
     //      for (int j = i; j < n; j++)
     //      {
     //           if (ch >= s[i])
     //           {
     //           }
     //      }
     // }
     // for (int i = 0; i < n; i++)
     // {
     //      if (k <= 0)
     //           break;
     //      int need = s[i] - 'a';
     //      if (need == 0)
     //           continue;
     //      if (need <= k)
     //      {
     //           for (int j = i; j < n; j++)
     //           {
     //                if (s[j] <= s[i])
     //                     s[j] = 'a';
     //           }
     //           k -= need;
     //      }
     //      else
     //      {
     //           char new_ch = s[i] - k;
     //           char ch = s[i];
     //           for (int j = i; j < n; j++)
     //           {
     //                if (s[j] <= ch)
     //                {
     //                     s[j] = min(new_ch, s[j]);
     //                }
     //           }
     //      }
     // }

     cout << s << endl;
     // char ch = s[0];
     // for (int i = 0; i < n; i++)
     // {
     //      if (ch <= s[0])
     //      {
     //           s[i] = 'a';
     //      }
     // }

     // cout << k << endl;
     // int h = 0;
     // for (int i = 0; i < n; i++)
     // {
     //      if (s[i] != 'a')
     //      {
     //           h = i;
     //           break;
     //      }
     // }
     // ch = s[h];
     // for (int i = 0; i < n; i++)
     // {
     //      if (s[i] <= ch && s[i] != 'a')
     //      {
     //           s[i] = ch - k - 1;
     //      }
     // }
     // cout << s << endl;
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