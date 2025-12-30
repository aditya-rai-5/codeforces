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

vector<pll> num(ll k, ll x0 = 0, ll y0 = 0)
{
    if (!k)
    {
        return {};
    }
    ll l = 0;
    while (l * (l - 1) / 2 <= k)
    {
        l++;
    }
    l--;
    auto remain = num(k - l * (l - 1) / 2, x0 + l + 1, y0 + 1);
    vector<pll> ans;
    for (int x = x0; x < x0 + l; ++x)
    {
        ans.push_back({x, y0});
    }
    ans.insert(ans.end(), remain.begin(), remain.end());
    return ans;
}

void solve()
{
    ll k;
    cin >> k;
    auto ans = num(k);
    cout << ans.size() << endl;
    for (auto [x, y] : ans)
    {
        cout << x << ' ' << y << endl;
    }
}

//     // int mod = 124750;
//     // int y = k / MOD;
//     // int n = (sqrt(1 + 8 * k) + 1) / 2;
//     // int l = (n * (n - 1)) / 2;

//     // int h = k - l;

//     // int remain = (sqrt(1 + 8 * k) + 1) / 2;
//     // set<int> st;
//     // if (n == 2)
//     // {
//     //     // n++;
//     //     // cout << n + 1 << ' ' << y << endl;
//     // }
//     // cout << n + remain << endl;
//     // for (int i = 0; i < y; i++)
//     // {
//     //     for (int j = 0; j < 500; j++)
//     //     {
//     //         cout << j << ' ' << i << endl;
//     //     }
//     // }
//     // k = k % MOD;
//     // n = (sqrt(1 + 8 * k) + 1) / 2;
//     // for (int i = 0; i < n; i++)
//     // {
//     //     st.insert(i);
//     //     cout << i << ' ' << y << endl;
//     // }
//     // for (int i = 0; i < remain; i++)
//     // {
//     //     int mn = *st.begin();
//     //     st.erase(mn);
//     //     cout << i << ' ' << y << endl;
//     //     y += 1;
//     // }
// }

int main()
{
    fast_io();
    int t = 1;
    cin >> t;
    while (t--)
        solve();
    return 0;
}