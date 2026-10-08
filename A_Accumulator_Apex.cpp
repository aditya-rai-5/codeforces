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
    ll x, k;
    cin >> x >> k;
    // vll2 list(k + 1, vll());
    // fr(1, k + 1)
    // {
    //     int l;
    //     cin >> l;
    //     list[i].resize(l);
    //     read(list[i]);
    // }

    // vll2 pref_sum(k + 1, vll());
    vector<vector<pll>> a(k+1);
    // pref_sum[i].resize(list[i].size() + 1);
    // ll cur_sum = 0, mx_sum = 0, mn_sum = -LINF, cur_mn = -LINF;
    // fr1(j, 1, sz(list[i]) + 1)
    // {
    //     cur_sum += list[i][j - 1];
    //     cur_mn = min(cur_mn, cur_sum);
    //     if (cur_sum > mx_sum)
    //         mx_sum = cur_sum, mn_sum = cur_mn;
    // }
    // if (mx_sum > 0)
    //     a.pb({mx_sum, mn_sum});

    // auto it = max_element(all(pref_sum[i])) - pref_sum[i].begin();
    // ll mn = 0;
    // for (int j = 0; j < it; j++)
    //     mn = min(mn, pref_sum[i][j]);

    // a.pb({*max_element(all(pref_sum[i])), mn});
    fr1(j, 1, k + 1)
    {
        ll l;
        cin >> l;
        ll cur_sum = 0, cur_mn = 0;
        for (ll i = 0; i < l; i++)
        {
            ll x;
            cin >> x;
            cur_sum += x;
            cur_mn = min(cur_mn, cur_sum);
            // if (cur_sum > mx_sum)
            //     mx_sum = cur_sum, mn_sum = cur_mn;
            if (cur_sum > 0)
            {
                a[j].pb({cur_sum, cur_mn});
                cur_sum = 0;
                cur_mn = 0;
            }
        }
        // if (mx_sum > 0)
        //     a.pb({mx_sum, mn_sum});
    }

    struct Cmp
    {
        bool operator()(const pair<pll, ll> &a, const pair<pll, ll> &b) const
        {
            return a.fi.se < b.fi.se;
        }
    };

    priority_queue<pair<pll, int>, vector<pair<pll, int>>, Cmp> pq;
    // int i=0;
    for (int i = 1; i <= k; i++)
        if(!a[i].empty())
            pq.push({a[i][0], i});

    vll cnt(k + 1, 0);
    while (!pq.empty() && x + pq.top().fi.se >= 0)
    {
        auto [p, idx] = pq.top();
        pq.pop();
        x += p.fi;
        cnt[idx]++;
        if (cnt[idx] < a[idx].size())
            pq.push({a[idx][cnt[idx]], idx});
    }

    cout << x << '\n';
}

int main()
{
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--)
        solve();
    return 0;
}