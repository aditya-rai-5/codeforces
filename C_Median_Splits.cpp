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

class SegmentTree
{
private:
     int n;
     vector<long long> tree;

     void build(const vector<int> &a, int v, int tl, int tr)
     {
          if (tl == tr)
          {
               tree[v] = a[tl];
          }
          else
          {
               int tm = (tl + tr) / 2;
               build(a, 2 * v, tl, tm);
               build(a, 2 * v + 1, tm + 1, tr);
               tree[v] = min(tree[2 * v], tree[2 * v + 1]);
          }
     }

     // void update(int v, int tl, int tr, int pos, int new_val)
     // {
     //      if (tl == tr)
     //      {
     //           tree[v] = new_val;
     //      }
     //      else
     //      {
     //           int tm = (tl + tr) / 2;
     //           if (pos <= tm)
     //                update(2 * v, tl, tm, pos, new_val);
     //           else
     //                update(2 * v + 1, tm + 1, tr, pos, new_val);
     //           tree[v] = tree[2 * v] + tree[2 * v + 1];
     //      }
     // }

     long long query(int v, int tl, int tr, int l, int r)
     {
          if (l > r)
               return 0;
          if (l == tl && r == tr)
               return tree[v];
          int tm = (tl + tr) / 2;
          return min(query(2 * v, tl, tm, l, min(r, tm)), query(2 * v + 1, tm + 1, tr, max(l, tm + 1), r));
     }

public:
     SegmentTree(const vector<int> &a)
     {
          n = a.size();
          tree.assign(4 * n, 0);
          build(a, 1, 0, n - 1);
     }

     // void update(int pos, int new_val)
     // {
     //      update(1, 0, n - 1, pos, new_val);
     // }

     long long query(int l, int r)
     {
          return query(1, 0, n - 1, l, r);
     }
};
int ans;
int n, k;

