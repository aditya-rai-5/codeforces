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
void read(vector<T> &v, int k)
{
    for (auto &x : v)
    {
        cin >> x;
        x = k - x % k;
    }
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
    ll n, k;
    cin >> n >> k;
    vll a(n);
    read(a, k);

    // sort(all(a));

    map<ll, ll> myMap;
    for (int i = 0; i < n; i++)
    {
        if (a[i] != k)
            myMap[a[i]]++;
    }

    vector<pair<ll, ll>> num;
    for (auto p : myMap)
    {
        num.pb({p.second, p.first});
    }

    if (num.empty())
    {
        cout << 0 << endl;
        return;
    }

    sort(num.begin(), num.end(), [](const pair<ll, ll> &l, const pair<ll, ll> &b)
         {
             if (l.first != b.first)
                 return l.first < b.first;
             return l.second < b.second; });

    pair<ll, ll> p = num.back();
    ll ans = (p.first - 1) * k + p.second + 1;
    cout << ans << endl;
    // map<int, int> myMap;
    // for (int i = 0; i < n; i++)
    // {
    //     myMap[a[i]]++;
    // }
    // ll ans = 1;
    // int cur = 1;
    // while (myMap[0] != n)
    // {
    // }
    // if (a[0] == k)
    // {
    //     cout << 0 << endl;
    //     return;
    // }
    // int maxi = 1;
    // int cur = a[0];
    // int j = 1;
    // int mx = a[0];
    // for (int i = 1; i < n; i++)
    // {
    //     if (a[i] == k)
    //     {
    //         break;
    //     }
    //     if (a[i] != cur)
    //     {
    //         if (i - j > maxi)
    //         {
    //             mx = a[i];
    //             maxi = max(maxi, (i - j));
    //         }
    //         cur = a[i];
    //         j = i;
    //     }
    // }
    // if (j >= )
    // {
    //     maxi = max<ll>(maxi, n - 1 - j);
    //     mx = a[n - 1];
    // }

    // ll ans = maxi * k + mx + 1;
    // cout << ans << endl;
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