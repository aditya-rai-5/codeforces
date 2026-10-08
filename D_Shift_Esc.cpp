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
    ll n, m, x;
    cin >> n >> m >> x;
    vll2 a(n, vll(m));
    fr(0, n) read(a[i]);

    vector<vll2> dp(n, vll2(m, vll(m, LINF)));
    vll2 ans(n, vll(m, LINF));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            for (int k = 0; k < m; k++)
            {
                ll rot_cost = k * x;
                ll temp = a[i][(j + k) % m];
                if (i == 0 && j == 0)
                {
                    dp[i][j][k] = min(dp[i][j][k], temp + rot_cost);
                    ans[i][j] = min(ans[i][j], dp[i][j][k]);
                    continue;
                }
                if (i > 0)
                    dp[i][j][k] = min(ans[i - 1][j] + rot_cost + temp, dp[i][j][k]);
                if (j > 0)
                    dp[i][j][k] = min(dp[i][j - 1][k] + temp, dp[i][j][k]);
                ans[i][j] = min(ans[i][j], dp[i][j][k]);
            }
        }
    }

    // ll ans = LINF;
    // for (int i = 0; i < m; i++)
    // {
    //     for (int j = 0; j < m; j++)
    //         ans = min(ans, dp[n - 1][i][j]);
    // }

    cout << ans[n - 1][m - 1] << '\n';

    // int idx = -1;
    // ll sum = LLONG_MAX;
    // for (int i = 0; i < n; i++)
    // {
    //     ll cur = 0;
    //     for (int j = 0; j < m; j++)
    //     {
    //         cur += a[i][j];
    //     }
    //     if (sum > cur)
    //     {
    //         sum = cur;
    //         idx = i;
    //     }
    // }

    // ll ans = sum;

    // vll2 dp(n, vll(m, 0));
    // for (int i = 0; i < idx; i++)
    // {
    //     for (int j = 0; j < m; j++)
    //     {
    //         a[i][j] += j * k;
    //     }
    //     sort(all(a[i]));
    //     ans += a[i][0];
    // }

    // for (int i = idx + 1; i < n; i++)
    // {
    //     for (int j = 0; j < m; j++)
    //     {
    //         a[i][j] += (m - 1 - j) * k;
    //     }
    //     sort(all(a[i]));
    //     ans += a[i][0];
    // }

    // cout << ans << '\n';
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