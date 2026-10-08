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
    vector<pii> tree;
    int n;
    map<int, vi> pos;
    vi b;

    pii merge(const pii &a, const pii &b)
    {
        if (a.fi == b.fi)
            return {a.fi, a.se + b.se};
        if (a.se > b.se)
            return {a.fi, a.se - b.se};
        return {b.fi, b.se - a.se};
    }

    void build(int node, int st, int end, const vi &a)
    {
        if (st == end)
        {
            tree[node] = {a[st], 1};
            return;
        }
        int mid = (st + end) / 2;
        build(2 * node, st, mid, a);
        build(2 * node + 1, mid + 1, end, a);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    void update_tree(int node, int st, int end, int idx, int val)
    {
        if (st == end)
        {
            tree[node] = {val, 1};
            return;
        }
        int mid = (st + end) / 2;
        if (idx <= mid)
            update_tree(2 * node, st, mid, idx, val);
        else
            update_tree(2 * node + 1, mid + 1, end, idx, val);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    pii query_tree(int node, int st, int end, int l, int r)
    {
        if (r < st || l > end)
            return {-1, 0};
        if (l <= st && end <= r)
            return tree[node];
        int mid = (st + end) / 2;
        pii left = query_tree(2 * node, st, mid, l, r);
        pii right = query_tree(2 * node + 1, mid + 1, end, l, r);

        if (left.fi == -1)
            return right;
        if (right.fi == -1)
            return left;
        return merge(left, right);
    }

    int get_max(int val, int st, int end)
    {
        if (pos.find(val) == pos.end())
            return 0;
        auto &v = pos[val];
        auto it_r = upper_bound(all(v), end);
        auto it_l = lower_bound(all(v), st);
        return distance(it_l, it_r);
    }

public:
    segment_tree(int size, vi &a)
    {
        n = size;
        b = a;
        tree.resize(4 * n, {0, 0});
        for (int i = 0; i < n; i++)
        {
            pos[a[i]].pb(i);
        }
        build(1, 0, n - 1, a);
    }

    void update(int idx, int val)
    {
        int old = b[idx];
        if (old == val)
            return;

        auto &old_v = pos[old];
        old_v.erase(lower_bound(all(old_v), idx));

        auto &new_v = pos[val];
        new_v.insert(lower_bound(all(new_v), idx), idx);

        b[idx] = val;
        update_tree(1, 0, n - 1, idx, val);
    }

    void query(int l, int r)
    {
        pii res = query_tree(1, 0, n - 1, l, r);
        if (res.fi == -1 || res.se == 0)
        {
            cout << 1 << '\n';
            return;
        }

        int freq = get_max(res.fi, l, r);
        int len = r - l + 1;
        int th = (len + 1) / 2;

        if (freq > th)
        {
            cout << freq - th << ' ';
        }
        else
            cout << 1 << ' ';
    }
};

void solve()
{
    int n, q;
    cin >> n >> q;
    vi a(n);
    read(a);
    segment_tree st(n, a);
    while (q--)
    {
        int idx, val;
        cin >> idx >> val;
        idx--;
        st.update(idx, val);
        st.query(0, n - 1);
    }
    cout << '\n';
}

int main()
{
    // fast_io();
    int t = 1;
    cin >> t;
    while (t--)
        solve();
    return 0;
}