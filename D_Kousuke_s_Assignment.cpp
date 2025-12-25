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

void solve()
{
    int n;
    cin >> n;
    vi a(n);
    read(a);
    vector<pair<ll, bool>> sum;
    // bool = true  -> positive segment
    // bool = false -> negative segment

    ll curr = a[0];
    bool isPositive = (a[0] >= 0);

    for (int i = 1; i < n; i++)
    {
        bool currSign = (a[i] >= 0);

        if (currSign == isPositive)
        {
            curr += a[i];
        }
        else
        {
            sum.push_back({curr, isPositive});
            curr = a[i];
            isPositive = currSign;
        }
    }
    sum.push_back({curr, isPositive});

    int i = 1;

    ll ans = 0;
    if (sum[0] == sum[1])
    {
        sum[0].second = true;
        sum[1].se = true;
        ans++;
        i = 2;
    }
    int k = sum.size() - 1;
    if (k == 1)
    {
        cout << ans << endl;
        return;
    }
    if (sum[k] == sum[k - 1])
    {
        sum[k].second = true;
        sum[k - 1].se = true;
        ans++;
    }
    while (i < k - 1)
    {
        bool &m = sum[i - 1].se;
        bool &c = sum[i].se;
        bool &p = sum[i].se;
        if (!m & !c & !p)
        {
            if (sum[i - 1].fi + sum[i].fi + sum[i + 1].fi == 0)
            {
                m = true;
                c = true;
                p = true;
                ans++;
            }
            i++;
        }
        if (!m && !c)
        {
            if (sum[i - 1].fi + sum[i].fi == 0)
            {
                m = true;
                c = true;
                ans++;
            }
        }
        if (!p && !c)
        {
            if (sum[i + 1].fi + sum[i].fi == 0)
            {
                p = true;
                c = true;
                ans++;
            }
            i++;
        }
        i++;
    }
    cout << ans << endl;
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