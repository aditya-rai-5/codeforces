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
    int n;
    vi tree;

public:
    segment_tree(int n) : n(n), tree(4 * n + 1, 0) {}

    void update(int node, int l, int r, int idx, int val)
    {
        if (l == r)
        {
            tree[node] += val;
            return;
        }
        int mid = (l + r) / 2;
        if (idx <= mid)
        {
            update(2 * node, l, mid, idx, val);
        }
        else
        {
            update(2 * node + 1, mid + 1, r, idx, val);
        }
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    int q(int node, int l, int r, int ql, int qr)
    {
        if (ql > r || qr < l)
            return 0;
        if (ql <= l && r <= qr)
            return tree[node];
        int mid = (l + r) / 2;
        return q(2 * node, l, mid, ql, qr) + q(2 * node + 1, mid + 1, r, ql, qr);
    }

    int find_kth(int node, int l, int r, int k)
    {
        if (l == r)
            return l;
        int mid = (l + r) / 2;
        if (tree[2 * node + 1] >= k)
            return find_kth(2 * node + 1, mid + 1, r, k);
        else
            return find_kth(2 * node, l, mid, k - tree[2 * node + 1]);
    }
};

void solve()
{
    int n;
    cin >> n;

    vi p(n + 1, 0);
    vi s(n + 1, 0);
    fr(1, n + 1)
    {
        char c;
        cin >> c;
        if (c == 'p')
            cin >> p[i];
        else
            cin >> s[i];
    }

    int l = 0;
    vi inv(n + 1, 0);
    segment_tree st1(n);
    fr(1, n + 1)
    {
        if (p[i] == 0)
        {
            inv[i] = s[i] - l;
            l = s[i];
        }
        else
        {
            int x = st1.q(1, 1, n, p[i] + 1, n);
            inv[i] = x;
            l += x;
        }

        if (p[i])
            st1.update(1, 1, n, p[i], 1);
    }
    bool used[n + 1] = {false};
    fr(1, n + 1) if (p[i] > 0)
    {
        // cout << i << '\n';
        used[p[i]] = true;
    }

    segment_tree st(n);
    fr(1, n + 1) if (!used[i])
    {
        // cout << i << '\n';
        st.update(1, 1, n, i, 1);
    }
    for (int i = n; i >= 1; i--)
    {
        if (p[i] == 0)
        {
            ll inv_count = inv[i];
            p[i] = st.find_kth(1, 1, n, inv_count + 1);
            st.update(1, 1, n, p[i], -1);
        }
    }

    print(p, 1);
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