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
// #define endl '\n'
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
void _print(pair<T, V> p)
{
    cerr << '{' << p.fi << ',' << p.se << '}';
}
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

class Solution
{
public:
    vector<int> maximumMEX(vector<int> &a)
    {
        int n = a.size();

        int mex = 0;
        vi seen(n + 2, 0), pref_mex(n, 0);

        for (int i = n - 1; i >= 0; --i)
        {
            if (a[i] < n + 2)
                seen[a[i]] = 1;
            while (seen[mex])
                mex++;
            pref_mex[i] = mex;
        }

        vector<int> ans;
        int i = 0;

        while (i < n)
        {
            int cur = pref_mex[i];
            vi cnt(cur + 2, 0);
            int local = 0;
            while (i < n)
            {
                if (a[i] < cur + 2)
                    cnt[a[i]]++;
                while (cnt[local])
                    local++;
                i++;

                if (local == cur)
                    break;
            }
            ans.pb(cur);
        }

        return ans;
    }
};

class Solution
{
public:
    int maximumSaleItems(vector<vector<int>> &a, int budget)
    {
        if (a.empty())
            return 0;

        sort(all(a), [](const vector<int> &x, const vector<int> &y)
             { return x[1] < y[1]; });

        int n = a.size();
        // if(n)
        int min_price = a[0][1];
        int ans = 0;
        int cur = 0;
        vll prefix(n, 0);
        for (int i = 0; i < n; i++)
        {
            fr1(j, 0, n)
            {
                if (a[j][0] % a[i][0] == 0)
                {
                    prefix[i]++;
                }
            }
        }

        vi dp(budget + 1, -1);
        dp[0] = 0;

        for (int i = 0; i < n; ++i)
        {
            int cost = a[i][1];
            int yield = prefix[i];

            for (int w = budget; w >= cost; --w)
            {
                if (dp[w - cost] != -1)
                {
                    dp[w] = max(dp[w], dp[w - cost] + yield);
                }
            }
        }

        for (int i = 0; i <= budget; i++)
        {
            if (dp[i] != -1)
            {
                ans = max(ans, dp[i] + (budget - i) / min_price);
            }
        }

        // for(int i=1;i<n;i++){
        //     prefix[i]+=prefix[i-1];
        // }

        // for(int i=0;i<n;i++){
        //     ll rem=budget;
        //     int cur_ans=0;
        //     int cnt=0;
        //     for(int j=0;j<=i;j++){
        //         if(rem>=a[j][1]){
        //             rem-=a[j][1];
        //             cur_ans++;
        //             cnt++;
        //         } else{
        //             break;
        //         }
        //     }
        //     cur_ans+=rem/a[0][1];
        //     if (cnt > 0)
        //         cur_ans += prefix[cnt - 1];
        //     ans=max(ans,cur_ans);
        // }
        // int count = 0;
        // int cur_bu = 0;
        // for (int i = 0; i < n; i++) {
        //     if (cur_bu + a[i][1] <= budget) {
        //         cur_bu += a[i][1];
        //         count++;
        //     } else
        //         break;
        // }
        // int rem = budget - cur_bu;
        // ans = count;
        // ans += rem / a[0][1];
        // cout<<ans<<'\n';

        // for (int i = 0; i < count; i++) {
        //     fr1(j, 0, n) {
        //         if (a[j][0] % a[i][0] == 0 && i != j) {
        //             ans++;
        //         }
        //     }
        // }

        // cout<<ans<<'\n';

        // for (int i = 0; i < n; i++)
        //     cout << a[i][0] << ' ' << a[i][1] << '\n';

        // cout<<budget / a[0][1]<<'\n';
        // ans = max(ans, budget / a[0][1]);
        return ans;
    }
};

struct moves
{
    ll node, curr, dest;
};
vll a, pos;
vector<moves> ans;

void hanoi(int k, int dest)
{
    if (pos[k] == dest)
        return;

    int cur = pos[k];
    int mid = 6 - cur - dest;

    for (int i = k - 1; i >= 0; i--)
    {
        if (i >= k - a[k])
            hanoi(i, cur);
        else
            hanoi(i, mid);
    }

    ans.pb({k + 1, cur, dest});
    pos[k] = dest;
}

void solve()
{
    ll n;
    cin >> n;
    a.assign(n, 0);
    read(a);

    int cnt = 0;
    for (int i = 0; i < n; i++)
    {
        if (a[i] > cnt)
        {
            NO;
            return;
        }
        cnt++;
    }

    ans.clear();
    pos.assign(n + 1, 1);
    cnt = 0;
    for (int i = n - 1; i >= 0; i--)
        hanoi(i, 3);
    // if (a[i] == cnt)
    // {
    //     }
    //     cnt++;
    // }
    // queue<data> q;
    YES;
    cout << sz(ans) << endl;
    for (auto &x : ans)
        cout << x.node << ' ' << x.curr << ' ' << x.dest << endl;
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