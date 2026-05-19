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
// #define endl '\n'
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

class SegmentTree2D
{
private:
    int n, m;
    vi2 tree;

    void build_y(int vx, int lx, int rx, int vy, int ly, int ry, vi2 &matrix)
    {
        if (ly == ry)
        {
            if (lx == rx)
            {
                tree[vx][vy] = matrix[lx][ly];
            }
            else
            {
                tree[vx][vy] = max(tree[2 * vx][vy], tree[2 * vx + 1][vy]);
            }
            return;
        }
        int mid = ly + (ry - ly) / 2;
        build_y(vx, lx, rx, 2 * vy, ly, mid, matrix);
        build_y(vx, lx, rx, 2 * vy + 1, mid + 1, ry, matrix);
        tree[vx][vy] = max(tree[vx][2 * vy], tree[vx][2 * vy + 1]);
    }

    void build_x(int vx, int lx, int rx, vi2 &matrix)
    {
        if (lx != rx)
        {
            int mid = lx + (rx - lx) / 2;
            build_x(2 * vx, lx, mid, matrix);
            build_x(2 * vx + 1, mid + 1, rx, matrix);
        }
        build_y(vx, lx, rx, 1, 0, m - 1, matrix);
    }

    int query_y(int vx, int vy, int tly, int try_, int qly, int qry)
    {
        if (qly > qry)
            return -1;
        if (qly == tly && qry == try_)
            return tree[vx][vy];
        int mid = tly + (try_ - tly) / 2;
        return max(
            query_y(vx, 2 * vy, tly, mid, qly, min(qry, mid)),
            query_y(vx, 2 * vy + 1, mid + 1, try_, max(qly, mid + 1), qry));
    }

    int query_x(int vx, int tlx, int trx, int qlx, int qrx, int qly, int qry)
    {
        if (qlx > qrx)
            return -1;
        if (qlx == tlx && qrx == trx)
            return query_y(vx, 1, 0, m - 1, qly, qry);
        int mid = tlx + (trx - tlx) / 2;
        return max(
            query_x(2 * vx, tlx, mid, qlx, min(qrx, mid), qly, qry),
            query_x(2 * vx + 1, mid + 1, trx, max(qlx, mid + 1), qrx, qly, qry));
    }

public:
    SegmentTree2D(vi2 &matrix)
    {
        n = matrix.size();
        m = matrix[0].size();
        tree.assign(4 * n, vector<int>(4 * m, -1));
        build_x(1, 0, n - 1, matrix);
    }

    int query(int qlx, int qrx, int qly, int qry)
    {
        if (qlx > qrx || qly > qry)
            return -1;
        return query_x(1, 0, n - 1, qlx, qrx, qly, qry);
    }
};

// void solve()
// {

// }

// int main()
// {
//     fast_io();
//     int t = 1;
//     cin >> t;
//     while (t--)
//         solve();
//     return 0;
// }

class Solution
{
public:
    vll pref, pw;
    ll base = 1e9 + 7;
    void build(vi &a, int n)
    {
        pw[0] = 1;
        for (int i = 0; i < n; i++)
        {
            pref[i + 1] = pref[i] * base + a[i] + 7;
            pw[i + 1] = pw[i] * base;
        }
    }
    bool f(int len, vi &a)
    {
        int n = a.size();

        // map<vi, int> mp;

        // for (int i = 0; i + len - 1 < n; i++)
        // {
        //     vi temp;

        //     for (int j = i; j < i + len; j++)
        //         temp.push_back(a[j]);

        //     mp[temp]++;
        // }

        // for (int i = 0; i + len - 1 < n; i++)
        // {
        //     vi temp;

        //     for (int j = i; j < i + len; j++)
        //         temp.push_back(a[j]);

        //     if (mp[temp] == 1)
        //         return true;
        // }

        // optimized what the hell is this algo
        map<ll, int> mp;

        auto getHash = [&](int l, int r)
        {
            return pref[r + 1] - pref[l] * pw[r - l + 1];
        };

        for (int i = 0; i < n - len + 1; i++)
        {
            ll h = getHash(i, i + len - 1);
            mp[h]++;
        }

        for (int i = 0; i < n - len + 1; i++)
        {
            ll h = getHash(i, i + len - 1);
            if (mp[h] == 1)
                return true;
        }

        return false;
    }
    int smallestUniqueSubarray(vector<int> &a)
    {
        int n = a.size();
        map<int, vector<int>> mp;
        for (int i = 0; i < n; i++)
        {
            // q[a[i]].push(i);
            mp[a[i]].push_back(i);
        }

        // int ans = n;
        // int cur_len=0;
        // for (int i = 0; i < n; i++)
        // {
        //     if (!binary_search(all(mp[a[i]]), i))
        //     {
        //         continue;
        //     }

        // }
        pref.resize(n + 1), pw.resize(n + 1);
        build(a, n);
        int st = 1, end = n;
        int ans = n;
        while (end >= st)
        {
            int mid = (st + end) / 2;
            if (f(mid, a))
            {
                ans = mid;
                end = mid - 1;
            }
            else
                st = mid + 1;
        }

        return ans;
    }
};