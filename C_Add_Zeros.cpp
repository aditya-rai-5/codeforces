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
#define fr(st, end) for (int i = st; i < end; i++)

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
    int n;
    cin >> n;
    vll a(n + 1);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }

    if (n == 1)
    {
        cout << 1 << endl;
        return;
    }

    map<ll, vector<int>> mp;
    for (int i = 2; i <= n; i++)
    {
        ll need = a[i] + i - 1;
        if (need >= n)
            mp[need].push_back(i);
    }

    set<ll> visit;
    queue<ll> q;

    q.push(n);
    visit.insert(n);

    ll ans = n;

    while (!q.empty())
    {
        ll curLen = q.front();
        q.pop();
        ans = max(ans, curLen);

        if (!mp.count(curLen))
            continue;

        for (int idx : mp[curLen])
        {
            ll nxt = curLen + idx - 1;
            if (!visit.count(nxt))
            {
                visit.insert(nxt);
                q.push(nxt);
            }
        }
    }

    cout << ans << endl;
    // vll b(n + 1, 0);
    // ll mx = 0;
    // fr(1, n + 1)
    // {
    //     b[i] = n + 1 - i;
    //     mx = max(mx, b[i] - a[i]);
    // }

    // print(b);

    // vector<vll> adj(mx + 1);
    // fr(1, n + 1)
    // {
    //     if (a[i] - b[i] > 0)
    //         continue;
    //     adj[b[i] - a[i]].pb(i);
    // }

    // vll dp(mx + 1);

    // queue<pll> q;
    // for (auto x : adj[0])
    // {
    //     q.push({x, x});
    // }

    // ll ans=0;
    // while (!q.empty())
    // {
    //     /* code */
    //     ll node = q.front().fi;
    //     ll st = q.front().se;
    //     q.pop();
    //     ans=max(ans,node)
    //     for (auto x : adj[node])
    //     {
    //         if (x == node + st)
    //             q.push({x, st});
    //     }
    // }

    // fr(1, n + 1)
    // {
    //     if (a[i] == b[i])
    //     {

    //     }
    // }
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