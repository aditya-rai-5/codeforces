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

struct cmp
{
    bool operator()(pll &a, pll &b)
    {
        if (a.first == b.first)
            return a.second < b.second; // smaller second first
        return a.first > b.first;       // larger first first
    }
};

void solve()
{
    ll n, x;
    cin >> n >> x;

    // auto mx = [&](ll x)
    // {
    //     // ll result = 0;
    //     // // int k=0;
    //     // ll cnt=0;
    //     pair<ll, int> res;
    //     res.first = 0;
    //     while (x > 0)
    //     {
    //         res.first = max<ll>(res.first, x % 10);
    //         x /= 10;
    //         res.second++;
    //     }
    //     return res;
    // };

    // if (mx(x).first <= 1)
    // {
    //     cout << -1 << endl;
    //     return;
    // }

    int ans = INT_MAX;
    map<ll, int> mp;
    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, cmp> pq;
    mp[x] = 0;
    pq.push({x, 0});
    while (!pq.empty())
    {
        /* code */
        auto [node, step] = pq.top();
        pq.pop();
        if (step > mp[node])
            continue;

        string s = to_string(node);
        if (s.length() == n)
        {
            ans = min<ll>(ans, step);
            // cout << step << endl;
            // return;
            continue;
        }
        if (s.length() > n)
            continue;

        bool vis[10] = {false};
        for (char c : s)
        {
            ll digit = c - '0';
            if (digit > 1 && !vis[digit])
            {
                ll next = digit * node;
                if (mp.find(next) == mp.end() || step + 1 < mp[next])
                {
                    mp[next] = step + 1;
                    pq.push({next, step + 1});
                }
                vis[digit] = true;
            }
        }
    }
    if (ans == INT_MAX)
    {
        cout << -1 << endl;
        return;
    }
    cout << ans << endl;
    // cout << (ans == INT_MAX) ? -1 : ans << endl;
    // cout << (ans == INT_MAX) ? -1 : ans << endl;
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