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

// ll n, q;
// ll idx, power;
// ll above;
// ll divide(vll &a, ll st, ll end)
// {
//     if (end == st)
//     {
//         if (end == idx)
//             return power;
//         return a[end];
//     }
//     ll mid = (st + end) / 2;
//     ll k = divide(a, st, mid);
//     ll p = divide(a, mid + 1, end);
//     ll ans = k ^ p;
//     // if (k >)
//     if (idx > mid)
//     {
//         if (k >= p)
//         {
//             above += (mid - st + 1);
//         }
//     }
//     else
//     {
//         if (p > k)
//             above += (end - mid);
//     }
//     return ans;
// }

// vll a;
struct SegTree
{
    int n;
    vector<long long> seg;
    // const long long INF = (long long)1e18;

    void build(int idx, int l, int r, const vector<long long> &a)
    {
        if (l == r)
        {
            seg[idx] = a[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(idx << 1, l, mid, a);
        build(idx << 1 | 1, mid + 1, r, a);
        seg[idx] = seg[idx << 1] ^ seg[idx << 1 | 1];
    }

    // long long query(int idx, int l, int r, int ql, int qr)
    // {
    //     if (qr < l || r < ql)
    //         return INF;
    //     if (ql <= l && r <= qr)
    //         return seg[idx];
    //     int mid = (l + r) >> 1;
    //     return query(idx << 1, l, mid, ql, qr) ^
    //            query(idx << 1 | 1, mid + 1, r, ql, qr);
    // }

    // void update(int idx, int l, int r, int pos, long long val)
    // {
    //     if (l == r)
    //     {
    //         seg[idx] = val;
    //         return;
    //     }
    //     int mid = (l + r) >> 1;
    //     if (pos <= mid)
    //         update(idx << 1, l, mid, pos, val);
    //     else
    //         update(idx << 1 | 1, mid + 1, r, pos, val);
    //     seg[idx] = seg[idx << 1] ^ seg[idx << 1 | 1];
    // }

    ll cnt(int idx, int st, int end, int target, ll dif)
    {
        if (st == end)
            return 0;
        int mid = (end + st) / 2;
        ll left = seg[idx << 1];
        ll right = seg[idx << 1 | 1];
        if (target <= mid)
            left ^= dif;
        else
            right ^= dif;
        if (target <= mid)
        {
            if (right > left)
                return (end - mid) + cnt(idx << 1, st, mid, target, dif);
            else
                return cnt(idx << 1, st, mid, target, dif);
        }
        else
        {
            if (left >= right)
                return (mid - st + 1) + cnt(idx << 1 | 1, mid + 1, end, target, dif);
            else
                return cnt(idx << 1 | 1, mid + 1, end, target, dif);
        }
    }

public:
    SegTree(int _n = 0)
    {
        init(_n);
    }

    void init(int _n)
    {
        n = _n;
        seg.assign(4 * n, 0);
    }
    void build(const vector<long long> &a)
    {
        build(1, 0, n - 1, a);
    }

    // long long query(int l, int r)
    // {
    //     return query(1, 0, n - 1, l, r);
    // }

    // void update(int pos, long long val)
    // {
    //     update(1, 0, n - 1, pos, val);
    // }

    ll count(int idx, int power, vll &a)
    {
        int dif = a[idx] ^ power;
        return cnt(1, 0, n - 1, idx, dif);
    }
};
void solve()
{
    int n, q;
    cin >> n >> q;
    int sz = 1 << n;
    vll a(sz);
    read(a);

    SegTree tree(sz);
    tree.build(a);
    while (q--)
    {
        ll idx, power;
        cin >> idx >> power;
        idx--;
        cout << tree.count(idx, power, a) << endl;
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