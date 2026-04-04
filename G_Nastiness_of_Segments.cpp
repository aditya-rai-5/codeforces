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

struct SegTree
{
private:
     int n;
     vector<long long> seg;
     const long long INF = (long long)1e18;

     void init(int _n)
     {
          n = _n;
          seg.assign(4 * n, INF);
     }

     void build(int idx, int l, int r, const vector<long long> &a)
     {
          if (l == r)
          {
               seg[idx] = a[l];
               return;
          }
          int mid = (l + r) >> 1;
          build(idx << 1, l, mid, a);
          build(idx << 1 | 1, mid + 1, r, a);
          seg[idx] = min(seg[idx << 1], seg[idx << 1 | 1]);
     }

     long long query(int idx, int l, int r, int ql, int qr)
     {
          if (qr < l || r < ql)
               return INF;
          if (ql <= l && r <= qr)
               return seg[idx];
          int mid = (l + r) >> 1;
          return min(
              query(idx << 1, l, mid, ql, qr),
              query(idx << 1 | 1, mid + 1, r, ql, qr));
     }

     void update(int idx, int l, int r, int pos, long long val)
     {
          if (l == r)
          {
               seg[idx] = val;
               return;
          }
          int mid = (l + r) >> 1;
          if (pos <= mid)
               update(idx << 1, l, mid, pos, val);
          else
               update(idx << 1 | 1, mid + 1, r, pos, val);
          seg[idx] = min(seg[idx << 1], seg[idx << 1 | 1]);
     }

public:
     SegTree(int _n = 0)
     {
          init(_n);
     }

     void build(const vector<long long> &a)
     {
          build(1, 0, n - 1, a);
     }

     long long query(int l, int r)
     {
          return query(1, 0, n - 1, l, r);
     }

     void update(int pos, long long val)
     {
          update(1, 0, n - 1, pos, val);
     }
};

void solve()
{
     int n, q;
     cin >> n >> q;
     vll a(n);
     read(a);
     SegTree seg(n);
     seg.build(a);
     while (q--)
     {
          int idx;
          cin >> idx;
          if (idx == 1)
          {
               int i, x;
               cin >> i >> x;
               seg.update(i - 1, x);
          }
          // nasty query
          else
          {
               int l, r;
               cin >> l >> r;
               l--, r--;

               // int st = l, end = r;
               // int result;
               // bool ok = false;

               // while (st <= end)
               // {
               //      int mid = (st + end) / 2;

               //      if (seg.query(st, mid) >= (mid - st))
               //           ok = true,
               //           result = mid,
               //           st = mid + 1;
               //      else
               //           end = mid - 1;
               // }

               // if (ok && seg.query(st, result) == result - l)
               // {
               //      cout << 1 << endl;
               // }
               // else
               //      cout << 0 << endl;

               int st = 0;
               int end = r - l, result;
               bool ok = false;
               while (st <= end)
               {
                    int mid = (st + end) / 2;
                    if (seg.query(l, l + mid) >= mid)
                    {
                         result = mid;
                         ok = true;
                         st = mid + 1;
                    }
                    else
                         end = mid - 1;
               }

               if (ok && seg.query(l, l + result) == result)
                    cout << 1 << endl;
               else
                    cout << 0 << endl;
          }
     }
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