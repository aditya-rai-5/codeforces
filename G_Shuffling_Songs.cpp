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
    struct song
    {
        /* data */
        string genre, singer;
    };
    vector<song> songs(n);
    fr(0, n) cin >> songs[i].genre >> songs[i].singer;

    map<string, int> genre, singer;
    int g = 0, s = 0;
    fr(0, n)
    {
        if (genre.find(songs[i].genre) == genre.end())
            genre[songs[i].genre] = g++;
        if (singer.find(songs[i].singer) == singer.end())
            singer[songs[i].singer] = s++;
    }

    // vector<vector<int>> adj(g)
    vector<pii> a(n);
    fr(0, n) a[i] = {genre[songs[i].genre], singer[songs[i].singer]};

    int ans = 1;
    // for (int i = 0; i < n; i++)
    // {
    //     queue<pii> q;
    //     q.push(a[i]);
    //     set<int> visited;
    //     visited.insert(i);
    //     while (!q.empty())
    //     {
    //         auto [g1, s1] = q.front();
    //         q.pop();
    //         for (int j = 0; j < n; j++)
    //         {
    //             if (visited.count(j) == 0 && (a[j].fi == g1 || a[j].se == s1))
    //             {
    //                 visited.insert(j);
    //                 q.push(a[j]);
    //             }
    //         }
    //     }
    //     ans = max(ans, (int)visited.size());
    // }

    vector<vector<bool>> adj(n, vector<bool>(n, false));
    for (int i = 0; i < n; i++)
        fr1(j, 0, n) if (a[i].fi == a[j].fi || a[i].se == a[j].se)
            adj[i][j] = true;

    vector<vector<bool>> dp(1 << n, vector<bool>(n, false));
    for (int i = 0; i < n; i++)
        dp[1 << i][i] = true;

    fr(1, 1 << n)
        fr1(j, 0, n) if (dp[i][j])
            fr1(k, 0, n) if ((i & (1 << k)) == 0 && adj[j][k])
                dp[i | (1 << k)][k] = true;

    for (int i = 0; i < (1 << n); i++)
        for (int j = 0; j < n; j++)
            if (dp[i][j])
                ans = max(ans, __builtin_popcount(i));
    cout << n - ans << endl;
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