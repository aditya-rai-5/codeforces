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
int n;
vi2 adj;
vi par, leaf, indeg;
int ans;
void bfs(int node, int par)
{
    leaf[node] = (indeg[node] == 1) ? 1 : 0;
    for (int x : adj[node])
    {
        if (x != par)
        {
            bfs(x, node);
            leaf[node] += leaf[x];
            ans += (leaf[x] % 2);
        }
    }
}

int add;
void dfs2(int node, int par, int cur)
{
    if (indeg[node] == 1)
    {
        add = min(add, cur);
        return;
    }
    for (int x : adj[node])
    {
        if (x != par)
        {
            dfs2(x, node, cur + (leaf[x] % 2 == 1 ? -1 : 1));
            // add += (leaf[x] % 2);
        }
    }
}

void solve()
{
    cin >> n;
    ans = 0;
    add = INF;
    par.clear();
    par.resize(n + 1, -1);
    leaf.clear();
    leaf.resize(n + 1, 0);
    indeg.clear();
    indeg.resize(n + 1, 0);
    adj.clear();
    adj.resize(n + 1);

    for (int i = 0; i < n - 1; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
        indeg[u]++;
        indeg[v]++;
    }

    // queue<pii> q;
    // int l = 0;
    // int root = -1;
    // for (int i = 1; i <= n; i++)
    // {
    //     if (indeg[i] == 1)
    //     {
    //         // q.push({i, 0});
    //         l++;
    //     }
    //     else if (root == -1)
    //         root = i;
    // }
    // vi dist(n + 1, INT_MAX);
    // while (!q.empty())
    // {
    // }
    // vi l;
    // for(int i=1;i<=n;i++)
    // {
    //     if(indeg[i] == 1)
    //         l.pb(i);
    // }

    // int root=1;
    // queue<int> q;
    // q.push(root);
    // vi dist(n + 1, INT_MAX);

    int root = -1;
    for (int i = 1; i <= n; i++)
    {
        if (indeg[i] > 1)
        {
            root = i;
            break;
        }
    }
    bfs(root, -1);
    if (leaf[root] % 2 == 0)
    {
        cout << ans << endl;
        return;
    }
    dfs2(root, -1, 0);
    cout << ans + add << endl;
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