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
    ll n, m;
    cin >> n >> m;
    vll a(n);
    read(a);
    vll c(n);
    read(c);

    vector<pll> v(n);
    fr(0, n) v[i] = {a[i], c[i]};

    sort(all(v));
    ll ans = 0;
    for (int i = 0; i < n; i++)
    {
        auto [petal, quantity] = v[i];
        ll cur = min(m / petal, quantity) * petal;
        ans = max(ans, cur);

        if(i+1<n&&v[i+1].fi==petal+1){
            ll rem=m-cur;
            ll next_cost = min(rem / v[i + 1].fi, v[i + 1].se) * v[i + 1].fi;
            ll coin_left=m-next_cost-cur;
            ll t=min({min(m/petal, quantity),coin_left , v[i+1].se-min(rem/v[i+1].fi, v[i+1].se)});
            ans=max(ans,cur+next_cost+t);
        }
        // if (i + 1 < n && v[i + 1].fi == petal + 1)
        // {
        //     ll st = 0, end = min(m / petal, quantity);
        //     while (end - st > 2)
        //     {
        //         ll mid1 = st + (end - st) / 3;
        //         ll mid2 = end - (end - st) / 3;
        //         ll cost1 = mid1 * petal + min((m - mid1 * petal) / v[i + 1].fi, v[i + 1].se) * v[i + 1].fi;
        //         ll cost2 = mid2 * petal + min((m - mid2 * petal) / v[i + 1].fi, v[i + 1].se) * v[i + 1].fi;
        //         ans = max(ans, max(cost1, cost2));
        //         if (cost1 <= cost2)
        //             st = mid1;
        //         else
        //             end = mid2;
        //     }
        //     for (ll j = st; j <= end; j++)
        //     {
        //         ll cost = j * petal + min((m - j * petal) / v[i + 1].fi, v[i + 1].se) * v[i + 1].fi;
        //         ans = max(ans, cost);
        //     }
        // }
        // if(i>0 && v[i-1].fi == petal-1){
        //     ll st = 0, end = min(m / petal, quantity);
        //     while (end - st > 2)
        //     {
        //         ll mid1 = st + (end - st) / 3;
        //         ll mid2 = end - (end - st) / 3;
        //         ll cost1 = mid1 * petal + min((m - mid1 * petal) / v[i - 1].fi, v[i - 1].se) * v[i - 1].fi;
        //         ll cost2 = mid2 * petal + min((m - mid2 * petal) / v[i - 1].fi, v[i - 1].se) * v[i - 1].fi;
        //         ans = max(ans, max(cost1, cost2));
        //         if (cost1 <= cost2)
        //             st = mid1;
        //         else
        //             end = mid2;
        //     }
        //     for (ll j = st; j <= end; j++)
        //     {
        //         ll cost = j * petal + min((m - j * petal) / v[i - 1].fi, v[i - 1].se) * v[i - 1].fi;
        //         ans = max(ans, cost);
        //     }
        // }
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