void solve()
{
     ans = 0;
     cin >> n >> k;
     vi a(n);
     read(a);

     for (int i = 0; i < n; i++)
          a[i] = (a[i] <= k ? 1 : -1);
     // if (a[i] < k)
     //      b[i] = -1;
     // if (a[i] > k)
     //      b[i] = 1;
     // if (a[i] == k)
     //      b[i] = 0;

     // print(b);
     // int sum = accumulate(all(b), 0);
     // cout << sum << endl;

     // vector<int> pref(n + 1, 0);
     // // vector<int> pref(n + 1, 0);
     // for (int i = 0; i < n; i++)
     //      pref[i + 1] = pref[i] + b[i];
     // reverse(all(b));
     // vector<int> suf(n + 1, 0);
     // for (int i = 0; i < n; i++)
     //      suf[i + 1] = suf[i] + b[i];
     vi suf(n, 0);
     suf[n - 1] = a[n - 1];
     for (int i = n - 2; i >= 0; i--)
          suf[i] = suf[i + 1] + a[i];

     vi suf_min(n, 0);
     suf_min[n - 1] = suf[n - 1];
     for (int i = n - 2; i >= 0; i--)
          suf_min[i] = min(suf[i], suf_min[i + 1]);

     // vector<int> suf_pref_min(n + 1, 0);
     // suf_pref_min[n] = pref[n];
     // for (int i = n - 1; i >= 0; i--)
     //      suf_pref_min[i] = min(suf_pref_min[i + 1], pref[i]);

     // for (int i = 1; i < n; i++)
     // {
     //      int x = pref[i];
     //      int y = suf_pref_min[i + 1];
     // }
     int sum = 0;
     for (int i = 0; i + 2 < n; i++)
     {
          sum += a[i];
          if (sum < 0)
               continue;
          if (suf[i + 1] >= suf_min[i + 2])
          {
               YES;
               return;
          }
     }
     int k1 = -1, k2 = -1;

     sum = 0;
     for (int i = 0; i < n; i++)
     {
          sum += a[i];
          if (sum >= 0)
          {
               k1 = i;
               break;
          }
     }
     sum = 0;
     for (int i = n - 1; i >= 0; i--)
     {
          sum += a[i];
          if (sum >= 0)
          {
               k2 = i;
               break;
          }
     }

     if (k1 != -1 && k2 != -1 && k2 > k1 + 1)
     {
          YES;
          return;
     }

     reverse(all(a));
     // vi suf(n, 0);
     suf[n - 1] = a[n - 1];
     for (int i = n - 2; i >= 0; i--)
          suf[i] = suf[i + 1] + a[i];

     // vi suf_min(n, 0);
     suf_min[n - 1] = suf[n - 1];
     for (int i = n - 2; i >= 0; i--)
          suf_min[i] = min(suf[i], suf_min[i + 1]);

     // vector<int> suf_pref_min(n + 1, 0);
     // suf_pref_min[n] = pref[n];
     // for (int i = n - 1; i >= 0; i--)
     //      suf_pref_min[i] = min(suf_pref_min[i + 1], pref[i]);

     // for (int i = 1; i < n; i++)
     // {
     //      int x = pref[i];
     //      int y = suf_pref_min[i + 1];
     // }
     sum = 0;
     for (int i = 0; i + 2 < n; i++)
     {
          sum += a[i];
          if (sum < 0)
               continue;
          if (suf[i + 1] >= suf_min[i + 2])
          {
               YES;
               return;
          }
     }

     // for (int i = 1; i < n - 1; i++)
     // {
     //      int s1 = pref[i];
     //      for (int j = i + 1; j < n; j++)
     //      {
     //           int s2 = pref[j] - pref[i];
     //           int s3 = pref[n] - pref[j];

     //           int m1 = (s1 <= 0 ? -1 : 1);
     //           int m2 = (s2 <= 0 ? -1 : 1);
     //           int m3 = (s3 <= 0 ? -1 : 1);

     //           if (m1 + m2 + m3 <= -1)
     //           {
     //                YES;
     //                return;
     //           }
     //      }
     // }
     // vector<int> suf_max(n + 1);
     // suf_max[n] = pref[n];
     // for (int i = n - 1; i >= 0; i--)
     // {
     //      suf_max[i] = max(suf_max[i + 1], pref[i]);
     // }

     // SegmentTree st(pref);

     // for (int i = 0; i < n; i++)
     // {
     //      int s1 = pref[i];

     //      if (s1 <= 0)
     //      {
     //           if (st.query(i + 1, n - 1) <= s1 || suf_max[i + 1] >= pref[n])
     //           {
     //                cout << "YES" << endl;
     //                return;
     //           }
     //      }
     //      else
     //      {
     //           long long min_p = st.query(i + 1, n - 1);
     //           if (min_p <= s1 && suf_max[i + 1] >= pref[n])
     //           {
     //                cout << "YES" << endl;
     //                return;
     //           }
     //      }
     // }

     // for (int i = 1; i + 1 < n; i++)
     // {
     //      int x = st1.query(0, i - 1);
     //      int y = st2.query(i + 1, n);
     //      if ()
     // }

     // int sum3 = sum;
     // int sum1 = 0;
     // for (int i = 0; i < n; i++)
     // {
     //      sum1 += b[i];
     //      // sum3 -= b[i];
     //      int sum2 = 0;
     //      // int s3=sum3;
     //      for (int j = i + 1; j < n; j++)
     //      {
     //           sum2 += b[j];
     //           int sum3 = sum - sum1 - sum2;
     //           int med = (sum3 <= 0 ? -1 : 1) + (sum2 <= 0 ? -1 : 1) + (sum1 <= 0 ? -1 : 1);
     //           if (med <= 0)
     //           {
     //                YES;
     //                return;
     //           }
     //      }
     // }
     NO;
     // SegmentTree tree(b);

     // vi pref(n, 0);
     // pref[0] = b[0];
     // for (int i = 0; i < n; i++)
     // {

     // }
     //      int ans = 0;
     // for (int i = 0; i < n; i++)
     // {
     //      ans += b[i];
     //      if (i % 2 == 0)
     //      {
     //           if (ans < 0)
     //           {
     //           }
     //      }
     // }
     // vi pref(n + 1, 0), suf(n + 1, 0);
     // pref[0] = (a[0] > k ? -1 : 1);
     // for (int i = 1; i < n; i++)
     // {
     //      if (a[i] <= k)
     //      {
     //           pref[i] = pref[i - 1] + 1;
     //      }
     //      else
     //           pref[i] = pref[i - 1] - 1;
     // }

     // for (int i = n; i > 0; i--)
     // {
     //      if (a[i - 1] <= k)
     //           suf[i - 1] = suf[i] + 1;
     //      else
     //           suf[i - 1] = suf[i] - 1;
     // }

     // vi g_suf(n, 0);
     // for (int i = 0; i < n; i++)
     // {
     //      g_suf[i] = (suf[i] > 0);
     // }

     // for (int i = n - 2; i >= 0; i--)
     // {
     //      g_suf[i] |= g_suf[i + 1];
     // }

     // for (int i = 0; i < n - 2; i++)
     // {
     //      if (g_suf[i] && pref[i])
     //      {
     //           YES;
     //           return;
     //      }
     // }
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