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
    int n, m;
    cin >> n >> m;
    // vi a(n), b(m);
    // read(a),;
    // mapi freq_a, freq_b;
    // for (int x : a)
    //     freq_a[x]++;
    // for (int x : b)
    //     freq_b[x]++;

    // mapi a;
    vi a(n);
    read(a);
    vi b(m);
    int max_b = 0;
    fr(0, m)
    {
        cin >> b[i];
        max_b = max(max_b, b[i]);
    }

    ll l = 1;
    for (int x : a)
    {
        l = lcm(l, x);
        if (l > max_b)
        {
            l = max_b + 1;
            break;
        }
    }

    sort(all(a));
    a.erase(unique(all(a)), a.end());
    vector<bool> divisible(max_b + 1, false);
    for(int i=0;i<sz(a);i++)
    {
        if(a[i]>max_b) break;
        if(divisible[a[i]]) continue;
        for(int j=a[i];j<=max_b;j+=a[i])
        {
            divisible[j]=true;
        }
    }


    int some = 0, all = 0, none = 0;
    for (int x : b)
    {
        if (divisible[x])
        {
            if (x % l == 0)
                all++;
            else
                some++;
        }
        else
            none++;
    }
    // set<int> s;
    // mapi all, some, none;
    // int none = 0, some = 0, all = 0;
    // // map<int, int> freq;
    // map<int, int> par; // 0 for all, 1 for some, 2 for none
    // fr(0, m)
    // {
    //     int x;
    //     cin >> x;
    //     if (par.find(x) == par.end())
    //     {
    //         // freq[x] = 1;
    //         // bool ok = false;
    //         int cnt=0;
    //         for (int y : a)
    //         {
    //             if (x % y != 0)
    //             {
    //                 break;
    //             }
    //             // ok = true;
    //             cnt++;
    //         }
    //         if(cnt==0)
    //         {
    //             par[x] = 2;
    //             none++;
    //         }
    //         else if(cnt==sz(a))
    //         {
    //             par[x] = 0;
    //             all++;
    //         }
    //         else
    //         {
    //             par[x] = 1;
    //             some++;
    //         }
    //     }
    //     else
    //     {
    //         if(par[x]==0){
    //             all++;
    //         }else if(par[x]==1){
    //             some++;
    //         }else{
    //             none++;
    //         }
    //     }
    // }

    if (some % 2)
    {
        if (all >= none)
        {
            cout << "Alice\n";
        }
        else
        {
            cout << "Bob\n";
        }
    }
    else
    {
        if (all > none)
        {
            cout << "Alice\n";
        }
        else
        {
            cout << "Bob\n";
        }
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