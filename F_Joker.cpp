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
    int n, m, q;
    cin >> n >> m >> q;
    vector<pii> inter;
    inter.pb({m, m});
    fr(0, q)
    {
        int y;
        cin >> y;
        vector<pii> new_inter;
        bool ok = false;
        for (auto &p : inter)
        {
            if (p.fi > y)
                new_inter.pb({max(1, p.fi - 1), p.se});
            else if (p.se < y)
                new_inter.pb({p.fi, min(p.se + 1, n)});
            else
            {
                ok = true;
                if (p.fi != p.se)
                    new_inter.pb(p);
            }
        }

        if (ok)
        {
            new_inter.pb({1, 1});
            new_inter.pb({n, n});
        }

        sort(all(new_inter));
        inter.clear();
        for (auto &p : new_inter)
        {
            if (!inter.empty() && inter.back().se >= p.fi - 1)
                inter.back().se = max(inter.back().se, p.se);
            else
                inter.pb(p);
        }
        int ans = 0;
        for (auto p : inter)
            ans += p.se - p.fi + 1;
        cout << ans << ' ';
    }
    // set<int> s;
    // s.insert(m);
    // vi cur;
    // cur.pb(m);
    // for (int i = 0; i < q; i++)
    // {
    //     int y;
    //     cin >> y;
    //     for (int x : cur)
    //     {
    //         if (x == y)
    //         {
    //             if (s.find(n) == s.end())
    //             {
    //                 s.insert(n);
    //                 cur.pb(n);
    //             }
    //             if (s.find(1) == s.end())
    //             {
    //                 s.insert(1);
    //                 cur.pb(1);
    //             }
    //             continue;
    //         }
    //         if (x == n)
    //         {
    //             if (s.find(1) == s.end() && y != 1)
    //             {
    //                 s.insert(1);
    //                 cur.pb(1);
    //             }
    //         }
    //         else if (x == 1)
    //         {
    //             if (s.find(n) == s.end() && y != n)
    //             {
    //                 s.insert(n);
    //                 cur.pb(n);
    //             }
    //         }
    //         else
    //         {
    //             if (s.find(x - 1) == s.end() && y != n)
    //             {
    //                 s.insert(x - 1);
    //                 cur.pb(x - 1);
    //             }
    //             if (s.find(x + 1) == s.end() && y != 1)
    //             {
    //                 s.insert(x + 1);
    //                 cur.pb(x + 1);
    //             }
    //         }
    //     }
    //     cout << sz(s) << ' ';
    // }
    cout << '\n';
}

void solve2()
{
    int n;
    cin >> n;
    vll a(n);
    read(a);
    vll diff(n - 1);
    if(n==1){
        cout<<abs(a[0])<<'\n';
        return;
    }

    ll ans = 0;
    fr(0, n - 1)
    {
        diff[i] = a[i + 1] - a[i];
        ans += abs(diff[i]);
    }

    vll pref(n - 1), suff(n - 1);
    pref[0] = max<ll>(0LL, diff[0]);
    suff[n - 2] = min<ll>(0LL, diff[n - 2]);
    fr1(i, 1, n - 1) pref[i] = pref[i - 1] + max<ll>(0LL, diff[i]);
    for (int i = n - 3; i >= 0; i--)
        suff[i] = suff[i + 1] + min<ll>(0LL, diff[i]);
    ans += abs(a[0]+suff[0]);
    cout << ans << '\n';
}
int main()
{
    fast_io();
    int t = 1;
    cin >> t;
    while (t--)
        solve2();
    return 0;
}