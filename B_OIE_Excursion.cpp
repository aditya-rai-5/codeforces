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
    int n, m;
    cin >> n >> m;
    vi a(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    // map<int, int> mp;
    // set<int> st;
    int k = 1;
    int cur = a[1] % m;
    for (int i = 2; i <= n; i++)
    {
        if (a[i] % m == cur)
            k++;
        else
            cur = a[i] % m, k = 1;
        if (k == m)
        {
            NO;
            return;
        }
    }
    YES;
    // cur++;
    // else
    // {
    // }
    // cur =
    // st.insert(a[i] % m);
    // mp[a[i] % m]++;
    // if (i > m)
    // {
    //     mp[a[i - m] % m]--;
    //     if (mp[a[i - m] % m] == 0)
    //         st.erase(a[i - m] % m);
    // }
    // if (st.size() == m)
    // {
    //     NO;
    //     return;
    // }

    // int step = 0;
    // int cur = 0;
    // for (int i = 1; i <= n; i++)
    // {
    // while (true)
    // {
    //     if (step > 2 * n)
    //     {
    //         // cout << -1 << endl;
    //         NO;
    //         return;
    //     }
    //     if (cur == n)
    //     {
    //         YES;
    //         // cout <<  << endl;
    //         return;
    //     }
    //     if ((a[cur + 1] + step) % m != 0)
    //     {
    //         cur++;
    //         step++;
    //     }
    //     else
    //     {
    //         if ((a[cur + 1] + step) % m == 0)
    //         {
    //             if (cur > 0)
    //             {
    //                 if ((a[cur] + step) % m == 0)
    //                 {
    //                     step++;
    //                     cur--;
    //                 }
    //                 else
    //                 {
    //                     step++;
    //                 }
    //             }
    //             else
    //             {
    //                 step++;
    //             }
    //         }
    //     }
    // }
    // // }

    // if (m > n)
    // {
    //     YES;
    //     return;
    // }

    // set<int> st;
    // for (int i = 1; i <= n; i++)
    // {
    //     st.insert(((-(a[i] + i)) % m + m) % m);
    //     if (st.size() == m)
    //     {
    //         NO;
    //         return;
    //     }
    // }

    // int cur = (a[1] + 1) % 2;
    // for (int i = 2; i <= n; i++)
    //     if ((a[i] + i) % 2 != cur)
    //     {
    //         NO;
    //         return;
    //     }

    // YES;
    // cout << step << endl;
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