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
    vi ind(n + 1, 0);
    fr(0, n - 1)
    {
        int u, v;
        cin >> u >> v;
        ind[u]++;
        ind[v]++;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    if (n <= 2)
    {
        YES;
        return;
    }

    vi weight(n + 1, 1);
    priority_queue<pii, vector<pii>, greater<pii>> q;
    for (int i = 1; i <= n; i++)
        if (ind[i] == 1)
            q.push({1, i});

    vector<bool> visited(n + 1, false);
    int rem=n;
    // bool ok=false;

    while(!q.empty()&&rem>1){
        auto [w,node]=q.top();
        q.pop();
        if(visited[node]) continue;
        visited[node]=true;
        rem--;
        int nei=-1;
        for(int v:adj[node]){
            if(!visited[v]){
                nei=v; break;
            }
        }
        if(nei==-1){NO; return;}
        if(weight[nei]<w){NO; return;}
        weight[nei]+=w;
        ind[nei]--;
        if(ind[nei]==1) q.push({weight[nei],nei});
    }

    if(rem==1) YES;
    else NO;

    // bool ok = true;
    // for (int i = 1; i <= n; i++)
    // {
    //     if (ind[i] > 1)
    //     {
    //         int leaf_count = 0;
    //         for (int v : adj[i])
    //         {
    //             if (ind[v] == 1)
    //                 leaf_count++;
    //         }
    //         if (leaf_count < 1)
    //         {
    //             ok = false;
    //             break;
    //         }
    //     }
    // }

    // if (dfs(dfs, root, -1))
    //     YES;
    // else
    //     NO;
    // // vi dp(n + 1, 0);
    // // vi other_leaf(n + 1, 0);
    // // auto dfs = [&](auto &self, int u, int p) -> bool
    // // {
    // //     bool valid = false;
    // //     for (int v : adj[u])
    // //     {
    // //         if (v == p)
    //             continue;
    //         // if (ind[v] == 1)
    //         //     valid = true;
    //         if (!self(self, v, u))
    //             return false;
    //         if (ind[v] == 1)
    //             valid = true;
    //     }
    //     if (!valid && ind[u] != 1)
    //         return false;
    //     return true;
    // };

    // if (dfs(dfs, root, -1))
    //     YES;
    // else
    // NO;
}

int main()
{
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--)
        solve();
    return 0;
}