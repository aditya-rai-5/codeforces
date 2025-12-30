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
     ll h, w, xa, ya, xb, yb;
     cin >> h >> w >> xa >> ya >> xb >> yb;
     if (xa >= xb)
     {
          cout << "Draw" << endl;
          return;
     }
     ll dist = xb - xa;
     if (abs(ya - yb) < 1)
     {
          if (dist % 2 == 0)
          {
               cout << "Bob" << endl;
          }
          else
          {
               cout << "Alice" << endl;
          }
          return;
     }
     // if (dist % 2 == 0)
     // {
     //      // for bob wins
     //      if (ya == yb)
     //      {
     //           cout << "Bob\n";
     //           return;
     //      }
     //      ll moves = dist / 2;
     //      if (ya > yb)
     //      {
     //           ll z = ya + moves;
     //           ll s = yb + moves;
     //           if (s >= w)
     //           {
     //                cout << "Bob" << endl;
     //           }
     //           else
     //           {
     //                cout << "Draw" << endl;
     //           }
     //           return;
     //      }
     //      ll z = yb - moves;
     //      if (z <= 1)
     //      {
     //           cout << "Bob" << endl;
     //      }
     //      else
     //      {
     //           cout << "Draw" << endl;
     //      }
     //      return;
          // if (ya > yb)
          // {
          //      if (moves + ya <= h)
          //      {
          //           cout << "Draw" << endl;
          //           return;
          //      }
          //      dist -= (2 * (h - ya));
          //      ll remain = dist / 2;

          //      ll curr_a = yb - (h - ya);
          //      if (curr_a <= remain)
          //      {
          //           cout << "Bob" << endl;
          //      }
          //      cout << "Draw" << endl;
          //      return;
          // }
          // if (moves - ya <= 0)
          // {
          //      cout << "Draw" << endl;
          //      return;
          // }
          // dist -= 2 * ya;
          // ll curr_a = yb - ya;
          // ll remain = dist / 2;
          // if (remain >= curr_a)
          // {
          //      cout << "Bob" << endl;
          // }
          // else
          // {
          //      cout << "Draw" << endl;
          // }
          // return;
     // }

     int bl = max<ll>(1, yb - dist / 2);
     int br = min(w, yb + dist / 2);
     int al = max<ll>(1, ya - (dist + 1) / 2);
     int ar = min(w, ya + (dist + 1) / 2);

     if (dist % 2)
     {
          if (bl < al || br > ar)
               cout << "Draw\n";
          else
               cout << "Alice\n";
     }
     else
     {
          if (al < bl || ar > br)
               cout << "Draw\n";
          else
               cout << "Bob\n";
     }
     // // for alice win
     // if (ya == yb)
     // {
     //      cout << "Alice\n";
     //      return;
     // }
     // ll moves = dist / 2 + 1;
     // if (ya > yb)
     // {
     //      ll s = ya - moves;
     //      if (s <= 1)
     //      {
     //           cout << "Alice" << endl;
     //      }
     //      else
     //      {
     //           cout << "Draw" << endl;
     //      }
     //      return;
     // }
     // ll s = ya + moves;
     // if (s >= w)
     // {
     //      cout << "Alice" << endl;
     // }
     // else
     // {
     //      cout << "Draw" << endl;
     // }
     return;
     // if (ya > yb)
     // {
     //      if (dist % 2 == 0)
     //      {
     //           ll k = w - ya;
     //           dist = dist - 2 * k;
     //           ll p = w - yb + k;
     //           if (dist >= 2 * p)
     //           {
     //                cout << "Bob" << endl;
     //           }
     //           else
     //           {
     //                cout << "Draw" << endl;
     //           }
     //      }
     cout << "p" << endl;
     return;

     //      ll k = yb;
     //      dist = dist - 2 * k;
     //      ll p = ya - k;
     //      if (dist >= 2 * p)
     //      {
     //           cout << "Alice" << endl;
     //      }
     //      else
     //      {
     //           cout << "Draw" << endl;
     //      }
     // }
     // cout << "p" << endl;
     // return;
     // if (ya < yb)
     // {
     //      if (dist % 2 == 1)
     //      {
     //           ll k = w - ya;
     //           dist = dist - 2 * k;
     //           ll p = w - yb + k;
     //           if (dist >= 2 * p)
     //           {
     //                cout << "Bob" << endl;
     //           }
     //           else
     //           {
     //                cout << "Draw" << endl;
     //           }
     //      }

     //      ll k = yb;
     //      dist = dist - 2 * k;
     //      ll p = ya - k;
     //      if (dist >= 2 * p)
     //      {
     //           cout << "Alice" << endl;
     //      }
     //      else
     //      {
     //           cout << "Draw" << endl;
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