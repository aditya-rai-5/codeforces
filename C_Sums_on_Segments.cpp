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
     int n;
     cin >> n;
     vi a(n);
     // read(a);
     int idx = -1;
     for (int i = 0; i < n; i++)
     {
          cin >> a[i];
          if (abs(a[i]) != 1)
          {
               idx = i;
          }
     }
     set<int> st;
     st.insert(0);

     ll max_p = 0, max_n = 0;
     ll p_sum = 0;
     ll n_sum = 0;
     // int p = a[0] == -1 ? 0 : 1;

     if (idx == -1)
     {
          for (int i = 0; i < n;)
          {
               while (i < n && a[i] == -1)
               {
                    i++;
                    n_sum--;
                    p_sum = max<ll>(0, p_sum - 1);
               }
               max_p = max(p_sum, max_p);
               max_n = min(n_sum, max_n);
               while (i < n && a[i] == 1)
               {
                    i++;
                    p_sum++;
                    n_sum = min<ll>(0, n_sum + 1);
               }
               max_p = max(p_sum, max_p);
               max_n = min(n_sum, max_n);
          }

          cout << p_sum - n_sum + 1 << '\n';

          for (int i = n_sum; i <= p_sum; i++)
          {
               cout << i << ' ';
          }
          cout << endl;
          return;
     }
     for (int i = 0; i < idx;)
     {
          while (i < idx && a[i] == -1)
          {
               i++;
               n_sum--;
               p_sum = max<ll>(0, p_sum - 1);
          }
          max_p = max(p_sum, max_p);
          max_n = min(n_sum, max_n);
          while (i < idx && a[i] == 1)
          {
               i++;
               p_sum++;
               n_sum = min<ll>(0, n_sum + 1);
          }
          max_p = max(p_sum, max_p);
          max_n = min(n_sum, max_n);
     }

     for (int i = n_sum; i <= p_sum; i++)
     {
          st.insert(i + a[idx]);
     }

     for (int i = n - 1; i > idx;)
     {
          while (i > idx && a[i] == -1)
          {
               i--;
               n_sum--;
               p_sum = max<ll>(0, p_sum - 1);
          }
          max_p = max(p_sum, max_p);
          max_n = min(n_sum, max_n);
          while (i > idx && a[i] == 1)
          {
               i--;
               p_sum++;
               n_sum = min<ll>(0, n_sum + 1);
          }
          max_p = max(p_sum, max_p);
          max_n = min(n_sum, max_n);
     }

     for (int i = n_sum; i <= p_sum; i++)
     {
          st.insert(i + a[idx]);
     }
     for (int i = max_n; i <= max_p; i++)
     {
          st.insert(i);
     }
     cout << st.size() << endl;
     for (auto it : st)
     {
          cout << it << ' ';
     }

     cout << endl;
}

void solve1()
{
     int n;
     cin >> n;
     vi a(n);

     int idx = -1;
     for (int i = 0; i < n; i++)
     {
          cin >> a[i];
          if (abs(a[i]) != 1)
               idx = i;
     }

     set<ll> st;
     st.insert(0);

     ll max_p = 0, max_n = 0;
     ll p_sum = 0, n_sum = 0;

     if (idx == -1)
     {
          for (int i = 0; i < n;)
          {
               while (i < n && a[i] == -1)
               {
                    i++;
                    n_sum--;
                    p_sum = max<ll>(0, p_sum - 1);
               }
               max_p = max<ll>(max_p, p_sum);
               max_n = min<ll>(max_n, n_sum);

               while (i < n && a[i] == 1)
               {
                    i++;
                    p_sum++;
                    n_sum = min<ll>(0, n_sum + 1);
               }
               max_p = max<ll>(max_p, p_sum);
               max_n = min<ll>(max_n, n_sum);
          }

          cout << max_p - max_n + 1 << endl;
          for (int i = max_n; i <= max_p; i++)
               cout << i << " ";
          cout << endl;
          return;
     }

     for (int i = 0; i < idx;)
     {
          while (i < idx && a[i] == -1)
          {
               i++;
               n_sum--;
               p_sum = max<ll>(0, p_sum - 1);
          }
          max_p = max(max_p, p_sum);
          max_n = min(max_n, n_sum);

          while (i < idx && a[i] == 1)
          {
               i++;
               p_sum++;
               n_sum = min<ll>(0, n_sum + 1);
          }
          max_p = max(max_p, p_sum);
          max_n = min(max_n, n_sum);
     }

     ll left_mx_p = max_p, left_mx_n = max_n;

     ll suf = 0, suf_max = 0, suf_min = 0;
     for (int i = idx - 1; i >= 0; i--)
     {
          suf += a[i];
          suf_max = max(suf_max, suf);
          suf_min = min(suf_min, suf);
     }

     max_p = max_n = p_sum = n_sum = 0;

     for (int i = idx + 1; i < n;)
     {
          while (i < n && a[i] == -1)
          {
               i++;
               n_sum--;
               p_sum = max<ll>(0, p_sum - 1);
          }
          max_p = max(max_p, p_sum);
          max_n = min(max_n, n_sum);

          while (i < n && a[i] == 1)
          {
               i++;
               p_sum++;
               n_sum = min<ll>(0, n_sum + 1);
          }
          max_p = max(max_p, p_sum);
          max_n = min(max_n, n_sum);
     }

     ll right_mx_p = max_p, right_mx_n = max_n;

     ll pre = 0, pre_max = 0, pre_min = 0;
     for (int i = idx + 1; i < n; i++)
     {
          pre += a[i];
          pre_max = max<ll>(pre_max, pre);
          pre_min = min<ll>(pre_min, pre);
     }

     for (ll i = left_mx_n; i <= left_mx_p; i++)
          st.insert(i);
     for (ll i = right_mx_n; i <= right_mx_p; i++)
          st.insert(i);

     ll low = a[idx] + suf_min + pre_min;
     ll high = a[idx] + suf_max + pre_max;

     for (ll i = low; i <= high; i++)
          st.insert(i);

     cout << st.size() << endl;
     for (auto x : st)
          cout << x << " ";
     cout << endl;
}

int main()
{
     fast_io();
     int t = 1;
     cin >> t;
     while (t--)
          solve1();
     return 0;
}