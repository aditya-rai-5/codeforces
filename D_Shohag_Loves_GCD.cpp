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

int N = 1e5 + 10;
vi2 mul(N);

void build()
{
    for (int i = 1; i < N; i++)
    {
        for (int j = 2 * i; j < N; j += i)
        {
            mul[j].pb(i);
            // int x = j;
            // while (x % i == 0)
            //     x /= i, p[j]++;
        }
    }
}

void solve()
{
    int n, m;
    cin >> n >> m;
    // set<int> st;
    vi a(m + 1);
    // int mx_even = 0, mx_odd = 0;
    for (int i = 1; i <= m; i++)
    {
        int x;
        cin >> x;
        // if (x % 2 == 0)
        // {
        //     mx_even = max(mx_even, x);
        //     st_e.insert(x);
        // }
        // else
        // {
        //     mx_odd = max(mx_odd, x);
        //     st_o.insert(x);
        // }
        // st.insert(x);
        a[i] = x;
    }

    sort(all(a));

    if (m < __lg(n) + 1)
    {
        cout << -1 << endl;
        return;
    }

    vi p(n + 1, -1);

    for (int i = 1; i <= n; i++)
    {
        set<int> st;
        for (int x : mul[i])
        {
            st.insert(p[x]);
        }
        for (int j = m; j >= 1; j--)
        {
            if (!st.count(a[j]))
            {
                p[i] = a[j];
                break;
            }
        }
    }
    // print(p);
    for (int i = 1; i <= n; i++)
        cout << p[i] << ' ';

    cout << endl;
}

int main()
{
    fast_io();
    build();
    int t = 1;
    cin >> t;
    while (t--)
        solve();
    return 0;
}