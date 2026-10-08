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
    int m = (int)ceil(log2(n + 1));
    vector<string> a(m);
    read(a);
    int cnt = 0;

    sort(all(a));
    // do
    // {
    //     vector<bool> seen(n + 1, false);
    //     bool valid = true;

    //     for (int i = 0; i < n; i++)
    //     {
    //         int val = 0;
    //         for (int j = 0; j < m; j++)
    //             if (a[j][i] == '1')
    //                 val |= (1 << j);

    //         if (val < 1 || val > n || seen[val])
    //         {
    //             valid = false;
    //             break;
    //         }
    //         seen[val] = true;
    //     }

    //     if (valid)
    //         cnt++;
    // } while (next_permutation(all(a)));
    // vector<string> temp = a;
    // f(f, temp, 0, 0);
    vi cnt_arr(n, 0);
    // vi freq(5000, 0);
    auto dfs = [&](auto &self, int bit_idx, int used)
    {
        if (bit_idx == m)
        {
            cnt++;
            return;
        }
        int k = (1 << (bit_idx + 1));
        for (int i = 0; i < m; i++)
        {
            if (used & (1 << i))
                continue;
            if (i > 0 && a[i] == a[i - 1] && !(used & (1 << (i - 1))))
                continue;
            // vi next = cnt_arr;
            int freq[2048] = {0};
            for (int j = 0; j < n; j++)
            {
                if (a[i][j] == '1')
                    cnt_arr[j] |= (1 << bit_idx);
                freq[cnt_arr[j]]++;
            }
            bool valid = true;
            for (int j = 0; j < k; j++)
            {
                int val;
                if (j == 0)
                {
                    val = n / k;
                }
                else
                {
                    val = n / k + (j <= (n % k) ? 1 : 0);
                }
                if (freq[j] != val)
                {
                    valid = false;
                    break;
                }
            }
            if (valid)
                self(self, bit_idx + 1, used | (1 << i));
            for (int j = 0; j < n; j++)
                if (a[i][j] == '1')
                    cnt_arr[j] ^= (1 << bit_idx);
        }
    };
    dfs(dfs, 0, 0);

    cout << cnt << endl;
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