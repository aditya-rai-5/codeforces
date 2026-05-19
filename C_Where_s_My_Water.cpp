#include <algorithm>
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
#define fr(a, b) for (int i = (a); i < (b); ++i)
#define fr1(i, a, b) for (int i = (a); i < (b); ++i)

void fast_io() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);
}

#ifdef LOCAL
template <typename T> void _print(T x) { cerr << x; }
template <typename T, typename V> void _print(pair<T, V> p) {
  cerr << '{' << p.fi << ',' << p.se << '}';
}
template <typename T> void _print(vector<T> v) {
  cerr << '[';
  for (auto &x : v) {
    _print(x);
    cerr << ' ';
  }
  cerr << ']';
}
#define debug(x)                                                               \
  cerr << #x << " = ";                                                         \
  _print(x);                                                                   \
  cerr << endl;
#else
#define debug(x)
#endif

const int INF = 1e9;
const ll LINF = 4e18;
const int MOD = 1000000007;

template <typename T> T gcd(T a, T b) { return b == 0 ? a : gcd(b, a % b); }
template <typename T> T lcm(T a, T b) { return a / gcd(a, b) * b; }

ll mod_add(ll a, ll b, ll m = MOD) { return (a % m + b % m + m) % m; }
ll mod_sub(ll a, ll b, ll m = MOD) { return (a % m - b % m + m) % m; }
ll mod_mul(ll a, ll b, ll m = MOD) { return (a % m * b % m) % m; }
ll mod_pow(ll a, ll b, ll m = MOD) {
  ll res = 1;
  a %= m;
  while (b) {
    if (b & 1)
      res = mod_mul(res, a, m);
    a = mod_mul(a, a, m);
    b >>= 1;
  }
  return res;
}
ll mod_inv(ll a, ll m = MOD) { return mod_pow(a, m - 2, m); }

struct Comb {
  vector<ll> fact, inv_fact;
  Comb(int n) {
    fact.resize(n + 1, 1);
    inv_fact.resize(n + 1, 1);
    for (int i = 2; i <= n; ++i)
      fact[i] = mod_mul(fact[i - 1], i);
    inv_fact[n] = mod_inv(fact[n]);
    for (int i = n; i >= 1; --i)
      inv_fact[i - 1] = mod_mul(inv_fact[i], i);
  }
  ll nCr(int n, int r) {
    if (r < 0 || r > n)
      return 0;
    return mod_mul(fact[n], mod_mul(inv_fact[r], inv_fact[n - r]));
  }
};

struct Sieve {
  vector<int> min_prime, primes;
  Sieve(int n) {
    min_prime.assign(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
      if (min_prime[i] == 0) {
        min_prime[i] = i;
        primes.push_back(i);
      }
      for (int p : primes) {
        if (p > min_prime[i] || (long long)i * p > n)
          break;
        min_prime[i * p] = p;
      }
    }
  }
  bool is_prime(int x) { return x > 1 && min_prime[x] == x; }
  vector<int> factorize(int x) {
    vector<int> res;
    while (x > 1) {
      res.push_back(min_prime[x]);
      x /= min_prime[x];
    }
    return res;
  }
};

#define YES cout << "YES\n"
#define NO cout << "NO\n"

template <typename T> void read(vector<T> &v, int start = 0) {
  for (int i = start; i < sz(v); ++i)
    cin >> v[i];
}
template <typename T> void print(const vector<T> &v, int start = 0) {
  for (int i = start; i < sz(v); ++i)
    cout << v[i] << ' ';
  cout << endl;
}

vector<ll> pre_great(vector<ll> &a) {
  int n = a.size();
  vll ans(n);
  ans[0] = a[0];
  for (int i = 1; i < n; i++) {
    ans[i] = max(ans[i - 1], a[i]);
  }
  return ans;
}

vector<ll> next_great(vector<ll> &a) {
  int n = a.size();
  vector<ll> ans(n);
  ans[n - 1] = a[n - 1];
  for (int i = n - 2; i >= 0; i--) {
    ans[i] = max(ans[i + 1], a[i]);
  }
  return ans;
}
ll trap(vll &a) {
  int n = a.size();
  if (n == 0)
    return 0;

  vector<ll> pre = pre_great(a);
  vector<ll> next = next_great(a);

  ll ans1 = 0;
  ll ans2 = 0;

  for (int i = 0; i < n; i++) {
    ll water_at_i = min(pre[i], next[i]) - a[i];

    if (water_at_i > 0) {
      ans2 += water_at_i;
    } else {
      ans1 = max(ans1, ans2);
      ans2 = 0;
    }
  }
  ans1 = max(ans1, ans2);
  return ans1;
}

void solve() {
  ll n, h;
  cin >> n >> h;
  vll a(n + 1);
  read(a, 1);

  //   ll ans = 0;
  vll water(n + 1, 0);
  fr(1, n + 1) {
    ll x = a[i];
    ll l = i, r = i + 1, l_max = a[i], r_max = a[i];
    ll k = 0;
    vll temp = a;
    while (l >= 1) {
      if (l_max > temp[l]) {
        k += h - l_max;
      } else {
        k += h - temp[l];
        l_max = temp[l];
      }
      temp[l] = max<ll>(0, l_max - temp[l]);
      l--;
    }
    // if (r < n) {
    //   r_max = a[i + 1];
    while (r <= n) {
      if (r_max > temp[r]) {
        k += h - r_max;
      } else {
        k += h - temp[r];
        r_max = temp[r];
      }
      temp[r] = max<ll>(0, r_max - temp[r]);
      r++;
    }
    // }
    water[i] = k;
    // ll mx = *max_element(all(temp));
    // fr1(j, 1, n + 1) { temp[j] = mx - temp[j]; }
    // ll left_wall =
    //     (i > 1) ? *max_element(temp.begin() + 1, temp.begin() + i) : 0;
    // ll right_wall =
    //     (i < n) ? *max_element(temp.begin() + i + 1, temp.begin() + n + 1) :
    //     0;
    // temp[0] = left_wall;
    // temp.pb(right_wall);
    // ll water_2 = trap(temp);
    // water += water_2;
    // ans = max<ll>(ans, water);
  }
  //   print(water, 1);

  ll ans = 0;
  fr(1, n + 1) {
    ll mx = a[i], k = i;
    fr1(j, i, n + 1) {
      if (a[j] > mx) {
        mx = a[j];
        k = j;
      }
      ans = max<ll>(ans, water[i] + water[j] - water[k]);
    }
  }
  cout << ans << '\n';
}
//   print(pref, 1);
//   print(suf, 1);
//   stack<int> st;
//   vll pref(n + 1, 0), suf(n + 2, 0);
//   for (int i = 1; i <= n; i++) {
//     while (!st.empty() && a[st.top()] >= a[i]) {
//       st.pop();
//     }
//     if (st.empty())
//       pref[i] = 0;
//     else
//       pref[i] = a[st.top()];
//     pref[i] += pref[i - 1];
//     st.push(i);
//   }
//   while (!st.empty())
//     st.pop();
//   for (int i = n; i >= 1; i--) {
//     while (!st.empty() && a[st.top()] >= a[i]) {
//       st.pop();
//     }
//     if (st.empty())
//       suf[i] = 0;
//     else
//       suf[i] = a[st.top()];
//     suf[i] += suf[i + 1];
//     st.push(i);
//   }

int main() {
  fast_io();
  int t = 1;
  cin >> t;
  while (t--)
    solve();
  return 0;
}