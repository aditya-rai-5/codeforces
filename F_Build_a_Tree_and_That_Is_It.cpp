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
    int n, d12, d13, d23;
    cin >> n >> d12 >> d23 >> d13;
    vector<bool> used(n + 1, false);
    used[1] = true;
    vector<pii> edges;
    int cur = 4;
    if (d13 + d23 == d12)
    {
        int prev = 1;
        int k = 0;
        while (k < d13 - 1)
        {
            edges.pb({prev, cur});
            used[cur] = true;
            prev = cur;
            cur++;
            k++;
        }
        edges.pb({prev, 3});
        used[3] = true;
        k = 0;
        prev = 3;
        while (k < d23 - 1)
        {
            edges.pb({prev, cur});
            used[cur] = true;
            prev = cur;
            cur++;
            k++;
        }
        edges.pb({prev, 2});
        used[2] = true;
        for (int i = 1; i <= n; i++)
        {
            if (!used[i])
            {
                edges.pb({1, i});
                used[i] = true;
            }
        }
        YES;
        for (auto e : edges)
            cout << e.fi << " " << e.se << endl;
        return;
    }
    if (d12 + d13 == d23)
    {
        int prev = 1;
        int k = 0;
        while (k < d12 - 1)
        {
            edges.pb({prev, cur});
            used[cur] = true;
            prev = cur;
            cur++;
            k++;
        }
        edges.pb({prev, 2});
        used[2] = true;
        k = 0;
        prev = 1;
        while (k < d13 - 1)
        {
            edges.pb({prev, cur});
            used[cur] = true;
            prev = cur;
            cur++;
            k++;
        }
        edges.pb({prev, 3});
        used[3] = true;
        for (int i = 1; i <= n; i++)
        {
            if (!used[i])
            {
                edges.pb({1, i});
                used[i] = true;
            }
        }
        YES;
        for (auto e : edges)
            cout << e.fi << " " << e.se << endl;
        return;
    }

    if (d12 + d23 == d13)
    {
        int prev = 2;
        used[2] = true;
        int k = 0;
        while (k < d12 - 1)
        {
            edges.pb({prev, cur});
            used[cur] = true;
            prev = cur;
            cur++;
            k++;
        }
        edges.pb({prev, 1});
        used[1] = true;
        k = 0;
        prev = 2;
        while (k < d23 - 1)
        {
            edges.pb({prev, cur});
            used[cur] = true;
            prev = cur;
            cur++;
            k++;
        }
        edges.pb({prev, 3});
        used[3] = true;
        for (int i = 1; i <= n; i++)
        {
            if (!used[i])
            {
                edges.pb({2, i});
                used[i] = true;
            }
        }
        YES;
        for (auto e : edges)
            cout << e.fi << " " << e.se << endl;
        return;
    }

    if (d12 + d23 == d13)
    {
        int prev = 2;
        int k = 0;
        used[2] = true;
        while (k < d12 - 1)
        {
            edges.pb({prev, cur});
            used[cur] = true;
            prev = cur;
            cur++;
            k++;
        }
        edges.pb({prev, 1});
        used[1] = true;
        k = 0;
        prev = 2;
        while (k < d23 - 1)
        {
            edges.pb({prev, cur});
            used[cur] = true;
            prev = cur;
            cur++;
            k++;
        }
        edges.pb({prev, 3});
        used[3] = true;
        for (int i = 1; i <= n; i++)
        {
            if (!used[i])
            {
                edges.pb({2, i});
                used[i] = true;
            }
        }
        YES;
        for (auto e : edges)
            cout << e.fi << " " << e.se << endl;
        return;
    }
    if ((d13 + d23 - d12) < 0 || (d13 + d23 - d12) % 2 != 0 ||
        (d12 + d13 - d23) < 0 || (d12 + d23 - d13) < 0)
    {
        NO;
        return;
    }

    int d = (d13 + d23 - d12) / 2;

    if (d12 + d + 1 > n)
    {
        NO;
        return;
    }

    int prev = 1;
    int k = 0;
    while (k < d12 - 1)
    {
        edges.pb({prev, cur});
        used[cur] = true;
        prev = cur;
        cur++;
        k++;
    }
    edges.pb({prev, 2});
    used[2] = true;

    prev = 4;
    k = 1;
    while (k < d13 - d)
    {
        k++;
        prev++;
    }
    k = 0;
    while (k < d - 1)
    {
        edges.pb({prev, cur});
        used[cur] = true;
        prev = cur;
        cur++;
        k++;
    }
    edges.pb({prev, 3});
    used[3] = true;
    for (int i = 1; i <= n; i++)
    {
        if (!used[i])
        {
            edges.pb({1, i});
            used[i] = true;
        }
    }
    YES;
    for (auto e : edges)
        cout << e.fi << " " << e.se << endl;
    return;
}

void sub(vi &a, int tar)
{
    vi2 dp(sz(a) + 1, vi(tar + 1, 0));
    dp[0][0] = 1;
    int n = a.size();
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j <= tar; j++)
        {
            dp[i + 1][j] += dp[i][j];
            if (j >= a[i])
            {
                dp[i + 1][j] += dp[i][j - a[i]];
            }
        }
    }
    cout << dp[n][tar] << endl;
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