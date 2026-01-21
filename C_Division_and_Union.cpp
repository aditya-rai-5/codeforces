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
     int n;
     cin >> n;
     // vi freq(1e5 + 1, 0);
     struct data
     {
          /* data */ int f, s, idx;
     };

     vector<data> a;
     for (int i = 0; i < n; i++)
     {
          int l, r;
          cin >> l >> r;
          a.pb({l, r, i});
          // freq[l]++;
          // freq[r + 1]--;
     }

     // for (int i = 1; i < sz(freq); i++)
     // {
     //      freq[i] = freq[i - 1] + freq[i];
     //      if (freq[i] >= 3)
     //      {
     //           cout << -1 << endl;
     //           return;
     //      }
     // }

     // vi idx(n);
     // iota(all(idx), 0);
     // sort(idx.begin(), idx.end(), [&](int i, int j)
     //      {
     //           if (a[i].first != a[j].first)
     //                return a[i].first < a[j].first;
     //           return a[i].second > a[j].second; });

     sort(a.begin(), a.end(), [](const data &x, const data &y)
          {
          if (x.f != y.f)
               return x.f< y.f;
          return x.s > y.s; });
     vi ans(n, 0);
     // int last = 2;
     // for (int i = 0; i < n; i++)
     // {
     //      if (i + 1 < n && a[i].second >= a[i + 1].first)
     //      {
     //           int j = i;
     //           int mx = a[i].second;
     //           while (j + 1 < n && a[j + 1].first >= mx)
     //           {
     //                mx = max({mx, a[j++].second});
     //           }
     //           for (int k = i; k <= j; k++)
     //           {
     //                ans.pb(last % 2 + 1);
     //           }
     //           if (last == 1)
     //                last == 2;
     //           else
     //                last = 1;
     //           i = j;
     //      }
     //      else
     //      {
     //           if (last == 1)
     //           {
     //                ans.pb(2);
     //                last = 2;
     //           }
     //           else
     //           {
     //                ans.pb(1);
     //                last = 1;
     //           }
     //      }
     // }

     vll pre(n, 0);
     pre[0] = a[0].s;
     for (int i = 1; i < n; i++)
     {
          pre[i] = max<ll>(pre[i - 1], a[i].s);
     }

     int k = -1;
     for (int i = 1; i < n; i++)
     {
          if (a[i].f > pre[i - 1])
          {
               k = i;
               break;
          }
     }

     if (k == -1)
     {
          cout << -1 << endl;
          return;
     }
     for (int i = 0; i < k; i++)
     {
          ans[a[i].idx] = 1;
     }
     for (int j = k; j < n; j++)
          ans[a[j].idx] = 2;

     print(ans);
     // set<int> st(all(ans));
     // if (st.size() == 1)
     // {
     //      cout << -1 << endl;
     //      return;
     // }
     // for (int i = 0; i < n; i++)
     // {
     //      cout << ans[i] << ' ';
     // }
     // cout << endl;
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