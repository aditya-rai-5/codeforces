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

    auto q = [&](int x, int y) -> int
    {
        cout << "? " << x << ' ' << y << endl;
        cout.flush();
        int ans;
        cin >> ans;
        if (ans == -1)
        {
            exit(0);
        }
        return ans;
    };

    if (n == 3)
    {

        int x = q(1, 2);
        int y = q(2, 1);
        if (x != y)
        {
            int z = 3;
            int r3 = q(1, z);
            int r4 = q(z, 1);

            if (r3 != r4)
                cout << "! " << 1 << endl;
            else
                cout << "! " << 2 << endl;
        }
        else
            cout << "! " << 3 << endl;
        cout.flush();
        return;
    }

    if (n == 4)
    {

        int x = q(1, 2);
        int y = q(2, 1);
        if (x != y)
        {
            int z = 3;
            int r3 = q(1, z);
            int r4 = q(z, 1);

            if (r3 != r4)
                cout << "! " << 1 << endl;
            else
                cout << "! " << 2 << endl;
        }
        else
        {
            int z = 4;
            int r3 = q(1, z);
            int r4 = q(z, 1);

            if (r3 != r4)
                cout << "! " << 4 << endl;
            else
                cout << "! " << 3 << endl;
        }
        cout.flush();
        return;
    }

    int ans = -1;
    int limit = (n % 2 == 0) ? n - 2 : n - 5;

    for (int i = 1; i <= limit; i += 2)
    {
        int x = q(i, i + 1);
        int y = q(i + 1, i);
        if (x != y)
        {
            int z = (i == 1) ? 3 : 1;
            int r3 = q(i, z);
            int r4 = q(z, i);

            if (r3 != r4)
                ans = i;
            else
                ans = i + 1;
            break;
        }
    }
    if (ans == -1)
    {
        if (n % 2 == 0)
        {
            int x = q(1, n);
            int y = q(n, 1);
            if (x != y)
                ans = n;
            else
                ans = n - 1;
        }
        else
        {
            int a = n - 4, b = n - 3, c = n - 2, d = n - 1, e = n;
            int r1 = q(a, b);
            int r2 = q(b, c);
            int r3 = q(c, a);
            int zeros = (r1 == 0) + (r2 == 0) + (r3 == 0);

            if (zeros % 2 == 0)
            {
                int x = q(d, a);
                int y = q(a, d);
                if (x != y)
                    ans = d;
                else
                    ans = e;
            }
            else
            {
                int r4 = q(b, a);
                int r5 = q(a, c);

                if (r1 != r4 && r3 != r5)
                    ans = a;
                else if (r1 != r4)
                    ans = b;
                else
                    ans = c;
            }
        }
    }
    cout << "! " << ans << endl;
    cout.flush();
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