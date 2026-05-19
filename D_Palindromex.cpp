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

void solve()
{
    int n;
    cin >> n;
    n *= 2;
    vi a(n);
    read(a);
    int idx = -1;
    for (int i = 0; i < n; i++)
    {
        if (a[i] == 0)
        {
            idx = i;
            break;
        }
    }

    int k = 0;
    set<int> s;
    while (true)
    {
        if (idx + k < n && idx - k >= 0 && a[idx + k] == a[idx - k])
        {
            s.insert(a[idx + k]);
            k++;
        }
        else
            break;
    }

    int ans = 0;
    while (s.find(ans) != s.end())
    {
        ans++;
    }

    int idx2;
    for (int i = idx + 1; i < n; i++)
    {
        if (a[i] == 0)
        {
            idx2 = i;
            break;
        }
    }

    set<int> s2;
    k = 0;
    while (true)
    {
        if (idx2 + k < n && idx2 - k >= 0 && a[idx2 + k] == a[idx2 - k])
        {
            s2.insert(a[idx2 + k]);
            k++;
        }
        else
            break;
    }
    int ans2 = 0;
    while (s2.find(ans2) != s2.end())
    {
        ans2++;
    }

    int dif = idx2 - idx;
    if (dif % 2 == 0)
    {
        int mid = (idx + idx2) / 2;
        k = 0;
        set<int> s3;
        while (true)
        {
            if (mid + k < n && mid - k >= 0 && a[mid + k] == a[mid - k])
            {
                s3.insert(a[mid + k]);
                k++;
            }
            else
                break;
        }
        int ans3 = 0;
        while (s3.find(ans3) != s3.end())
        {
            ans3++;
        }
        ans = max(ans, ans3);
    }
    else
    {
        int mid1 = (idx + idx2) / 2;
        int mid2 = mid1 + 1;
        k = 0;
        set<int> s3;
        while (true)
        {
            if (mid2 + k < n && mid1 - k >= 0 && a[mid2 + k] == a[mid1 - k])
            {
                s3.insert(a[mid2 + k]);
                k++;
            }
            else
                break;
        }
        int ans3 = 0;
        while (s3.find(ans3) != s3.end())
        {
            ans3++;
        }
        ans= max(ans, ans3);
    }

    cout << max(ans, ans2) << endl;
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