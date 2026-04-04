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

int f(int a, int b, int c)
{
    if (a + b + c > 1)
        return 1;
    return 0;
}
void solve()
{
    int n;
    cin >> n;
    string a, b;
    cin >> a >> b;
    vi2 c(2, vi(n, 0));
    for (int i = 0; i < n; i++)
    {
        if (a[i] == 'A')
            c[0][i] = 1;
        if (b[i] == 'A')
            c[1][i] = 1;
    }

    vi2 dp(n + 1, vi(3, INT_MIN));
    int ans = 0;
    dp[0][0] = 0;
    for (int i = 0; i <= n; i++)
    {
        if (dp[i][0] >= 0)
        {
            if (i < n - 2)
                dp[i + 3][0] = max(dp[i + 3][0], dp[i][0] + f(c[0][i], c[0][i + 1], c[0][i + 2]) + f(c[1][i], c[1][i + 1], c[1][i + 2]));
            if (i < n - 1)
                dp[i + 1][1] = max(dp[i + 1][1], dp[i][0] + f(c[0][i], c[1][i], c[1][i + 1])),
                       dp[i + 1][2] = max(dp[i + 1][2], dp[i][0] + f(c[0][i], c[1][i], c[0][i + 1]));
        }
        if (dp[i][1] >= 0)
        {
            if (i < n - 1)
                dp[i + 2][0] = max(dp[i + 2][0], dp[i][1] + f(c[0][i], c[0][i + 1], c[1][i + 1]));
            if (i + 3 < n)
                dp[i + 3][1] = max(dp[i + 3][1], dp[i][1] + f(c[0][i], c[0][i + 1], c[0][i + 2]) +
                                                     f(c[1][i + 1], c[1][i + 2], c[1][i + 3]));
        }
        if (dp[i][2] >= 0)
        {
            if (i < n - 1)
                dp[i + 2][0] = max(dp[i + 2][0], dp[i][2] + f(c[1][i], c[1][i + 1], c[0][i + 1]));

            if (i + 3 < n)
                dp[i + 3][2] = max(dp[i + 3][2], dp[i][2] + f(c[1][i], c[1][i + 1], c[1][i + 2]) +
                                                     f(c[0][i + 1], c[0][i + 2], c[0][i + 3]));
        }
        // if (dp[i][0] >= 0)
        // {
        //     if (i < n - 2)
        //         dp[i + 3][0] = max({dp[i + 3][0], dp[i][0] + c[0][i] + c[i + 1][1] + c[i + 2][0] + c[i][1] + c[i + 1][1] + c[i + 2][1]});
        //     if (i < n - 1)
        //     {
        //         dp[i + 1][1] = max(dp[i + 1][0], dp[i][1] + c[i][0] + c[i + 1][0] + c[i][1]);
        //         dp[i + 1][2] = max(dp[i + 1][2], dp[i][2] + c[i][1] + c[i + 1][1] + c[i][0]);
        //     }
        // }
        // if (dp[i][1] >= 0)
        // {
        //     if (i < n - 2)
        //     {
        //         dp[i + 3][0] = max({dp[i + 3][0], dp[i][1] + c[i][0] + c[i + 1][1]});
        //     }
        //     if (i < n - 1)
        //     {
        //         dp[i + 1][0] =
        //     }
        // }
    }
    cout << dp[n][0] << endl;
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