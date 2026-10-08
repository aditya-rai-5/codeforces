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

class Solution
{
    int ans = 0;
    const int s = 2e5 + 5;
    vector<int> tree[s];
    void build(int node, int start, int end, vector<int> &a)
    {
        if (start == end)
        {
            tree[node].push_back(a[start]);
            return;
        }
        int mid = (start + end) / 2;
        build(2 * node, start, mid, a);
        build(2 * node + 1, mid + 1, end, a);
        merge(tree[2 * node].begin(), tree[2 * node].end(),
              tree[2 * node + 1].begin(), tree[2 * node + 1].end(),
              back_inserter(tree[node]));
    }
    int q(int node, int start, int end, int l, int r, int x)
    {
        if (r < start || end < l)
            return 0;
        if (l <= start && end <= r)
        {
            return tree[node].end() - upper_bound(tree[node].begin(), tree[node].end(), x);
        }
        int mid = (start + end) / 2;
        return q(2 * node, start, mid, l, r, x) + q(2 * node + 1, mid + 1, end, l, r, x);
    }

public:
    int reversePairs(vector<int> &a)
    {
        int n = a.size();
        build(1, 0, n - 1, a);
        for(int i=0;i<n;i++)
        {
            ans += q(1, 0, n - 1, i + 1, n - 1, 2 * a[i]);
        }
        return ans;
    }
};

long long goodIntegers(long long l, long long r, int k)
{
    auto count = [&](long long x)
    {
        string s = to_string(x);
        int n = s.size();
        long long dp[25][10][2][2] = {0};
        dp[0][0][1][1] = 1;
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                for (int t = 0; t < 2; t++)
                {
                    for (int l = 0; l < 2; l++)
                    {
                        if (dp[i][j][t][l] == 0)
                            continue;
                        int limit = t ? s[i] - '0' : 9;
                        for (int d = 0; d <= limit; d++)
                        {
                            if (!l && abs(d - j) > k)
                                continue;

                            int next_t = t && (d == limit);
                            int next_l = l && (d == 0);

                            dp[i + 1][d][next_t][next_l] += dp[i][j][t][l];
                        }
                    }
                }
            }
        }
        long long ans = 0;
        for (int i = 0; i < 10; i++)
            for (int j = 0; j < 2; j++)
                for (int l = 0; l < 2; l++)
                    ans += dp[n][i][j][l];
        return ans;
    };
    return count(r) - count(l - 1);
}

int main()
{
    fast_io();
    int t = 1;
    // cin >> t;
    int l, r, k;
    cin >> l >> r >> k;
    cout << goodIntegers(l, r, k) << endl;
    // while (t--)
    // solve();
    return 0;
}