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

void solve()
{
    int n, k;
    cin >> n >> k;
    vi a(n);
    read(a);
    vi b(n);
    read(b);
    // multiset<int> st1, st2;
    // map<int, pii> mp;
    // int dif = 0;
    // for (int i = 0; i < k; i++)
    // {
    //     if (b[i] != -1)
    //         mp[b[i]].second++;
    //     else
    //         dif++;
    //     // st1.insert(a[i]);
    //     mp[a[i]].first++;
    // }
    // for (auto p : mp)
    // {
    //     if (p.second.first < p.second.second)
    //     {
    //         NO;
    //         return;
    //     }
    // }

    // int l = n - k;
    // int r = k - 1;

    // for (int i = k; i < n; i++)
    // {
    //     // if (b[i] == -1)
    //     // continue;
    //     if (i < l || i > r)
    //     {
    //         // {
    //         //     if (b[i] != a[i])
    //         //     {
    //         //         NO;
    //         //         return;
    //         //     }
    //         if (mp[b[i]].second > mp[b[i]].first)
    //         {
    //             NO;
    //             return;
    //         }
    //         if (b[i - k] == -1)
    //             dif--;
    //         else
    //             mp[b[i - k]].second--;
    //         if (b[i] == -1)
    //             dif++;
    //         else
    //             mp[b[i]].second++;
    //         mp[a[i - k]].first--;
    //         mp[a[i]].first++;
    //         if (dif < 0)
    //         {
    //             NO;
    //             return;
    //         }
    //         if (mp[a[i]].second > mp[a[i]].first)
    //         {
    //             NO;
    //             return;
    //         }
    //     }
    // }
    // // int j = dif;
    // // for (int i = k; i < n; i++)
    // // {
    // //     // auto it = st1.find(a[i - k]);
    // // }
    // // YES;
    // // for (int i = 0; i < k; i++)
    // // {
    // // }
    // if (l <= r)
    // {
    //     multiset<int> st;
    //     map<int, int> mp1, mp2;
    //     for (int i = l; i <= r; i++)
    //         st.insert(a[i]), mp1[a[i]]++;
    //     for (int i = l; i <= r; i++)
    //     {
    //         if (b[i] == -1)
    //             continue;
    //         if (!st.count(b[i]))
    //         {
    //             mp2[b[i]]++;
    //             // NO;
    //             return;
    //         }
    //     }
    // }
    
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