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
    int l, r, n;
    cin >> l >> r >> n;

    vi bit_l(32, 0), bit_r(32, 0);
    for (int i = 0; i < 32; ++i)
    {
        bit_l[i] = (l >> i) & 1;
        bit_r[i] = (r >> i) & 1;
    }

    int first_diff = -1;
    bool ok = true;
    for (int i = 31; i >= 0; --i)
    {
        if (bit_l[i] == bit_r[i] && bit_l[i] == 1)
        {
            ok = false;
        }
        if (bit_l[i] != bit_r[i])
        {
            first_diff = i;
            break;
        }
    }
    if (!ok)
    {
        int first_one = -1;
        for (int i = 31; i >= 0; --i)
        {
            if (bit_l[i] == 1)
            {
                first_one = i;
                break;
            }
        }
        vector<int> ans;
        for (int i = first_one; i > first_diff; i--)
        {
            // if (bit_l[i] == 1)
            ans.pb(bit_l[i]);
        }
        for (int i = first_diff; i >= 0; i--)
        {
            ans.pb(0);
        }
        for (int i = 0; i < n; i++)
        {
            cout << ans[i % sz(ans)];
        }
        cout << '\n';
        return;
    }
    int first_onel = -1, first_oner = -1;
    for (int i = 31; i >= 0; i--)
    {
        if (bit_l[i] == 1 && first_onel == -1)
            first_onel = i;
        if (bit_r[i] == 1 && first_oner == -1)
            first_oner = i;
    }
    if (first_onel + 1 == first_oner)
    {
        int valx = (1LL << (first_onel + 1)) - 1;
        int tx = (first_oner + 1) % (first_onel + 1);

        for (int i = 0; i < 32; i++)
        {
            if ((valx >> (first_onel - tx)) & 1)
            {
                if ((valx ^ (1LL << (first_onel - tx))) >= l)
                {
                    valx ^= (1LL << (first_onel - tx));
                }
            }
            tx = (tx + first_oner + 1) % (first_onel + 1);
        }

        int p = (first_onel + 1) * (first_oner + 1);
        vi a(p), b(p);

        for (int i = 0; i <= first_oner; i++)
            a[i] = (i == 0 ? 1 : 0);
        for (int i = first_oner + 1; i < p; i++)
            a[i] = a[i - first_oner - 1];

        for (int i = 0; i <= first_onel; i++)
            b[i] = ((valx >> (first_onel - i)) & 1);
        for (int i = first_onel + 1; i < p; i++)
            b[i] = b[i - first_onel - 1];

        for (int i = 0; i < n; i++)
            cout << (a[i % p] & b[i % p]);
        cout << '\n';
    }
    else
    {
        ll lcm_r = -1;
        for (int i = first_onel + 1; i <= first_oner + 1; i++)
        {
            for (int j = i + 1; j <= first_oner + 1; j++)
            {
                ll lcm_val = (1ll * i * j) / gcd(i, j);
                if (lcm_val > lcm_r)
                    lcm_r = lcm_val;
            }
        }
        for (int i = 0; i < n; i++)
        {
            if (i % lcm_r == 0)
                cout << 1;
            else
                cout << 0;
        }
        cout << '\n';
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