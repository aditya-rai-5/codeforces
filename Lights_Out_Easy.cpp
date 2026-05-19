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
    int n, k;
    cin >> n >> k;
    string s;
    cin >> s;

    int mini = n + 1, maxi = 0;
    vi pref(n + 1, 0);

    for (int i = 1; i <= n; i++)
    {
        if (s[i - 1] == '1')
        {
            mini = min(mini, i);
            maxi = max(maxi, i);
        }
        pref[i] = (pref[i - 1] + (s[i - 1] - '0')) % 2;
    }

    if (maxi == 0)
    {
        cout << 0 << '\n';
        return;
    }

    int m = pref[n];
    ll ans = LLONG_MAX;

    vll cost_r(n + 1, 0), cost_rb(n + 1, 0), cost_rc(n + 1, 0);
    for (int i = 1; i < n; i++)
    {
        if (i < k)
        {
            int R = pref[i];
            if (i >= mini && R == 0)
                R = 2;
            cost_r[i] = 2LL * R;
        }
        else
        {
            int p_b = (pref[i] + i - k) % 2;
            int R_b = (p_b == 1) ? 1 : 2;
            cost_rb[i] = 2LL * R_b - 1;

            int p_c = (pref[i] + m) % 2;
            int R_c = p_c;
            if (i < maxi && R_c == 0)
                R_c = 2;
            cost_rc[i] = 2LL * R_c;
        }
    }

    vll cost_l(n + 1, 0), cost_la(n + 1, 0), cost_lb(n + 1, 0);
    for (int i = 1; i < n; i++)
    {
        if (i >= k)
        {
            int R = (pref[i] + m) % 2;
            if (i < maxi && R == 0)
                R = 2;
            cost_l[i] = 2LL * R;
        }
        else
        {
            int R_a = pref[i];
            if (i >= mini && R_a == 0)
                R_a = 2;
            cost_la[i] = 2LL * R_a;

            int p_b = (((pref[i] + i - k + m) % 2) + 2) % 2;
            cost_lb[i] = 2LL * p_b + 1;
        }
    }

    vll prefR(n + 1, 0), prefR_B(n + 1, 0), prefR_C(n + 1, 0);
    vll prefL(n + 1, 0), prefL_A(n + 1, 0), prefL_B(n + 1, 0);

    for (int i = 1; i < n; i++)
    {
        prefR[i] = prefR[i - 1] + cost_r[i];
        prefR_B[i] = prefR_B[i - 1] + cost_rb[i];
        prefR_C[i] = prefR_C[i - 1] + cost_rc[i];

        prefL[i] = prefL[i - 1] + cost_l[i];
        prefL_A[i] = prefL_A[i - 1] + cost_la[i];
        prefL_B[i] = prefL_B[i - 1] + cost_lb[i];
    }

    auto f = [](const vll &p, int l, int r)
    {
        if (l > r)
            return 0LL;
        return p[r] - p[l - 1];
    };

    for (int i = 1; i <= n; i++)
    {
        if (abs(i - k) % 2 != m)
            continue;

        ll cost = 0;
        if (i >= k)
        {
            cost += f(prefR, 1, k - 1);
            cost += f(prefR_B, k, i - 1);
            cost += f(prefR_C, i, n - 1);
        }
        else
        {
            cost += f(prefL_A, 1, i - 1);
            cost += f(prefL_B, i, k - 1);
            cost += f(prefL, k, n - 1);
        }

        ans = min(ans, cost);
    }

    cout << ans << '\n';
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