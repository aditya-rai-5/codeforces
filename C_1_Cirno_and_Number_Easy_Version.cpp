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
    ll a, n;
    cin >> a >> n;
    vll b(n);
    read(b);
    sort(all(b));

    string s = to_string(a);
    ll m = sz(s);

    vll ans;
    if (m > 1)
    {
        ll val = 0;
        fr(0, m - 1)
        {
            if (i == 0 && b.back() == 0)
                continue;
            val = val * 10 + b.back();
        }
        ans.push_back(val);
    }
    if (m < 18)
    {
        ll val = 0;
        ll f = (b[0] == 0 && n > 1) ? b[1] : b[0];
        if (f != 0)
        {
            val = f;
            fr(0, m)
            {
                val = val * 10 + b[0];
            }
            ans.pb(val);
        }
    }

    ll pref = 0;
    fr(0, m)
    {
        ll cur = s[i] - '0';
        for (ll x : b)
        {
            if (i == 0 && x == 0 && m > 1)
                continue;

            if (x < cur)
            {
                ll cur_val = pref * 10 + x;
                fr1(j, i + 1, m)
                {
                    cur_val = cur_val * 10 + b.back();
                }
                ans.pb(cur_val);
            }
            else if (x > cur)
            {
                ll cur_val = pref * 10 + x;
                fr1(j, i + 1, m) cur_val = cur_val * 10 + b[0];
                ans.pb(cur_val);
            }
            else
            {
                if (i == m - 1)
                {
                    ans.pb(pref * 10 + x);
                }
            }
        }

        // auto it = b.begin();

        if (binary_search(all(b), cur))
            pref = pref * 10 + cur;
        else
            break;
    }

    if (b[0] == 0)
        ans.pb(0);

    // if (m > 1)
    // {
    //     string t;
    //     fr(0, m - 1)
    //         t += to_string(b[1]);

    //     ans.pb(stoll(t));
    // }

    // string t;
    // if (b[0] != 0)
    //     fr(0, m)
    //         t += to_string(b[0]);
    // else
    // {
    //     t += to_string(b[1]);
    //     fr(0, m)
    //         t += to_string(b[0]);
    // }

    // ans.pb(stoll(t));

    // fr(0, m)
    // {
    //     bool ok = true;
    //     fr1(j, 0, i) if (s[j] - '0' != b[0] && s[j] - '0' != b[1])
    //     {
    //         ok = false;
    //         break;
    //     }

    //     if (!ok)
    //         break;

    //     for (ll x : b)
    //     {
    //         if (m > 1 && i == 0 && x == 0)
    //             continue;

    //         ll cur = s[i] - '0';
    //         if (x < cur)
    //         {
    //             string sub = s.substr(0, i) + to_string(x);
    //             fr1(j, i + 1, m)
    //                 sub += to_string(b[1]);
    //             ans.pb(stoull(sub));
    //         }
    //         else if (x > cur)
    //         {
    //             string sub = s.substr(0, i) + to_string(x);
    //             fr1(j, i + 1, m)
    //                 sub += to_string(b[0]);
    //             ans.pb(stoull(sub));
    //         }
    //         else
    //         {
    //             if (i == m - 1)
    //             {
    //                 string sub = s.substr(0, i) + to_string(x);
    //                 ans.pb(stoull(sub));
    //             }
    //         }
    //     }
    // }

    ll result = LLONG_MAX;
    for (ll x : ans)
        result = min(result, abs(a - x));

    cout << result << "\n";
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