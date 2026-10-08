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

class segment_tree
{
    vi tree, tree_min, tree_max;
    int n;
    vi reg;

public:
    segment_tree(int n) : n(n)
    {
        tree.resize(4 * n);
        tree_min.resize(4 * n);
        tree_max.resize(4 * n);
        reg.resize(n);
    }

    void build(int node, int start, int end)
    {
        if (start == end)
        {
            tree[node] = reg[start];
            tree_min[node] = reg[start];
            tree_max[node] = reg[start];
        }
        else
        {
            int mid = (start + end) / 2;
            build(2 * node, start, mid);
            build(2 * node + 1, mid + 1, end);
            tree[node] = tree[2 * node] + tree[2 * node + 1];
            tree_min[node] = min(tree_min[2 * node], tree[2 * node] + tree_min[2 * node + 1]);
            tree_max[node] = max(tree_max[2 * node], tree[2 * node] + tree_max[2 * node + 1]);
        }
    }
    void regular_string(string &s)
    {
        for (int i = 0; i < n; i++)
        {
            reg[i] = (s[i] == '(') ? 1 : -1;
        }
        build(1, 0, n - 1);
    }

    int query_cnt(int l, int r)
    {
    }

    void query(int node, int start, int end, int l, int r, int &sum)
    {
        if (r < start || end < l)
            return;
        if (l <= start && end <= r)
        {
            sum += tree[node];
            return;
        }
        int mid = (start + end) / 2;
        query(2 * node, start, mid, l, r, sum);
        query(2 * node + 1, mid + 1, end, l, r, sum);
    }
    void query_min(int node, int start, int end, int l, int r, int &min_val, int &sum)
    {
        if (r < start || end < l)
            return;
        if (l <= start && end <= r)
        {
            min_val = min(min_val, sum + tree_min[node]);
            sum += tree[node];
            return;
        }
        int mid = (start + end) / 2;
        query_min(2 * node, start, mid, l, r, min_val, sum);
        query_min(2 * node + 1, mid + 1, end, l, r, min_val, sum);
    }
    void query_max(int node, int start, int end, int l, int r, int &max_val, int &sum)
    {
        if (r < start || end < l)
            return;
        if (l <= start && end <= r)
        {
            max_val = max(max_val, sum + tree_max[node]);
            sum += tree[node];
            return;
        }
        int mid = (start + end) / 2;
        query_max(2 * node, start, mid, l, r, max_val, sum);
        query_max(2 * node + 1, mid + 1, end, l, r, max_val, sum);
    }
};

void solve()
{
    string s;
    cin >> s;

    // segment_tree st(sz(s));
    // st.regular_string(s);
    // // count the pairs l and r such that s[1..l-1]+reverse(s[l..r])+s[r+1..n] is a valid bracket sequence
    vi reg(sz(s) + 1, 0);
    vi2 pos(sz(s) + 1, vi());
    pos[0].pb(0);
    for (int i = 0; i < sz(s); i++)
    {
        reg[i + 1] = reg[i] + (s[i] == '(' ? 1 : -1);
        pos[reg[i + 1]].pb(i + 1);
    }
    ll count = 0;
    int n = sz(s);
    for (int i = 0; i < n; i++)
    {
        int cur = reg[i];
        int lim = cur * 2 + 1;
        int idx = n + 1;
        if (lim <= n && !pos[lim].empty())
        {
            auto it = upper_bound(all(pos[lim]), i);
            if (it != pos[lim].end())
                idx = *it;
        }

        auto it = upper_bound(all(pos[cur]), i);
        auto it2 = lower_bound(all(pos[cur]), idx);
        if (it < it2)
            count += distance(it, it2);
    }

    cout << count << endl;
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