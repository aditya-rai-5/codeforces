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

struct point
{
    ll x, y;
    bool operator==(point const &t) const
    {
        return x == t.x && y == t.y;
    }
};

int orientation(point a, point b, point c)
{
    ll v = a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y);
    if (v < 0)
        return -1;
    if (v > 0)
        return 1;
    return 0;
}

bool cw(point a, point b, point c)
{
    ll o = orientation(a, b, c);
    return o < 0;
}

void convex_hull(vector<point> &a)
{
    point p0 = a[0];
    int n = sz(a);
    for (int i = 1; i < n; i++)
    {
        if (a[i].y < p0.y || (a[i].y == p0.y && a[i].x < p0.x))
            p0 = a[i];
    }
    sort(a.begin(), a.end(), [&p0](const point &a, const point &b)
         {
        int o = orientation(p0, a, b);
        if (o == 0)
            return (p0.x-a.x)*(p0.x-a.x) + (p0.y-a.y)*(p0.y-a.y)
                < (p0.x-b.x)*(p0.x-b.x) + (p0.y-b.y)*(p0.y-b.y);
        return o < 0; });

    vector<point> ans;
    for (int i = 0; i < n; i++)
    {
        while (ans.size() > 1 && !cw(ans[ans.size() - 2], ans.back(), a[i]))
            ans.pop_back();
        ans.push_back(a[i]);
    }

    if (ans.size() == 2 && ans[0] == ans[1])
        ans.pop_back();

    a = ans;
}

double area(double d, double r)
{
    if (d >= r)
        return 0;
    return r * r * acos(d / r) - d * sqrt(r * r - d * d);
}

void solve()
{
    int n;
    double r;
    cin >> n >> r;
    vector<point> points(n);
    fr(0, n) cin >> points[i].x >> points[i].y;
    if (n <= 2)
    {
        cout << fixed << setprecision(12) << area(0, r) << endl;
        return;
    }

    convex_hull(points);
    double max_area = 0.0;
    int m = points.size();

    if (m <= 2)
    {
        cout << fixed << setprecision(10) << area(0, r) << endl;
        return;
    }

    double min_dist = r;
    bool inside = true;

    for (int i = 0; i < m; ++i)
    {
        point p1 = points[i], p2 = points[(i + 1) % m];
        ll cross = p1.x * p2.y - p2.x * p1.y;

        if (cross >= 0)
        {
            inside = false;
            break;
        }

        double dx = p2.x - p1.x, dy = p2.y - p1.y;
        double len = sqrt(dx * dx + dy * dy);
        min_dist = min(min_dist, (double)abs(cross) / len);
    }

    if (!inside)
        min_dist = 0;

    cout << fixed << setprecision(12) << area(min_dist, r) << endl;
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