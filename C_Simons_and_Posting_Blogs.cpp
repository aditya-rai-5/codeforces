#include <algorithm>
#include <bits/stdc++.h>
#include <unordered_set>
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

template <typename T> void read(vector<T> &v) {
  for (auto &x : v)
    cin >> x;
}
template <typename T> void print(const vector<T> &v) {
  for (auto &x : v)
    cout << x << ' ';
  cout << endl;
}

void solve() {
  int n;
  cin >> n;
  vll2 a(n);
  //   read(a);
  for (int i = 0; i < n; i++) {
    int l;
    cin >> l;
    a[i].resize(l);
    // read(a[i]);
    for (int j = l - 1; j >= 0; j--) {
      cin >> a[i][j];
    }

    vll tmp;
    set<int> st;
    for (int j = 0; j < l; j++)
      if (!st.count(a[i][j]))
        st.insert(a[i][j]), tmp.pb(a[i][j]);
    a[i] = tmp;

    // read(a[i]);
  }

  set<int> st;
  vector<bool> used(1e6 + 1, false);
  for (int i = 0; i < n; i++) {
    int k = -1;
    for (int j = 0; j < n; j++) {
      if (!st.count(j)) {
        if (k == -1)
          k = j;
        else if (a[k] > a[j])
          k = j;
      }
      // if (!st.count(j) && (k == -1 || a[k] > a[j]))
      // {
      //   k = j;
      // }
    }

    st.insert(k);

    for (int j = 0; j < a[k].size(); j++) {
      if (!used[a[k][j]]) {
        cout << a[k][j] << ' ';
        used[a[k][j]] = true;
      }
    }

    for (int j = 0; j < n; j++) {
      vll tmp;
      for (int x : a[j]) {
        if (!used[x])
          tmp.pb(x);
      }
      a[j] = tmp;
    }
  }

  // cout << "ad\n";
  cout << endl;

  //   mapi mp;
  //   debug(a)  ;
  //   int k = 0;
  //   vi2 ans;
  //   for (int i = 0; i < n; i++) {
  //     for (int j = 0; j < a[i].size(); j++) {
  //       if (mp.find(a[i][j]) == mp.end()) {
  //         mp[a[i][j]] = k;
  //         k++;
  //       } else {
  //         mp[a[i][j]] = k;
  //         k++;
  //       }
  //     }
  //   }

  //   vi ans;
  //   for(auto it:mp){
  //         ans.pb(it.second);
  //   }
  //   print(ans);
  // sort array a on its first diff
  //   sort(all(a), [](const vll &x, const vll &y) { return x[0] < y[0]; });
  //   vll q;
  //   set<int> st;
  //   map<int, int> mp;
  //   int k = 0;
  //   while (k < n) {
  //     int mx = -1;
  //     set<int> s;
  //     int mn_lenth = 1e4;
  //     int insert_idx = -1;
  //     for (int i = 0; i < n; i++) {
  //       if (st.count(i))
  //         continue;
  //       if (mx < a[i][0]) {
  //         mx = a[i][0];
  //         s.clear();
  //         s.insert(i);
  //         if (a[i].size() < mn_lenth) {
  //           mn_lenth = a[i].size();
  //           insert_idx = i;
  //         }
  //       } else if (mx == a[i][0]) {
  //         s.insert(i);
  //         if (a[i].size() < mn_lenth) {
  //           mn_lenth = a[i].size();
  //           insert_idx = i;
  //         }
  //       }
  //     }
  //     int cnt = 0;
  //     for (int i = 0; i < mn_lenth; i++) {
  //       int val = -1;
  //       for (int j : s) {
  //         if (val == -1) {
  //           val = a[j][i];
  //           insert_idx = j;
  //           cnt = 1;
  //         } else if (val == a[j][i]) {
  //           cnt++;
  //         } else if (val > a[j][i]) {
  //           val = a[j][i];
  //           insert_idx = j;
  //           cnt = 1;
  //         }
  //       }
  //       if (cnt == 1) {
  //         break;
  //       }
  //     }
  //     st.insert(insert_idx);
  //     for (int i = 0; i < a[insert_idx].size(); i++) {
  //       mp[a[insert_idx][i]] = i;
  //     }
  //     k++;
  //   }
}

int main() {
  fast_io();
  int t = 1;
  cin >> t;
  while (t--)
    solve();
  return 0;
}