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
    ll n, q;
    cin >> n >> q;
    vll2 a(n, vll(n));
    fr(0, n) read(a[i]);

    // int sum1 = 0, sum2 = 0;
    // for (int i = n - 1; i >= 0; i--)
    // {
    //     sum1 += a[n - 1][i];
    //     sum2 += a[i][n - 1];
    //     dp[n - 1][i] = sum1;
    //     dp[i][n - 1] = sum2;
    //     if (i < n - 1)
    //         dp[i][n - 1] += dp[i + 1][n - 1], dp[n - 1][i] += dp[n - 1][i + 1];
    // }

    // for (int i = n - 2; i >= 0; i--)
    //     for (int j = n - 2; j >= 0; j--)
    //     {
    //         dp[i][j] = dp[i + 1][j] + dp[i][j + 1];
    //     }
    // fr(0, n) print(dp[i]);
    // vll2 dp(n + 1, vll(n + 1, 0)), num(n + 1, vll(n + 1, 0));

    // for (ll i = n - 1; i >= 0; i--)
    // {
    //     ll sum = 0;
    //     sum += a[n - 1][i];
    //     dp[n - 1][i] = sum;
    //     num[n - 1][i] = sum;
    //     if (i < n - 1)
    //         dp[n - 1][i] += dp[n - 1][i + 1], num[n - 1][i] = sum;
    // }
    // for (ll i = n - 2; i >= 0; i--)
    // {
    //     ll sum = a[i][n - 1];
    //     dp[i][n - 1] = sum;
    //     num[i][n - 1] = sum;
    //     for (ll j = n - 2; j >= 0; j--)
    //         sum += a[i][j],
    //             dp[i][j] += sum + dp[i][j + 1], num[i][j] = sum;
    // }

    // for (int i = n - 1; i >= 0; i--)
    //     for (int j = n - 2; j >= 0; j--)
    //         dp[j][i] += dp[j + 1][i];

    // for (int i = 0; i < n; i++)
    // {
    //     int standard_suffix = 0;
    //     int weighted_suffix = 0;

    //     for (int j = n - 1; j >= 0; j--)
    //     {
    //         standard_suffix += num[j][i];
    //         weighted_suffix += standard_suffix;
    //         num[j][i] = weighted_suffix;
    //     }
    // }

    // for (int i = n; i >= 0; i--)
    // {
    //     for (int j = n - 1; j >= 0; j--)
    //     {
    //         num[i][j] += num[i][j + 1];
    //     }
    // }

    /*12 11 6 4
21 17 8 3
14 10 5 3
1 5 5 2 */
    // fr(0, n) print(dp[i]);
    // fr(0, n) print(num[i]);

    vector<vll2> dp(3, vll2(n + 1, vll(n + 1, 0)));
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            ll x = a[i - 1][j - 1];
            dp[0][i][j] = x + dp[0][i - 1][j] + dp[0][i][j - 1] - dp[0][i - 1][j - 1];
            dp[1][i][j] = j * x + dp[1][i - 1][j] + dp[1][i][j - 1] - dp[1][i - 1][j - 1];
            dp[2][i][j] = i * x + dp[2][i - 1][j] + dp[2][i][j - 1] - dp[2][i - 1][j - 1];
        }
    }
    auto f = [&](vll2 &pref, int x1, int y1, int x2, int y2)
    {
        return pref[x2][y2] - pref[x1 - 1][y2] - pref[x2][y1 - 1] + pref[x1 - 1][y1 - 1];
    };

    while (q--)
    {
        ll x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;

        ll x = f(dp[0], x1, y1, x2, y2);
        ll y = f(dp[1], x1, y1, x2, y2);
        ll z = f(dp[2], x1, y1, x2, y2);
        ll w = y2 - y1 + 1;
        ll ans = (w * z) + y - ((x1 * w + y1 - 1) * x);
        cout << ans << ' ';
        // cout << x + (y2 - y1 + 1) * z - (x1 * (y2 - y1 + 1) + y1 - 1) * y << ' ';
        // cout << abs(dp[x2 - 1][y2 - 1] - dp[x1 - 1][y1 - 1]) << ' ';
    }
    cout << '\n';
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