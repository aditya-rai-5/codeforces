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

class SegTree
{
     int n;
     vector<long long> tree;

public:
     SegTree(int n)
     {
          this->n = n;
          tree.resize(4 * n, 0);
     }

     void build(int node, int l, int r, vector<long long> &a)
     {
          if (l == r)
          {
               tree[node] = a[l];
               return;
          }
          int mid = (l + r) / 2;
          build(2 * node, l, mid, a);
          build(2 * node + 1, mid + 1, r, a);
          tree[node] = tree[2 * node] + tree[2 * node + 1];
     }

     long long query(int node, int l, int r, int ql, int qr)
     {
          if (qr < l || r < ql)
               return 0; // neutral element for sum

          if (ql <= l && r <= qr)
               return tree[node];

          int mid = (l + r) / 2;
          return query(2 * node, l, mid, ql, qr) +
                 query(2 * node + 1, mid + 1, r, ql, qr);
     }

     void update(int node, int l, int r, int idx, long long val)
     {
          if (l == r)
          {
               tree[node] = val;
               return;
          }
          int mid = (l + r) / 2;
          if (idx <= mid)
               update(2 * node, l, mid, idx, val);
          else
               update(2 * node + 1, mid + 1, r, idx, val);

          tree[node] = tree[2 * node] + tree[2 * node + 1];
     }
};

void solve()
{
     int n;
     cin >> n;
     vll a(n);
     read(a);
     SegTree tree(n);
     tree.build(1, 0, n - 1, a);

     int q;
     cin >> q;
     while (q--)
     {
          ll l, u;
          cin >> l >> u;
          l--;
          int st = l;
          int end = n - 1;
          ll sub = l - 1;
          while (st <= end)
          {
               ll mid = (st + end) / 2;
               if (tree.query(1, 0, n - 1, l, mid) <= u)
               {
                    sub = mid;
                    st = mid + 1;
               }
               else
               {
                    end = mid - 1;
               }
          }

          auto gain = [&](int r) -> ll
          {
               if (r < l || r >= n)
                    return LLONG_MIN;
               ll K = tree.query(1, 0, n - 1, l, r);
               return K * u - K * (K - 1) / 2;
          };

          ll g1 = gain(sub);
          ll g2 = gain(sub + 1);

          if (g2 > g1)
               cout << sub + 2 << ' ';
          else
               cout << sub + 1 << ' ';
     }
     cout << endl;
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