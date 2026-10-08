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
const int MOD = 998244353;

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

// Comb comb(2e5 + 5);

struct Node
{
    int child[2];
    int cnt;
    Node()
    {
        child[0] = child[1] = -1;
        cnt = 0;
    }
};

vector<Node> node;
void add(int x)
{
    int cur = 0;
    for (int i = 31; i >= 0; i--)
    {
        int b = (x >> i) & 1;
        if (cur == -1)
            return;
        if (node[cur].child[b] == -1)
        {
            node[cur].child[b] = node.size();
            node.pb(Node());
        }
        cur = node[cur].child[b];
        node[cur].cnt++;
    }
}

void solve()
{
    node.clear();
    node.pb(Node());
    int n;
    cin >> n;
    vi a(n);
    read(a);

    fr(0, n) add(a[i]);

    // int cur=0;
    // int bit=0;
    // while(true){
    //     if(node[cur].child[0]==-1 && node[cur].child[1]==-1)break;
    //     if(node[cur].child[0]!=-1&&node[cur].child[1]!=-1){

    //     }
    // }
    ll ans = 0;
    auto cnt = [&](auto &self, int cur, int bit) -> void
    {
        if (node[cur].child[0] != -1 && node[cur].child[1] != -1)
        {
            ll c0 = node[node[cur].child[0]].cnt;
            ll c1 = node[node[cur].child[1]].cnt;
            ll pairs = mod_mul(c0, c1);
            ans = mod_add(ans, mod_mul(2 * bit + 3, pairs));
        }

        if (node[cur].child[0] == -1 && node[cur].child[1] == -1)
        {
            ll c = node[cur].cnt;
            ll pairs = mod_mul(c, c);
            ans = mod_add(ans, mod_mul(bit + 1, pairs));
        }
        if (node[cur].child[0] != -1)
            self(self, node[cur].child[0], bit);
        if (node[cur].child[1] != -1)
            self(self, node[cur].child[1], bit + 1);
    };
    // fuck question
    cnt(cnt, 0, 0);
    ans = mod_mul(ans, mod_inv(n));
    ans = mod_mul(ans, mod_inv(n));
    cout << ans << '\n';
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