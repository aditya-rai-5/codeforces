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

vector<int> f(ll x)
{
    vector<int> res(2);
    while (x % 2 == 0 && x > 0)
    {
        res[0]++;
        x /= 2;
    }
    while (x % 5 == 0 && x > 0)
    {
        res[1]++;
        x /= 5;
    }
    return res;
}
void solve()
{
    int n;
    cin >> n;
    vll2 a(n, vll(n));
    fr(0, n) read(a[i]);
    bool ok = false;
    vector<vector<int>> dist(n, vector<int>(n, INF)), cnt2(n, vector<int>(n, INF)), cnt5(n, vector<int>(n, INF));
    vi z = f(a[0][0]);
    cnt2[0][0] = z[0];
    cnt5[0][0] = z[1];
    dist[0][0] = min(cnt2[0][0], cnt5[0][0]);

    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            vi z = f(a[i][j]);
            int c2 = z[0], c5 = z[1];
            if (i == 0 && j == 0)
            {
                continue;
            }
            else if (i == 0)
            {
                cnt2[i][j] = cnt2[i][j - 1] + c2;
                cnt5[i][j] = cnt5[i][j - 1] + c5;
            }
            else if (j == 0)
            {
                cnt2[i][j] = cnt2[i - 1][j] + c2;
                cnt5[i][j] = cnt5[i - 1][j] + c5;
            }
            else
            {
                cnt2[i][j] = min(cnt2[i - 1][j], cnt2[i][j - 1]) + c2;
                cnt5[i][j] = min(cnt5[i - 1][j], cnt5[i][j - 1]) + c5;
            }

            if (cnt2[i][j] > INF)
                cnt2[i][j] = INF;
            if (cnt5[i][j] > INF)
                cnt5[i][j] = INF;
        }
    } //     priority_queue<pair<int, pii>, vector<pair<int, pii>>, greater<pair<int, pii
    // >>> pq;
    //     pq.push({dist[0][0], {0, 0}});
    // while (!pq.empty())
    // {
    //     auto [d, pos] = pq.top();
    //     pq.pop();
    //     int i = pos.fi, j = pos.se;
    //     if (d > dist[i][j])
    //         continue;
    //     if (i == n - 1 && j == n - 1)
    //     {
    //         cout << d << endl;
    //         return;
    //     }
    //     if (i + 1 < n)
    //     {
    //         vi z = f(a[i + 1][j]);
    //         int nd = d + min(z[0], z[1]);
    //         if (nd < dist[i + 1][j])
    //         {

    //             dist[i + 1][j] = nd;
    //             pq.push({nd, {i + 1, j}});
    //         }
    //     }
    //     if (j + 1 < n)
    //     {
    //         vi z = f(a[i][j + 1]);
    //         int nd = d + min(z[0], z[1]);
    //         if (nd < dist[i][j + 1])
    //         {
    //             dist[i][j + 1] = nd;
    //             pq.push({nd, {i, j + 1}});
    //         }
    //     }
    // }

    // path reconstruction
    string path;
    int ans = min(cnt2[n - 1][n - 1], cnt5[n - 1][n - 1]);
    int r = -1, c = -1;
    fr(0, n) fr1(j, 0, n) if (a[i][j] == 0)
    {
        ok = true;
        r = i;
        c = j;
    }
    if (ok && ans > 0)
    {
        cout << "1\n";
        fr(0, r) cout << 'D';
        fr(0, c) cout << 'R';
        fr(r + 1, n) cout << 'D';
        fr(c + 1, n) cout << 'R';
        cout << endl;
        return;
    }
    cout << ans << '\n';
    int i = n - 1, j = n - 1;
    dist = (ans == cnt2[n - 1][n - 1]) ? cnt2 : cnt5;
    while (i > 0 || j > 0)
    {
        if (i == 0)
        {
            path += 'R';
            j--;
        }
        else if (j == 0)
        {
            path += 'D';
            i--;
        }
        else if (dist[i - 1][j] < dist[i][j - 1])
        {
            path += 'D';
            i--;
        }
        else
        {
            path += 'R';
            j--;
        }
    }
    reverse(all(path));
    cout << path << endl;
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