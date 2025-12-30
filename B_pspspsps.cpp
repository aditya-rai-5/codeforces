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
    string s;
    cin >> s;

    // bool oks = false, okp = false;
    // for (char c : s)
    // {
    //     if (c == 'p')
    //         okp = true;
    //     if (c == 's')
    //         oks = true;
    // }

    // if (!(oks && okp))
    // {
    //     YES;
    //     return;
    // }

    if (s[0] == 's')
        s[0] = '.';
    if (s[n - 1] == 'p')
        s[n - 1] = '.';

    bool oks1 = false, okp1 = false;
    for (char c : s)
    {
        if (c == 'p')
            okp1 = true;
        if (c == 's')
            oks1 = true;
    }
    if (!(oks1 && okp1))
    {
        YES;
        return;
    }
    NO;
    // if (s[0] == 'p' || s[n - 1] == 's')
    // {
    //     NO;
    //     return;
    // }

    // int ip = -1;
    // for (int i = 0; i < n; i++)
    // {
    //     if (s[i] == 'p')
    //     {
    //         ip = i;
    //         break;
    //     }
    // }

    // Find last 's'
    // int is = -1;
    // for (int i = n - 1; i >= 0; i--)
    // {
    //     if (s[i] == 's')
    //     {
    //         is = i;
    //         break;
    //     }
    // }

    // // Check balance condition
    // if (ip == n - 1 - is)
    //     cout << "YES\n";
    // else
    //     cout << "NO\n";
}

// void solve()
// {
//     int n;
//     cin >> n;
//     string s;
//     cin >> s;

//     bool oks = false, okp = false;
//     for (int c : s)
//     {
//         if (c == 'p')
//             okp = true;
//         if (c == 's')
//             oks = true;
//     }

//     if ((oks && !okp) || (!oks && okp) || (!oks && !okp))
//     {
//         YES;
//         return;
//     }

//     if (s[0] == 'p' || s[n - 1] == 's')
//     {
//         NO;
//         return;
//     }
//     int idxp = 0;
//     int idxs = n - 1;
//     for (int i = 0; i < n; i++)
//     {
//         if (s[i] == 'p')
//         {
//             idxp = i;
//             break;
//         }
//     }
//     for (int i = n - 1; i >= 0; i--)
//     {
//         if (s[i] == 's')
//         {
//             idxs = i;
//             break;
//         }
//     }

//     if (n - 1 - idxs == idxp)
//     {
//         YES;
//         return;
//     }
//     // int idxp = -1;
//     // int idxs = -1;
//     // int l = 0;
//     // int r = 0;
//     // bool okp = false, oks = false;
//     // for (int i = 0; i < n; i++)
//     // {
//     //     if (s[i] == 's' && i != 0)
//     //     {
//     //         if (okp)
//     //         {
//     //         }
//     //     }
//     // if (s[i] == 'p')
//     // {
//     //     ok=false;
//     // }
//     // if(s[i]=='s'&&!ok){
//     //     NO;
//     //     return;
//     // }
//     // else if (s[i] == 's')
//     // {
//     //     r = n - i;
//     // }
//     // if (l + r > n)
//     // {
//     //     NO;
//     //     return;
//     // }
//     // }
//     YES;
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