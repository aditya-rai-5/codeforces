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

#define all(x) (x).begin() + 1, (x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define fi first
#define se second
#define fr(st, end) for (int i = st; i <= end; i++)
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
void read(vector<T> &v, int st, int end)
{
    fr(st, end)
    {
        cin >> v[i];
    }
}
template <typename T>
void print(const vector<T> &v, int st, int end)
{
    fr(st, end)
    {
        cout << v[i] << ' ';
    }
    cout << endl;
}

void solve()
{
    int n;
    cin >> n;
    vll a(n);
    fr(0, n - 1)
    {
        cin >> a[i];
    }
    // vi odd, even;
    // fr(1, n)
    // {
    //     if (i % 2 == 0)
    //         even.pb(a[i]);
    //     else
    //         odd.pb(a[i]);
    // }
    //
    // struct data
    // {
    //     /* data */
    //     int r, l, cost;
    // };

    // struct cmp_max
    // {
    //     bool operator()(const data &a, const data &b) const
    //     {
    //         return a.cost < b.cost;
    //     }
    // };

    // struct cmp_min
    // {
    //     bool operator()(const data &a, const data &b) const
    //     {
    //         return abs(a.l - a.r) + a.cost > abs(b.l - b.r) + b.cost;
    //     }
    // };

    // priority_queue<data, vector<data>, cmp_max> pq1;
    // priority_queue<data, vector<data>, cmp_min> pq2;

    // for (int i = 0; i < sz(odd); i++)
    // {
    //     for (int j = 0; j < sz(even); j++)
    //     {
    //         int c = abs(i - j) + 2 * (even[j] - odd[i]);
    //         if (c > 0)
    //             pq1.push({i, j, 2 * (even[j] - odd[i])});
    //         else if (c < 0)
    //             pq2.push({i, j, 2 * (even[j] - odd[i])});
    //     }
    // }

    // int k = 0;
    // ll cost_ans = 0;
    // while (!pq1.empty() && !pq2.empty())
    // {
    //     if (k % 2 == 0)
    //     {
    //         if (pq1.empty())
    //         {
    //             break;
    //         }
    //         auto cur = pq1.top();
    //         pq1.pop();
    //         // pq1.push()
    //         int x = even[cur.r];
    //         cost_ans += abs(cur.r - cur.l);
    //         even[cur.r] = odd[cur.l];
    //         odd[cur.l] = x;
    //         int nc = abs(cur.r - cur.l) - cur.cost;
    //         if (nc < 0)
    //             pq2.push({cur.l, cur.r, -1 * cur.cost});
    //         else if (nc > 0)
    //             pq1.push({cur.l, cur.r, -1 * cur.cost});
    //     }
    //     else if (k % 2 == 1)
    //     {
    //         if (pq2.empty())
    //         {
    //             break;
    //         }
    //         auto cur = pq2.top();
    //         pq2.pop();
    //         cost_ans += abs(cur.r - cur.l);
    //         int x = even[cur.r];
    //         even[cur.r] = odd[cur.l];
    //         odd[cur.l] = x;
    //         int nc = abs(cur.r - cur.l) - cur.cost;
    //         if (nc < 0)
    //             pq2.push({cur.l, cur.r, -1 * cur.cost});
    //         else if (nc > 0)
    //             pq1.push({cur.l, cur.r, -1 * cur.cost});
    //     }
    // }

    // ll ans = cost_ans;
    ll ans = 0;
    fr(0, n - 1)
    {
        if (i % 2)
            ans -= a[i];
        else
            ans += a[i];
    }
    ll init = ans;

    fr(0, n - 1)
        ans = max(ans, init + i - (i % 2));

    ll min_even = 1e10, min_odd = 1e10;
    fr(0, n - 1)
    {
        if (i % 2)
        {
            ans = max(init + i + 2 * a[i] - min_even, ans);
            min_odd = min<ll>(min_odd, i - 2 * a[i]);
        }
        else
        {
            ans = max(init + i - 2 * a[i] - min_odd, ans);
            min_even = min<ll>(min_even, i + 2 * a[i]);
        }
    }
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