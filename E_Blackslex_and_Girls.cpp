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
    int n, x, y;
    cin >> n >> x >> y;
    string s;
    cin >> s;
    vi p(n);
    read(p);

    if (accumulate(all(p), 0ll) > x + y)
    {
        NO;
        return;
    }
    int ok1 = false;
    int ok2 = false;
    for (int i = 0; i < n; i++)
    {
        if (s[i] == '1')
            ok1 = true;
        else
            ok2 = true;
    }

    if (ok1 ^ ok2)
    {
        if (!ok1)
        {
            int k = 0;
            for (int i = 0; i < n; i++)
            {
                k += p[i] / 2 + 1;
            }
            if (k > x || x < y + n)
            {
                NO;
            }
            else
            {
                YES;
            }
            return;
        }
        if (!ok2)
        {
            int k = 0;
            for (int i = 0; i < n; i++)
            {
                k += p[i] / 2 + 1;
            }
            if (k > y || y < x + n)
            {
                NO;
            }
            else
            {
                YES;
            }
            return;
        }
    }
    int awin = 0, bwin = 0;
    for (int i = 0; i < n; i++)
    {
        if (s[i] == '0')
        {
            awin += (p[i] / 2 + 1);
        }
        else
            bwin += (p[i] / 2 + 1);
    }
    if (awin > x || bwin > y)
        NO;
    else
        YES;
    // for (int i = 0; i < n; i++)
    // {
    //     int x = (p[i] + 1) / 2;
    //     if (s[i] == '1')
    //     {
    //         bwin += x;
    //         alose += (p[i] - x);
    //     }
    //     else
    //     {
    //         awin += x;
    //         blose += (p[i] - x);
    //     }

    //     if (awin + alose > x)
    //     {
    //         alose = alose + (x - awin - alose);
    //         bwin = bwin + (x - awin - alose);
    //     }
    //     if (bwin + blose > y)
    //     {
    //         blose = blose + (y - bwin - blose);
    //         awin = awin + (y - bwin - blose);
    //     }
    // }

    // if (awin+ alose> x || bwin +blose> y)
    // {
    //     YES;
    //     return;
    // }
    // NO;
    // int a = 0;
    // int b = 0;
    // bool ok1 = false;
    // bool ok2 = false;
    // for (int i = 0; i < n; i++)
    // {
    //     int x = p[i];
    //     int y = (x % 2 == 0 ? x / 2 + 1 : (x + 1) / 2);
    //     int win = (s[i] == '1' ? 1 : 0);
    //     if (win == 1)
    //     {
    //         a += y;
    //         ok1 = true;
    //     }
    //     else
    //     {
    //         x += y;
    //         ok2 = true;
    //     }
    // }
    // if (ok1 && ok2)
    // {
    //     if (a <= x && b <= y)
    //         YES;
    //     else
    //         NO;
    //     return;
    // }
    // if (!ok2)
    // {
    //     if (x > y)
    //     {
    //         YES;
    //         return;
    //     }
    // }
    // for(int i=0;i<n;i++)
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