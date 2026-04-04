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

     // map<char, int> mp;
     // for (char c : s)
     //      mp[c]++;
     int q;
     cin >> q;
     vi2 pos(k);
     for (int i = 0; i < n; i++)
          pos[s[i] - 'a'].pb(i);

     vi full(n, n);
     vi freq(k, 0);
     int dist = 0;
     int j = 0;

     for (int i = 0; i < n; i++)
     {
          while (j < n && dist < k)
          {
               int c = s[j] - 'a';
               if (freq[c] == 0)
                    dist++;
               freq[c]++;
               j++;
          }

          if (dist == k)
               full[i] = j - 1;

          int c = s[i] - 'a';
          freq[c]--;
          if (freq[c] == 0)
               dist--;
     }

     vi good(n + 1, 0);
     for (int i = n - 1; i >= 0; i--)
          if (full[i] == n)
               good[i] = 0;
          else
               good[i] = 1 + good[full[i] + 1];

     // map<char, int> mp;
     while (q--)
     {
          string a;
          cin >> a;
          // mp.clear();
          int m = sz(a);
          // int j = 0;
          // bool matched = false;

          // int j = 0;
          // int idx = -1;

          // int pos = 0;
          // for (char c : a)
          // {
          //      pos = nextPos[pos][c - 'a'] + 1;
          //      if (pos > n)
          //      {
          //           pos = -1;
          //           break;
          //      }
          // }

          // if (pos == -1)
          // {
          //      cout << 0 << endl;
          //      continue;
          // }

          // vector<bool> vis(k, false);
          // int cnt = 0, ans = 0;

          // for (int i = pos; i < n; i++)
          // {
          //      int c = s[i] - 'a';
          //      if (!vis[c])
          //      {
          //           vis[c] = true;
          //           cnt++;
          //      }
          //      if (cnt == k)
          //      {
          //           ans++;
          //           fill(vis.begin(), vis.end(), false);
          //           cnt = 0;
          //      }
          // }

          // cout << ans + 1 << endl;
          int cur = 0;
          bool ok = true;

          for (char ch : a)
          {
               int c = ch - 'a';
               auto &v = pos[c];
               auto it = lower_bound(all(v), cur);
               if (it == v.end())
               {
                    ok = false;
                    break;
               }
               cur = *it + 1;
          }

          if (!ok)
               cout << 0 << endl;
          else
               cout << good[cur] + 1 << endl;
          // int sub = INT_MAX;
          // for (int i = 0; i < k; i++)
          // {
          //      if (mp[i + 'a'] < sub)
          //      {
          //           sub = mp[i + 'a'];
          //      }
          // }

          // ans += sub;
          // cout << sub << endl;
     }

     // cout << ans << endl;
}

int main()
{
     fast_io();
     int t = 1;
     //     cin >> t;
     while (t--)
          solve();
     return 0;
}