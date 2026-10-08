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
    int n;
    cin >> n;
    vi a(n + 1), b(n + 1);
    read(a, 1), read(b, 1);

    bool used[n + 1] = {false};
    fr(1, n + 1) if (b[i] != -1)
    {
        if (used[b[i]])
        {
            NO;
            return;
        }
        used[b[i]] = true;
    }

    bool vis[n + 1] = {false};

    fr(1, n + 1)
    {
        if (b[i] != -1 && !vis[i])
        {
            int curr = i;

            while (true)
            {
                vis[curr] = true;
                int nex = a[curr];
                int req = a[b[curr]];

                if (b[nex] != -1)
                {
                    if (b[nex] != req)
                    {
                        NO;
                        return;
                    }
                }
                else
                {
                    if (used[req])
                    {
                        NO;
                        return;
                    }
                    b[nex] = req;
                    used[req] = true;
                }

                curr = nex;
                if (curr == i)
                    break;
            }
        }
    }

    // YES;
    // set<int> rem;
    // fr(1, n + 1) if (!used[i]) rem.insert(i);
    // fr(1, n + 1)
    // {
    //     if (b[i] == -1)
    //     {
    //         int val = *rem.begin();
    //         while(true){
    //             int nex = a[i];
    //             int req = a[val];
    //             b[i] = val;
    //             rem.erase(val);
    //             if (b[nex] != -1)
    //                 break;
    //             i = nex;
    //             val = req;
    //         }
    //     }
    // }
    // print(b, 1);
    vi cycle_len(n + 1, 0);
    fr(1, n + 1)
    {
        if (cycle_len[i] == 0)
        {
            int cur = i;
            int len = 0;
            while (true)
            {
                cur = a[cur];
                len++;
                if (cur == i)
                    break;
            }
            cur = i;
            while (true)
            {
                cycle_len[cur] = len;
                cur = a[cur];
                if (cur == i)
                    break;
            }
        }
    }

    vector<set<int>> lens(n + 1);
    fr(1, n + 1) if (!used[i]) lens[cycle_len[i]].insert(i);

    fr(1, n + 1)
    {
        if (b[i] == -1)
        {
            int req = cycle_len[i];
            if (lens[req].empty())
            {
                NO;
                return;
            }
            int len = *lens[req].begin();
            int cur = i;
            int cur_val = len;
            while (true)
            {
                b[cur] = cur_val;
                lens[req].erase(cur_val);
                if (b[a[cur]] != -1)
                    break;
                cur = a[cur];
                cur_val = a[cur_val];
            }
        }
    }
    YES;
    print(b, 1);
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