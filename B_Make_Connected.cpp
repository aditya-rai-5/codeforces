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
    int n;
    cin >> n;
    vector<string> a(n);
    read(a);

    // for (int i = 0; i < n; i++)
    // {
    //     for (int j = 0; j < n - 2; j++)
    //     {
    //         if (a[i][j] == '#' && a[i][j + 1] == '#' && a[i][j + 2] == '#')
    //         {
    //             NO;
    //             return;
    //         }
    //         if (a[j][i] == '#' && a[j + 1][i] == '#' && a[j + 2][i] == '#')
    //         {
    //             NO;
    //             return;
    //         }
    //     }
    // }

    // bool ok = false;
    // vi d;
    // for (int i = 0; i < n; i++)
    // {
    //     for (int j = 0; j < n - 1; j++)
    //     {
    //         if (a[i][j] == '#' && a[i][j + 1] == '#')
    //         {
    //             if (!ok)
    //             {
    //                 ok = true;
    //                 d = {i + j, i + j + 1, i - j, i - j - 1};
    //             }
    //             else
    //             {
    //                 int x = i - j;
    //                 int w = j + i;
    //                 bool p = false;
    //                 for (int k = 0; k < 4; k++)
    //                 {
    //                     if (d[k] == x || d[k] == w)
    //                         p = true;
    //                 }
    //                 if (!p)
    //                 {
    //                     NO;
    //                     return;
    //                 }
    //             }
    //         }
    //     }
    // }

    // if (ok)
    // {
    //     for (int i = 0; i < n; i++)
    //     {
    //         for (int j = 0; j < n; j++)
    //         {
    //             if (a[i][j] == '#')
    //             {
    //                 int x = i - j;
    //                 int w = j + i;
    //                 bool p = false;
    //                 for (int k = 0; k < 4; k++)
    //                     if (d[k] == x || d[k] == w)
    //                         p = true;
    //                 if (!p)
    //                 {
    //                     NO;
    //                     return;
    //                 }
    //             }
    //         }
    //     }
    // }

    // vi d1, d2;
    // bool fnd = false;
    // for (int i = 0; i < n; i++)
    // {
    //     for (int j = 0; j < n; j++)
    //     {
    //         if (a[i][j] == '#')
    //         {
    //             d1 = {i + j, i - j, i + j + 1, i - j - 1};
    //             d2 = {i + j, i - j, i + j - 1, i - j + 1};
    //             fnd = true;
    //             break;
    //         }
    //     }
    //     if (fnd)
    //         break;
    // }

    // ok = true;
    // bool ok2 = true;

    // if (!fnd)
    // {
    //     YES;
    //     return;
    // }

    // if (fnd)
    // {
    //     for (int i = 0; i < n; i++)
    //     {
    //         for (int j = 0; j < n; j++)
    //         {
    //             if (a[i][j] == '#')
    //             {
    //                 bool p1 = false, p2 = false;
    //                 for (int k = 0; k < 4; k++)
    //                 {
    //                     if (d1[k] == i + j || d1[k] == i - j)
    //                         p1 = true;
    //                     if (d2[k] == i + j || d2[k] == i - j)
    //                         p2 = true;
    //                 }
    //                 if (!p1)
    //                     ok = false;
    //                 if (!p2)
    //                     ok2 = false;
    //             }
    //         }
    //     }
    // }

    int min_i = n, max_i = -1, min_j = n, max_j = -1;
    int min_sum = 2 * n, max_sum = -1, min_diff = n, max_diff = -n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (a[i][j] == '#')
            {
                min_i = min(min_i, i);
                max_i = max(max_i, i);
                min_j = min(min_j, j);
                max_j = max(max_j, j);
                min_sum = min(min_sum, i + j);
                max_sum = max(max_sum, i + j);
                min_diff = min(min_diff, i - j);
                max_diff = max(max_diff, i - j);
            }

    if ((max_sum - min_sum <= 1) || (max_diff - min_diff <= 1) || (max_i - min_i <= 1 && max_j - min_j <= 1))
        YES;
    else
        NO;
    // bool ok2 = false;
    // for (int i = 0; i < n; i++)
    // {
    //     for (int j = 0; j < n; j++)
    //     {
    //         if (a[i][j] == '#')
    //         {
    //             if (!ok2)
    //             {
    //                 int x = i + j;
    //                 int y = i - j;

    //                 bool p = false;
    //                 for (int i = 0; i < 2; i++)
    //                     if (x == d[i] || y == d[i])
    //                         p = true;

    //                 if (p)
    //                 {
    //                     continue;
    //                 }
    //                 else
    //                 {
    //                     int t1 = d[0], t2 = d[1];
    //                     if (x == t1 + 1)
    //                     {
    //                     }
    //                 }
    //             }
    //             if (!ok)
    //             {
    //                 d.push_back(i + j);
    //                 d.push_back(i - j);
    //             }
    //         }
    //     }
    // }

    // int r=-1,c=-1;
    // for(int i=0;i<n;i++)
    // {
    //     for(int j=0;j<n;j++)
    //     {
    //         if(a[i][j]=='#'){
    //             r=i,c=j;
    //         }
    //     }
    // }

    // for(int i=0;i<n;i++)
    // {
    //     for(int j=0;j+2<n;j++)
    //     {
    //         if(a[i][j]=='#'&&a[i][j+2]=='#'){
    //             NO;
    //             return;
    //         }
    //     }
    // }

    // for(int i=0;i<n;i++)
    // {
    //     for(int j=0;j<n-2;j++)
    //     {
    //         if(a[j][i]=='#'&&a[j+2][i]=='#'){
    //             NO;
    //             return;
    //         }
    //     }
    // }

    // vector<int> num;

    // for(int i=0;i,n;i++)
    // {

    // }

    // YES;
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