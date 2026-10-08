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
#define debug(x)         \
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

struct Sieve
{
    vector<int> min_prime, primes;
    Sieve(int n)
    {
        min_prime.assign(n + 1, 0);
        for (int i = 2; i <= n; ++i)
        {
            if (min_prime[i] == 0)
            {
                min_prime[i] = i;
                primes.push_back(i);
            }
            for (int p : primes)
            {
                if (p > min_prime[i] || (long long)i * p > n)
                    break;
                min_prime[i * p] = p;
            }
        }
    }
    bool is_prime(int x) { return x > 1 && min_prime[x] == x; }
    vector<int> factorize(int x)
    {
        vector<int> res;
        while (x > 1)
        {
            res.push_back(min_prime[x]);
            x /= min_prime[x];
        }
        return res;
    }
};

#define YES cout << "YES\n"
#define NO cout << "NO\n"

template <typename T>
void read(vector<T> &v, int start = 0)
{
    for (int i = start; i < sz(v); ++i)
        cin >> v[i];
}
template <typename T>
void print(const vector<T> &v, int start = 0)
{
    for (int i = start; i < sz(v); ++i)
        cout << v[i] << ' ';
    cout << endl;
}

void solve()
{
    ll n;
    cin >> n;
    vi a(n);
    read(a);
    // map<int, vector<int>> idx, idx2;
    // fr(0, n) idx[a[i]].pb(i), idx2[a[i]].pb(i);
    // vi b = a;
    vector<pii> b;
    fr(0, n) b.pb({a[i], i});
    sort(all(b));

    if (is_sorted(all(a)))
    {
        cout << 0 << '\n';
        return;
    }

    ll ans = LLONG_MAX;
    int first_dif = -1, last_dif = -1;
    for (int i = 0; i < n; i++)
    {
        if (a[i] != b[i].fi)
        {
            if (first_dif == -1)
                first_dif = i;
            last_dif = i;
        }
    }

    ans = min(ans, 1ll * (last_dif + 1) * (last_dif + 1));
    ans = min(ans, 1ll * (n - first_dif) * (n - first_dif));
    int st = 0;
    for (int i = 1; i < n; i++)
    {
        st = max(st, b[i - 1].se);
        ans = min(ans, 1ll * (st + 1) * (st + 1) + 1ll * (n - i) * (n - i));
    }

    // cout << ans << '\n';
    int end = n;
    for (int i = 1; i < n; i++)
    {
        end = min(end, b[n - i].se);
        ans = min(ans, 1ll * (n - i) * (n - i) + 1ll * (n - end) * (n - end));
    }
    // cout << ans << '\n';
    vector<int> pref_valid(n + 1, false);
    pref_valid[0] = true;
    int mx_idx = -1;
    for (int i = 1; i <= n; i++)
    {
        mx_idx = max(mx_idx, b[i - 1].se);
        if (mx_idx <= i - 1)
            pref_valid[i] = true;
    }

    vector<bool> suf_valid(n, false);
    suf_valid[n - 1] = true;
    int mn_idx = n;
    for (int i = n - 2; i >= 0; i--)
    {
        mn_idx = min(mn_idx, b[i + 1].se);
        if (mn_idx >= i + 1)
            suf_valid[i] = true;
    }

    vi suf(n, -1);
    for (int i = n - 1; i >= 0; i--)
    {
        if (i < n - 1 && a[i] <= a[i + 1])
            suf[i] = suf[i + 1];
        else
            suf[i] = -1;

        if (suf_valid[i])
            suf[i] = max(suf[i], i);
    }

    for (int i = 0; i < n; i++)
    {
        if (pref_valid[i])
        {
            int r = suf[i];
            if (r != -1)
                ans = min(ans, 1ll * i * i + 1ll * (n - r - 1) * (n - r - 1));
        }
    }
    cout << ans << '\n';
    // auto f = [&](ll x) -> ll
    // {
    // return ans <= x;
    // };

    // ll st = 0, end = n * n;
    // ll ans = n * n;
    // while (st <= end)
    // {
    //     ll mid = (end + st) / 2;
    //     if (f(mid))
    //         end = mid - 1, ans = mid;
    //     else
    //         st = mid + 1;
    // }
    // cout << ans << '\n';
}

int main()
{
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--)
        solve();
    return 0;
}