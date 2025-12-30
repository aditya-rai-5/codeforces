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

#define all(x) (x).begin() + 1, (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define fr(st, end) for (int i = 1; i <= end; i++)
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
void read(vector<T> &v, int st, int end)
{
    fr(st, end)
    {
        cin >> v[i];
    }
}
template <typename T>
void print(const vector<T> &v, int st, int end)
{
    fr(st, end)
    {
        cout << v[i] << ' ';
    }
    cout << endl;
}

// void solve()
// {
//     int n, k;
//     cin >> n >> k;
//     vi a(n);
//     read(a, 0, n - 1);

//     auto apply = [&](const vector<int> &v)
//     {
//         vi cnt(n + 2, 0);
//         for (int x : v)
//             cnt[x]++;

//         int mex = 0;
//         while (cnt[mex])
//             mex++;

//         vi res(n);
//         for (int i = 0; i < n; i++)
//         {
//             if (v[i] < mex && cnt[v[i]] == 1)
//                 res[i] = v[i];
//             else
//                 res[i] = mex;
//         }
//         return res;
//     };
//     vi a1 = apply(a);

//     if (k == 1)
//     {
//         ll ans = 0;
//         for (int x : a1)
//             ans += x;
//         cout << ans << '\n';
//         return;
//     }

//     // After 2 operations
//     vi a2 = apply(a1);

//     ll ans = 0;
//     if (k % 2 == 1)
//     {
//         for (int x : a1)
//             ans += x;
//     }
//     else
//     {
//         for (int x : a2)
//             ans += x;
//     }

//     cout << ans << endl;
//     // mapi freq, freq1;
//     // fr(1, n)
//     // {
//     //     freq[a[i]]++;
//     // }

//     // // int MEX = 0;
//     // set<int> st, st2;
//     // for (int i = 0; i <= n; i++)
//     //     if (!freq.count(i))
//     //         st.insert(i);

//     // int mex = *st.begin();
//     // fr(1, n)
//     // {
//     //     if (freq[a[i]] > 1)
//     //     {
//     //         a[i] = mex;
//     //     }
//     //     else
//     //     {
//     //         if (mex < a[i])
//     //             a[i] = mex;
//     //     }
//     // }

//     // if (k % 2 == 1)
//     // {
//     //     ll ans = 0;
//     //     fr(1, n) ans += a[i];
//     //     cout << ans << endl;
//     //     return;
//     // }

//     // // fr(1, n)
//     // // {
//     // //     freq[a[i]]++;
//     // // }

//     // fr(1, n)
//     // {
//     //     freq1[a[i]]++;
//     // }

//     // vi a1(n + 1, 0);
//     // for (int i = 0; i <= n; i++)
//     //     if (!freq1.count(i))
//     //         st2.insert(i);

//     // mex = *st2.begin();
//     // fr(1, n)
//     // {
//     //     if (freq1[a[i]] > 1)
//     //         a1[i] = mex;
//     //     else if (mex < a[i])
//     //         a1[i] = mex;
//     //     else
//     //         a1[i] = a[i];
//     // }
//     // ll ans = 0;
//     // for (int x : a1)
//     //     ans += x;
//     // cout << ans << endl;
//     // // MEX = 0;
//     // fr(1, n)
//     // {
//     //     freq1[a[i]]++;
//     // }
//     // for (int i = 0; i <= n; i++)
//     //     if (!freq1.count(i))
//     //         st2.insert(i);

//     // mex = *st2.begin();
//     // fr(1, n)
//     // {
//     //     if (freq1[a[i]] > 1)
//     //     {
//     //         a[i] = mex;
//     //     }
//     //     else
//     //     {
//     //         if (mex < a[i])
//     //             a[i] = mex;
//     //     }
//     // }
//     // ll ans = 0;
//     // fr(1, n) ans += a[i];
//     // cout << ans << endl;
//     // // print(a, 1, n);
// }

void solve1()
{
    int n;
    ll k;
    cin >> n >> k;

    vi a(n);
    for (int &x : a)
        cin >> x;

    auto apply = [&](const vi &v)
    {
        vi cnt(n + 2, 0);
        for (int x : v)
            cnt[x]++;

        int mex = 0;
        while (cnt[mex])
            mex++;

        vi res(n);
        for (int i = 0; i < n; i++)
        {
            if (v[i] < mex && cnt[v[i]] == 1)
                res[i] = v[i];
            else
                res[i] = mex;
        }
        return res;
    };

    vi a1 = apply(a);

    if (k == 1)
    {
        ll ans = 0;
        for (int x : a1)
            ans += x;
        cout << ans << '\n';
        return;
    }

    vi a2 = apply(a1);
    vi a3 = apply(a2);

    ll ans = 0;
    if (k % 2 == 1)
    {
        for (int x : a3)
            ans += x;
    }
    else
    {
        for (int x : a2)
            ans += x;
    }

    cout << ans << endl;
}

int main()
{
    fast_io();
    int t = 1;
    cin >> t;
    while (t--)
        solve1();
    return 0;
}