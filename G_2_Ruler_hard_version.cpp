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
    int x;
    int ans = -1;
    int st = 2, end = 999;
    // int ans = -1;
    // for (int i = 0; i < 6; i++)
    // {
    //     int div = (end - st) / 3;
    //     cout << "? " << st + div << ' ' << end - div << endl;
    //     cout.flush();
    //     cin >> x;
    //     if (x == (st + div) * (end - div))
    //     {
    //         // ans = end - div + 1;
    //         st = end - div;
    //     }
    //     else if (x == (st + div + 1) * (end - div + 1))
    //     {
    //         // ans = st + div;
    //         end = st + div;
    //     }
    //     else
    //     {
    //         // ans = st + div + 1;
    //         st = st + div;
    //         end = end - div;
    //     }
    // }

    // if (end - st == 2)
    // {
    //     cout << "? 1 " << st + 1 << endl;
    //     cout.flush();
    //     cin >> x;
    //     if (x == st + 1)
    //         st++;
    //     else
    //         end = st + 1;
    // }

    for (int i = 0; i < 7; i++)
    {
        int mid = (st + end) / 2;

        cout << "? " << mid << " " << mid + 1 << '\n';
        cout.flush();

        cin >> x;

        if (x == mid * (mid + 1))
        {
            st = mid + 2;
        }
        else if (x == mid * (mid + 2))
        {
            ans = mid + 1;
            break;
        }
        else
        {
            end = mid;
        }
    }
    if (ans == -1)
    {
        ans = st;
    }
    cout << "! " << ans << '\n';
    cout.flush();

    // while (end - st > 1)
    // {
    //     int div = (end - st) / 3;
    //     if (div == 0)
    //         div = 1;

    //     cout << "? " << st + div << ' ' << end - div << endl;
    //     cout.flush();
    //     cin >> x;

    //     if (x == (st + div) * (end - div))
    //     {
    //         // ans = end - div + 1;
    //         st = end - div;
    //     }
    //     else if (x == (st + div + 1) * (end - div + 1))
    //     {
    //         // ans = st + div;
    //         end = st + div;
    //     }
    //     else
    //     {
    //         // ans = st + div + 1;
    //         st = st + div;
    //         end = end - div;
    //     }
    // }

    // cout << "! " << end << endl;
    // cout.flush();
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