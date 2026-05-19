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

#define YES cout << "Yes\n"
#define NO cout << "No\n"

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
    vector<string> a(n);
    read(a);
    // vector<set<int>> adj(n);

    vi out(n, 0);
    int cnt = 0;
    fr(0, n) if (a[i][i] != '1')
    {
        NO;
        return;
    }
    fr(0, n) fr1(j, 0, n)
    {
        if (a[i][j] == '1' && i != j)
        {
            // cnt++;
            // adj[i].insert(j);
            out[i]++;
        }
        // else if (i == j && a[i][j] != '1')
        // {
        //     NO;
        //     return;
        // }
    }
    vi p(n);
    iota(all(p), 0);
    sort(all(p), [&](int i, int j)
         { return out[i] > out[j]; });

    vector<pii> edges;
    fr(0, n)
    {
        vector<int> x;
        fr1(j, 0, n)
        {
            int v = p[j];
            if (v == i)
                continue;

            if (a[i][v] == '1')
            {
                bool ok = true;
                for (int c : x)
                {
                    if (a[c][v] == '1')
                    {
                        ok = false;
                        break;
                    }
                }
                if (ok)
                {
                    x.pb(v);
                    edges.pb({i, v});
                    if (edges.size() >= n)
                    {
                        NO;
                        return;
                    }
                }
            }
        }
    }
    if (edges.size() != n - 1)
    {
        NO;
        return;
    }

    // for(int i=0;i<n;i++)adj[i].clear();
    // for(auto [u, v]: edges)adj[u].insert(v);
    vi2 graph(n);
    for (auto [u, v] : edges)
        graph[u].push_back(v), graph[v].push_back(u);

    vector<bool> visited(n, false);
    // cycle detection
    function<bool(int, int)> dfs = [&](int u, int parent)
    {
        visited[u] = true;
        for (int v : graph[u])
        {
            if (v == parent)
                continue;
            if (visited[v])
            {
                // NO;
                return false;
            }
            if (!dfs(v, u))
                return false;
        }
        return true;
    };

    if (!dfs(0, -1))
    {
        NO;
        return;
    }
    fr(0, n) if (!visited[i])
    {
        NO;
        return;
    }

    for (int i = 0; i < n; i++)
        graph[i].clear();
    for (auto [u, v] : edges)
        graph[u].push_back(v);

    // construct reach
    fr(0, n)
    {
        vector<bool> visited(n, false);
        function<void(int)> dfs = [&](int u)
        {
            visited[u] = true;
            for (int v : graph[u])
                if (!visited[v])
                    dfs(v);
        };
        dfs(i);
        fr1(j, 0, n)
        {
            if (visited[j] != (a[i][j] == '1'))
            {
                NO;
                return;
            }
        }
    }

    sort(all(edges));
    YES;
    for (auto [u, v] : edges)
        cout << u + 1 << ' ' << v + 1 << endl;

    // queue<int> q;
    // vector<pii> edges;
    // fr(0, n) if (out[i] == 0)
    // {
    //     cout << i << '\n';
    //     q.push(i);
    // }
    // while (!q.empty())
    // {
    //     int u = q.front();
    //     q.pop();
    //     for (int v : adj[u])
    //     {
    //         out[v]--;
    //         if (out[v] == 0)
    //         {
    //             q.push(v);
    //             edges.push_back({u, v});
    //         }
    //     }
    // }

    // for (int i = 0; i < n; i++)
    // {
    //     if (out[i] != 0)
    //     {
    //         cout << "NO\n";
    //         return;
    //     }
    // }
    // if (edges.size() != n - 1)
    // {
    //     NO;
    //     return;
    // }
    // sort(all(edges));

    // YES;
    // for (auto [u, v] : edges)
    //     cout << u + 1 << ' ' << v + 1 << endl;

    // YES;
    // set<pii> edges;
    // int cnt = 0;
    // fr(0, n)
    // {
    //     fr1(j, 0, n)
    //     {
    //         if (a[i][j] == '1')
    //         {
    //             if (edges.count({j, i}))
    //             {
    //                 NO;
    //                 return;
    //             }
    //             cnt++;
    //             adj[i].insert(j);
    //             edges.insert({i, j});
    //         }
    //         else if (i == j && a[i][j] != '1')
    //         {
    //             NO;
    //             return;
    //         }
    //     }
    // }

    // if (cnt != n - 1 + n)
    // {
    //     NO;
    //     return;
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