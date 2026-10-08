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

mt19937 gen(chrono::steady_clock::now().time_since_epoch().count());
void solve()
{
    // random number generator
    int x = (1 << 29);
    cout << x << '\n';
    cout.flush();
    int o;
    cin >> o;
    if (o == -1)
        exit(0);
    int m1 = 0, m2 = 0;
    if (o == 0)
    {
        m2 = x;
        cout << m1 << ' ' << m2 << '\n';
        cout.flush();
        int ans;
        cin >> ans;
        if (ans == -1)
            exit(0);
        int v1 = ans;
        int v2 = ans ^ m2;
        if ((v1 & x) == 0)
            cout << 0 << endl;
        else
            cout << 1 << endl;
        cout.flush();
        return;
    }
    else if (o != x)
    {
        m2 = 1;
        cout << m1 << ' ' << m2 << '\n';
        cout.flush();
        int ans;
        cin >> ans;
        if (ans == -1)
            exit(0);
        int v1 = ans;
        int v2 = ans ^ m2;
        if ((v1 | x) == o)
            cout << 0 << endl;
        else
            cout << 1 << endl;
        cout.flush();
        return;
    }
    uniform_int_distribution<int> dis(1, x - 1);
    m2 = x | dis(gen);
    cout << m1 << ' ' << m2 << '\n';
    cout.flush();
    int ans;
    cin >> ans;
    if (ans == -1)
        exit(0);
    int v1 = ans;
    int v2 = ans ^ m2;
    if ((v1 | x) == x)
        cout << 0 << '\n';
    else if ((v2 | x) == x)
        cout << 1 << '\n';
    else if ((v1 & x) == x)
        cout << 0 << '\n';
    else
        cout << 1 << '\n';
    cout.flush();
    // else
    // {
    //     // uniform_int_distribution<int> dis(1, (1 << 30) - 1);
    //     // // m2 = dis(gen);
    //     // do
    //     // {
    //     //     m2 = dis(gen);
    //     // } while ((m2 & x) == 0 || ((m2 >> 15) & x) == 0);
    //     // int m2= 123422;
    //     // for(int i=1;i<=25;i+=2){
    //     //     m2|=(1<<i);
    //     // }
    //     uniform_int_distribution<int> dis(1, x - 1);
    //     m1 = x | dis(gen);
    // }
    // cout << m1 << ' ' << m2 << '\n';
    // cout.flush();
    // int ans;
    // cin >> ans;
    // if (ans == -1)
    //     exit(0);
    // int v1 = m1 ^ ans;
    // int v2 = m2 ^ ans;
    // bool ok1 = ((v1 & x) == o) || ((v1 | x) == o);
    // bool ok2 = ((v2 & x) == o) || ((v2 | x) == o);
    // if (ok1 && !ok2)
    //     cout << 0 << endl;
    // else
    //     cout << "1\n";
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