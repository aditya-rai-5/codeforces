#include <bits/stdc++.h>
using namespace std;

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
    vector<string> a(n + 1);
    for (int i = 1; i <= n; i++)
    {
        string s;
        cin >> s;
        s = '0' + s;
        a[i] = s;
    }

    vector<pair<int, int>> adj[n + 2][m + 2];
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            char c = a[i][j];
            if (c == 'U')
                adj[i - 1][j].pb({i, j});
            if (c == 'D')
                adj[i + 1][j].pb({i, j});
            if (c == 'R')
                adj[i][j + 1].pb({i, j});
            if (c == 'L')
                adj[i][j - 1].pb({i, j});
        }
    }

    vector<vector<bool>> visit(n + 2, vector<bool>(m + 2, false));
    queue<pii> q;
    for (int i = 0; i <= m + 1; i++)
    {
        visit[0][i] = true;
        q.push({0, i});
    }
    for (int i = 0; i <= n + 1; i++)
    {
        visit[i][0] = true;
        q.push({i, 0});
    }
    for (int i = 0; i <= m + 1; i++)
    {
        visit[n + 1][i] = true;
        q.push({n + 1, i});
    }
    for (int i = 0; i <= n + 1; i++)
    {
        visit[i][m + 1] = true;
        q.push({i, m + 1});
    }

    while (!q.empty())
    {
        auto [i, j] = q.front();
        q.pop();
        for (auto [a, b] : adj[i][j])
        {
            if (!visit[a][b])
            {
                visit[a][b] = true;
                q.push({a, b});
            }
        }
    }
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            if (a[i][j] == '?' && visit[i - 1][j] && visit[i][j + 1] && visit[i + 1][j] && visit[i][j - 1])
                visit[i][j] = true;
        }
    }

    ll ans = n * m;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            if (visit[i][j])
                ans--;

    cout << ans << endl;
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