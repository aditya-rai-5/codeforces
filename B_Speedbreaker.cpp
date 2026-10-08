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
    vi a(n + 1, 1);
    read(a, 1);
    int mn = *min_element(a.begin() + 1, a.end());
    vi2 idx(n + 1);
    fr(1, n + 1) idx[a[i]].pb(i);

    if (idx[mn][sz(idx[mn]) - 1] - idx[mn][0] >= mn)
    {
        cout << 0 << '\n';
        return;
    }

    int mx_idx = idx[mn][sz(idx[mn]) - 1], mn_idx = idx[mn][0];

    // auto f = [&](int x) {

    // };
    // set<int> st;
    // for (int i = mx_idx; i > max(0, mx_idx - mn); i--)
    //     st.insert(i);
    // for (int i = mn_idx; i < min(n + 1, mn_idx + mn); i++)
    //     st.insert(i);

    int k1 = mn, k2 = mn;
    pii ans1 = {max(1, mx_idx - mn + 1), mx_idx},
        ans2 = {mn_idx, min(n, mn_idx + mn - 1)};
    vector<pii> st;
    st.pb(ans1), st.pb(ans2);
    sort(st.begin(), st.end());
    if (st[0].second >= st[1].first)
    {
        st[0].second = max(st[0].second, st[1].second);
        st.pop_back();
    }
    fr(mn + 1, n + 1)
    {
        if (idx[i].empty())
            continue;
        pii p = {idx[i][sz(idx[i]) - 1], idx[i][0]};

        if (p.first > mx_idx)
            mx_idx = p.fi, k1 = i;
        if (p.se < mn_idx)
            mn_idx = p.se, k2 = i;
        if (mx_idx - mn_idx >= i)
        {
            cout << 0 << '\n';
            return;
        }
        // set<int> temp;
        // for (int j = mx_idx; j > max(0, mx_idx - k1); j--)
        //     if (st.count(j))
        //         temp.insert(j);
        // for (int j = mn_idx; j < min(n + 1, mn_idx + k2); j++)
        //     if (st.count(j))
        //         temp.insert(j);

        // st = temp;
        ans1 = {max(1, mx_idx - k1 + 1), mx_idx};
        ans2 = {mn_idx, min(n, mn_idx + k2 - 1)};

        vector<pii> temp;

        for (auto p : st)
        {
            int l1 = max(p.first, ans1.first);
            int r1 = min(p.second, ans1.second);
            if (l1 <= r1)
                temp.pb({l1, r1});

            int l2 = max(p.first, ans2.first);
            int r2 = min(p.second, ans2.second);
            if (l2 <= r2)
                temp.pb({l2, r2});
        }

        st.clear();

        if (!temp.empty())
        {
            sort(all(temp));
            st.pb(temp[0]);
            for (int j = 1; j < sz(temp); j++)
            {
                if (temp[j].first <= st.back().second)
                    st.back().second = max(st.back().second, temp[j].second);
                else
                    st.pb(temp[j]);
            }
        }

        if (st.empty())
            break;
    }

    int ans = 0;
    for (auto p : st)
        ans += (p.second - p.first + 1);

    cout << ans << '\n';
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