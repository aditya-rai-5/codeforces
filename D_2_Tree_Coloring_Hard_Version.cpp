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
#define fr(a, b) for (int i = (a); i < (b); ++i)
#define fr1(i, a, b) for (int i = (a); i < (b); ++i)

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

struct Sieve
{
    vector<int> min_prime, primes;
    Sieve(int n)
    {
        min_prime.assign(n + 1, 0);
        for (int i = 2; i <= n; ++i)
        {
            if (min_prime[i] == 0)
            {
                min_prime[i] = i;
                primes.push_back(i);
            }
            for (int p : primes)
            {
                if (p > min_prime[i] || (long long)i * p > n)
                    break;
                min_prime[i * p] = p;
            }
        }
    }
    bool is_prime(int x) { return x > 1 && min_prime[x] == x; }
    vector<int> factorize(int x)
    {
        vector<int> res;
        while (x > 1)
        {
            res.push_back(min_prime[x]);
            x /= min_prime[x];
        }
        return res;
    }
};

#define YES cout << "YES\n"
#define NO cout << "NO\n"

template <typename T>
void read(vector<T> &v, int start = 0)
{
    for (int i = start; i < sz(v); ++i)
        cin >> v[i];
}
template <typename T>
void print(const vector<T> &v, int start = 0)
{
    for (int i = start; i < sz(v); ++i)
        cout << v[i] << ' ';
    cout << endl;
}

void solve()
{
    int n;
    cin >> n;
    vi2 adj(n + 1);
    vi deg(n + 1, 0);
    fr(0, n - 1)
    {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    vi parent(n + 1, 0);
    vi2 depth(n + 1);
    int max_depth = 0;
    function<void(int, int, int)> dfs = [&](int u, int p, int d = 0)
    {
        parent[u] = p;
        depth[d].pb(u);
        max_depth = max(max_depth, d);
        for (int v : adj[u])
        {
            if (v == p)
                continue;
            deg[u]++;
            dfs(v, u, d + 1);
        }
    };
    dfs(1, 0, 0);
    int k = 0;
    for (int i = 0; i <= max_depth; i++)
        k = max(k, (int)depth[i].size());
    for (int i = 1; i <= n; i++)
        k = max(k, deg[i] + 1);

    vector<int> col(n + 1, 0);
    vector<int> nod_col(k + 1, 0);
    for (int i = 0; i <= max_depth; i++)
    {
        if (sz(depth[i]) == 0)
            continue;
        int m = sz(depth[i]);
        fr1(j, 0, m)
        {
            int x = depth[i][j];
            col[x] = j + 1;
            nod_col[j + 1] = x;
        }

        for (int v : depth[i])
        {
            if (col[v] == col[parent[v]])
            {
                int old_c = col[v];
                for (int c = 1; c <= k; c++)
                {
                    if (c == old_c)
                        continue;
                    int u = nod_col[c];
                    if (u != 0 && parent[u] == parent[v])
                        continue;
                    col[v] = c;
                    nod_col[c] = v;

                    if (u != 0)
                    {
                        col[u] = old_c;
                        nod_col[old_c] = u;
                    }
                    else
                        nod_col[old_c] = 0;
                    break;
                }
            }
        }
        for (int v : depth[i])
            nod_col[col[v]] = 0;
    }

    cout << k << '\n';
    vi2 ans(k + 1);
    fr(1, n + 1)
    {
        ans[col[i]].pb(i);
    }

    fr(1, k + 1)
    {
        cout << sz(ans[i]) << ' ';
        print(ans[i]);
    }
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