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
    vector<int> factorize_unique(int x)
    {
        vector<int> res;
        while (x > 1)
        {
            int p = min_prime[x];
            res.push_back(p);
            while (x % p == 0)
                x /= p;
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
    const int MOD = 1e9 + 7;

public:
    int maxTotalValue(vector<int> &a, vector<int> &d, int m)
    {
        int n = a.size();
        // priority_queue<pair<int, int>> pq;
        // for (int i = 0; i < n; i++){
        //     pq.push({a[i], d[i]});
        // }
        long long ans = 0;

        // while (!pq.empty() && m > 0){
        //     auto [val, dur]=pq.top();
        //     pq.pop();

        //     ans+=val;
        //     pq.push({val-dur, dur});
        //     m--;
        // }

        // map<pair<int, int>, int> mp;
        // for (int i = 0; i < n; i++)
        //     mp[{a[i], d[i]}]++;
        // while (!mp.empty() && m > 0)
        // {
        //     auto it = prev(mp.end());
        //     auto [val, dur] = it->first;
        //     int count = it->second;

        //     int take = min(count, m);
        //     ans = (ans + (1ll * take * val) % MOD) % MOD;
        //     mp[{val, dur}] -= take;
        //     if (mp[{val, dur}] == 0)
        //         mp.erase({val, dur});
        //     if (val - dur > 0)
        //         mp[{val - dur, dur}] += take;
        //     m -= take;
        // }
        // set<pair<int, int>> s;
        // map<pair<int, int>, int> mp;
        // for (int i = 0; i < n; i++)
        // {
        //     s.insert({a[i], d[i]});
        //     mp[{a[i], d[i]}]++;
        // }
        // while (!s.empty() && m > 0)
        // {
        //     auto it = prev(s.end());
        //     auto [val, dur] = *it;
        //     int count = mp[{val, dur}];

        //     int take = min(count, m);
        //     ans = (ans + (1ll * take * val) % MOD) % MOD;
        //     mp[{val, dur}] -= take;
        //     if (mp[{val, dur}] == 0)
        //     {
        //         mp.erase({val, dur});
        //         s.erase({val, dur});
        //     }
        //     if (val - dur > 0)
        //     {
        //         mp[{val - dur, dur}] += take;
        //         s.insert({val - dur, dur});
        //     }
        //     m -= take;
        // }

        int st = 0, end = 2e9;
        int target = 0;
        while (st <= end)
        {
            int mid = st + (end - st) / 2;
            long long cnt = 0;

            for (int i = 0; i < n; i++)
                if (a[i] >= mid)
                    cnt += (a[i] - mid) / d[i] + 1;

            if (cnt <= m)
            {
                target = mid;
                end = mid - 1;
            }
            else
                st = mid + 1;
        }

        long long p = 0;
        for (int i = 0; i < n; i++)
        {
            if (a[i] >= target)
            {
                long long take = (a[i] - target) / d[i] + 1;
                long long last = a[i] - (take - 1) * d[i];
                ans = (ans + (a[i] + last) * take / 2) % MOD;
                p += take;
            }
        }

        if (target - 1 > 0 && p < m)
        {
            long long rem = m - p;
            ans = (ans + (rem % MOD) * ((target - 1) % MOD)) % MOD;
        }

        return ans;
    }
};
class Solution
{
public:
    int shortestPath(int n, vector<vector<int>> &edges, string s, int k)
    {
        vector<vector<pair<int, int>>> adj(n);
        for (auto &e : edges)
        {
            adj[e[0]].push_back({e[1], e[2]});
        }

        vector<vector<long long>> dist(n, vector<long long>(k + 1, LINF));

        priority_queue<tuple<long long, int, int>, vector<tuple<long long, int, int>>, greater<tuple<long long, int, int>>> pq;

        pq.push({0, 0, 1});
        dist[0][1] = 0;

        while (!pq.empty())
        {
            auto [d, u, cnt] = pq.top();
            pq.pop();

            if (u == n - 1)
            {
                return d;
            }

            if (d > dist[u][cnt])
                continue;

            for (const auto &[v, w] : adj[u])
            {
                int n_cnt = (s[u] == s[v]) ? cnt + 1 : 1;

                if (n_cnt > k)
                    continue;

                if (d + w < dist[v][n_cnt])
                {
                    dist[v][n_cnt] = d + w;
                    pq.push({dist[v][n_cnt], v, n_cnt});
                }
            }
        }
    }

    // queue<tuple<int, int, string, int>> q;
    // q.push({0, 0, to_string(s[0]), 1});
    // while (!q.empty())
    // {
    //     auto [u, dist, path, cnt] = q.front();
    //     q.pop();

    //     if (u == n - 1)
    //     {
    //         return dist;
    //     }

    //     for (auto [v, w] : adj[u])
    //     {
    //         if (path.back() == s[v])
    //         {
    //             if (cnt + 1 > k)
    //                 continue;
    //             q.push({v, dist + w, path + to_string(s[v]), cnt + 1});
    //         }else {
    //             q.push({v, dist + w, path + to_string(s[v]), 1});
    //         }
    //     }
    // }

    // return -1;
    // }
};

class Solution
{
public:
    long long goodIntegers(long long l, long long r, int k)
    {
        // cnt int i.e. adjacent digits differ by at most k
        auto count = [&](long long x)
        {
            if (x < 0)
                return 0LL;
            string s = to_string(x);
            int n = s.size();
            vector<long long> dp(n, 0);
            for (int i = 0; i < n; i++)
            {
                if (i == 0)
                {
                    for (char d = '1'; d <= s[i]; d++)
                        dp[i] += 1;
                }
                else
                {
                    for (char d = '0'; d <= s[i]; d++)
                    {
                        if (abs(d - s[i - 1]) <= k)
                            dp[i] += dp[i - 1];
                    }
                }
            }
            return dp[n - 1];
        };
        return count(r) - count(l - 1);
    }
};

class Solution
{
    const long long INF = 1e15;

public:
    long long finishTime(int n, vector<vector<int>> &edges, vector<int> &a)
    {
        vector<vector<int>> adj(n);
        vector<int> degree(n, 0);
        for (int i = 0; i < n; i++)
        {
            adj[edges[i][0]].push_back(edges[i][1]);
            adj[edges[i][1]].push_back(edges[i][0]);
            degree[edges[i][0]]++;
            degree[edges[i][1]]++;
        }

        vector<long long> min_ch(n, INF), max_ch(n, -INF);
        vector<long long> dp(n, INF);
        queue<int> q;
        for (int i = 1; i < n; i++)
        {
            if (degree[i] == 1)
            {
                q.push(i);
                dp[i] = a[i];
                min_ch[i] = max_ch[i] = dp[i] = a[i];
            }
        }

        while (!q.empty())
        {
            int u = q.front();
            q.pop();

            for (int v : adj[u])
            {
                min_ch[v] = min(min_ch[v], dp[u]);
                max_ch[v] = max(max_ch[v], dp[u]);

                degree[v]--;

                if (degree[v] == 1 && v != 0)
                {
                    dp[v] = 2LL * max_ch[v] - min_ch[v] + a[v];
                    q.push(v);
                }
                else if (degree[v] == 0 && v == 0)
                    dp[v] = 2LL * max_ch[v] - min_ch[v] + a[v];
            }
        }

        return dp[0];
    }
};

class Solution
{
public:
    int minLights(vector<int> &a)
    {
        int n = a.size();
        vector<int> diff(n + 1, 0);
        for (int i = 0; i < n; i++)
        {
            if (a[i] > 0)
            {
                int l = max(0, i - a[i]);
                int r = min(n - 1, i + a[i]);
                diff[l]++;
                diff[r + 1]--;
            }
        }

        vector<bool> g(n, false);
        int cur = 0;
        for (int i = 0; i < n; i++)
        {
            cur += diff[i];
            g[i] = (cur > 0);
        }

        int ans = 0;
        for (int i = 0; i < n; i++)
        {
            if (!g[i])
            {
                ans++;
                i += 2;
            }
        }
        return ans;
    }
};

class Solution
{
public:
    long long maximumSum(vector<int> &a, int m, int l, int r)
    {
        int n = a.size();

        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; i++)
            pref[i + 1] = pref[i] + a[i];

        // vector<long long> dp(n + 1, 0);
        long long ans = -1e15;

        // for (int k = 1; k <= m; k++)
        // {
        //     vector<long long> curr_dp(n + 1, -1e15);
        //     deque<int> dq;

        //     for (int i = 1; i <= n; i++)
        //     {
        //         curr_dp[i] = curr_dp[i - 1];

        //         int j = i - l;
        //         if (j >= 0 && dp[j] != -1e15)
        //         {
        //             long long val = dp[j] - pref[j];
        //             while (!dq.empty() && dp[dq.back()] - pref[dq.back()] <= val)
        //                 dq.pop_back();
        //             dq.push_back(j);
        //         }

        //         while (!dq.empty() && dq.front() < i - r)
        //             dq.pop_front();

        //         if (!dq.empty())
        //         {
        //             int best_j = dq.front();
        //             curr_dp[i] = max(curr_dp[i], dp[best_j] - pref[best_j] + pref[i]);
        //         }
        //     }

        //     dp = curr_dp;
        //     ans = max(ans, curr_dp[n]);
        // }

        auto f = [&](long long x)
        {
            vector<pair<long long, long long>> dp(n + 1, {0, 0});
            deque<int> dq;

            for (int i = 1; i <= n; i++)
            {
                dp[i] = dp[i - 1];

                int j = i - l;
                if (j >= 0)
                {
                    long long val = dp[j].first - pref[j];
                    int cnt = dp[j].second + 1;
                    while (!dq.empty() && ((dp[dq.back()].first - pref[dq.back()] < val) || (dp[dq.back()].first - pref[dq.back()] == val && dp[dq.back()].second <= cnt)))
                        dq.pop_back();
                    dq.push_back(j);
                }

                while (!dq.empty() && dq.front() < i - r)
                    dq.pop_front();

                if (!dq.empty())
                {
                    int best_j = dq.front();
                    long long val = dp[best_j].first - pref[best_j] + pref[i] - x;
                    int cnt = dp[best_j].second + 1;
                    if (val > dp[i].first || (val == dp[i].first && cnt > dp[i].second))
                        dp[i] = {val, cnt};
                }
            }
            return dp[n];
        };

        auto check = f(0);
        if (check.first == 0)
        {
            long long temp = 0;
            for (int i = 0; i < l; i++)
            {
                temp += a[i];
            }
            ans = max(ans, temp);
            for (int j = l; j < n; j++)
            {
                temp -= a[j - l] + a[j];
                ans = max(ans, temp);
            }
            return ans;
        }

        int st = 1, end = m;
        long long ans = -1e15;
        while (end >= st)
        {
            int mid = (st + end) / 2;
            auto temp = f(mid);
            if (f(mid).second >= m)
            {
                ans = temp.first + mid * m;
                st = mid + 1;
            }
            else
                end = mid - 1;
        }

        return ans;
    }
};

class Solution
{
    vector<string> ans;
    // no tow conse 1's together
    void f(int n, int k, string s)
    {
        if (s.back() == '1')
        {
            s += '0';
            return f(n, k, s);
        }
        if (s.size() == n)
        {
            ans.push_back(s);
            return;
        }
        if (s.size() < n)
        {
            s += '0';
            f(n, k, s);
            s.back() = '1';
            k -= s.length() - 1;
            if (k >= 0)
                f(n, k, s);
        }
    }

public:
    vector<string> generateValidStrings(int n, int k)
    {
        string s;
        f(n, k, s);
        return ans;
    }
};

class Solution
{
public:
    int maxScore(vector<int> &a, int mx)
    {
        Sieve s(100009);
        int n = a.size();
        vector<bool> can(1e5 + 10, false);
        vector<int> cnt_mul(1e5 + 10, 0);
        for (int x : a)
        {
            can[x] = true;
            vi t = s.factorize_unique(x);
            int sub = 1 << sz(t);
            for (int mask = 1; mask < sub; mask++)
            {
                int mul = 1;
                for (int i = 0; i < sz(t); i++)
                {
                    if (mask & (1 << i))
                        mul *= t[i];
                }
                cnt_mul[mul]++;
            }
        }

        int ans = -1e9;
        fr(1, 1e5 + 5)
        {
            if (i > mx && !can[i])
                continue;
            int score = 0;
            if (i == 1)
            {
                int cost = can[i] ? 0 : 1;
                score = 1 - cost;
            }
            else
            {
                vi t = s.factorize_unique(i);
                int sub = 1 << sz(t);
                int temp = 0;
                for (int mask = 1; mask < sub; mask++)
                {
                    int mul = 1;
                    int bits = 0;
                    for (int j = 0; j < sz(t); j++)
                    {
                        if (mask & (1 << j))
                        {
                            mul *= t[j];
                            bits++;
                        }
                    }
                    if (bits % 2 == 1)
                        temp += cnt_mul[mul];
                    else
                        temp -= cnt_mul[mul];
                }
                int cost = can[i] ? (temp - 1) : max(1, temp);
                score = i - cost;
            }
            ans = max(ans, score);
        }
        return ans;
    }
};

class Solution
{
public:
    long long maxTotal(vector<int> &a, string s)
    {
        int n = a.size();
        int i = 1;
        long long ans = 0;
        if (s[0] == '1')
        {
            while (i < n && s[i] == '1')
                i++;
        }
        while (i < n)
        {
            if (s[i] == '0')
                continue;
            int cur = a[i - 1];
            int next;
            int j = i;
            while (j < n && s[j] == '1')
            {
                next = a[j++];
                if (next > cur)
                    break;
            }
            if (cur < next)
            {
                continue;
            }
            s[i - 1] = '1';
            s[j - 1] = '0';
            i = j;
        }

        for (int i = 0; i < n; i++)
        {
            if (s[i] == '1')
                ans += a[i];
        }
        return ans;
    }
};

class Solution
{
public:
    long long minEnergy(int n, int b, vector<vector<int>> &inter)
    {
        sort(inter.begin(), inter.end());

        long long time = 0;
        ll curL = inter[0][0];
        ll curR = inter[0][1];
        for (size_t i = 1; i < inter.size(); ++i)
        {
            ll l = inter[i][0];
            ll r = inter[i][1];
            if (l > curR + 1)
            {
                time += (curR - curL + 1);
                curL = l;
                curR = r;
            }
            else
            {
                curR = max(curR, r);
            }
        }
        time += (curR - curL + 1);

        long long bulbs = (b + 2) / 3;
        return time * bulbs;
    }
};

class Solution
{
};

class SegmentTree2D
{
private:
    int n, m;
    vi2 tree;

    void build_y(int vx, int lx, int rx, int vy, int ly, int ry, vi2 &matrix)
    {
        if (ly == ry)
        {
            if (lx == rx)
            {
                tree[vx][vy] = matrix[lx][ly];
            }
            else
            {
                tree[vx][vy] = max(tree[2 * vx][vy], tree[2 * vx + 1][vy]);
            }
            return;
        }
        int mid = ly + (ry - ly) / 2;
        build_y(vx, lx, rx, 2 * vy, ly, mid, matrix);
        build_y(vx, lx, rx, 2 * vy + 1, mid + 1, ry, matrix);
        tree[vx][vy] = max(tree[vx][2 * vy], tree[vx][2 * vy + 1]);
    }

    void build_x(int vx, int lx, int rx, vi2 &matrix)
    {
        if (lx != rx)
        {
            int mid = lx + (rx - lx) / 2;
            build_x(2 * vx, lx, mid, matrix);
            build_x(2 * vx + 1, mid + 1, rx, matrix);
        }
        build_y(vx, lx, rx, 1, 0, m - 1, matrix);
    }

    int query_y(int vx, int vy, int tly, int try_, int qly, int qry)
    {
        if (qly > qry)
            return -1;
        if (qly == tly && qry == try_)
            return tree[vx][vy];
        int mid = tly + (try_ - tly) / 2;
        return max(
            query_y(vx, 2 * vy, tly, mid, qly, min(qry, mid)),
            query_y(vx, 2 * vy + 1, mid + 1, try_, max(qly, mid + 1), qry));
    }

    int query_x(int vx, int tlx, int trx, int qlx, int qrx, int qly, int qry)
    {
        if (qlx > qrx)
            return -1;
        if (qlx == tlx && qrx == trx)
            return query_y(vx, 1, 0, m - 1, qly, qry);
        int mid = tlx + (trx - tlx) / 2;
        return max(
            query_x(2 * vx, tlx, mid, qlx, min(qrx, mid), qly, qry),
            query_x(2 * vx + 1, mid + 1, trx, max(qlx, mid + 1), qrx, qly, qry));
    }

public:
    SegmentTree2D(vi2 &matrix)
    {
        n = matrix.size();
        m = matrix[0].size();
        tree.assign(4 * n, vector<int>(4 * m, -1));
        build_x(1, 0, n - 1, matrix);
    }

    int query(int qlx, int qrx, int qly, int qry)
    {
        if (qlx > qrx || qly > qry)
            return -1;
        return query_x(1, 0, n - 1, qlx, qrx, qly, qry);
    }
};

// void solve()
// {

// }

// int main()
// {
//     fast_io();
//     int t = 1;
//     cin >> t;
//     while (t--)
//         solve();
//     return 0;
// }

class Solution
{
public:
    vll pref, pw;
    ll base = 1e9 + 7;
    void build(vi &a, int n)
    {
        pw[0] = 1;
        for (int i = 0; i < n; i++)
        {
            pref[i + 1] = pref[i] * base + a[i] + 7;
            pw[i + 1] = pw[i] * base;
        }
    }
    bool f(int len, vi &a)
    {
        int n = a.size();

        // map<vi, int> mp;

        // for (int i = 0; i + len - 1 < n; i++)
        // {
        //     vi temp;

        //     for (int j = i; j < i + len; j++)
        //         temp.push_back(a[j]);

        //     mp[temp]++;
        // }

        // for (int i = 0; i + len - 1 < n; i++)
        // {
        //     vi temp;

        //     for (int j = i; j < i + len; j++)
        //         temp.push_back(a[j]);

        //     if (mp[temp] == 1)
        //         return true;
        // }

        // optimized what the hell is this algo
        map<ll, int> mp;

        auto getHash = [&](int l, int r)
        {
            return pref[r + 1] - pref[l] * pw[r - l + 1];
        };

        for (int i = 0; i < n - len + 1; i++)
        {
            ll h = getHash(i, i + len - 1);
            mp[h]++;
        }

        for (int i = 0; i < n - len + 1; i++)
        {
            ll h = getHash(i, i + len - 1);
            if (mp[h] == 1)
                return true;
        }

        return false;
    }
    int smallestUniqueSubarray(vector<int> &a)
    {
        int n = a.size();
        map<int, vector<int>> mp;
        for (int i = 0; i < n; i++)
        {
            // q[a[i]].push(i);
            mp[a[i]].push_back(i);
        }

        // int ans = n;
        // int cur_len=0;
        // for (int i = 0; i < n; i++)
        // {
        //     if (!binary_search(all(mp[a[i]]), i))
        //     {
        //         continue;
        //     }

        // }
        pref.resize(n + 1), pw.resize(n + 1);
        build(a, n);
        int st = 1, end = n;
        int ans = n;
        while (end >= st)
        {
            int mid = (st + end) / 2;
            if (f(mid, a))
            {
                ans = mid;
                end = mid - 1;
            }
            else
                st = mid + 1;
        }

        return ans;
    }
};

class Solution
{
public:
    int earliestFinishTime(vector<int> &land_st, vector<int> &land_d,
                           vector<int> &water_st, vector<int> &water_d)
    {
        int n = land_st.size();
        int m = water_st.size();
        int ans = 0;

        vector<pii> land;
        for (int i = 0; i < n; i++)
            land.pb({land_st[i] + land_d[i], land_st[i]});

        vector<pii> water;
        fr(0, m)
            water.pb({water_st[i] + water_d[i], water_st[i]});
        sort(all(land));
        sort(all(water));

        int x = land[0].fi;
        for (int i = 0; i < m; i++)
            if (water[i].se >= x)
                ans = max(ans, x + water[0].fi);

        x = water[0].fi;
        for (int i = 0; i < n; i++)
            if (land[i].se >= x)
                ans = max(ans, x + land[0].fi);

        return ans;
    }
};

class Solution
{
public:
    vector<int> findRedundantDirectedConnection(vector<vector<int>> &edges)
    {
        int n = edges.size();
        vector<int> parent(n + 1, 0);
        vector<int> ans1, ans2;
        for (auto &e : edges)
        {
            int u = e[0], v = e[1];
            if (parent[v] != 0)
            {
                ans1 = {parent[v], v};
                ans2 = {u, v};
                e[1] = 0;
            }
            else
                parent[v] = u;
        }
        vector<vector<int>> adj(n + 1);
        for (auto &e : edges)
        {
            int u = e[0], v = e[1];
            if (v != 0)
                adj[u].pb(v);
        }
        vector<int> visited(n + 1, 0);
        function<bool(int, int)> dfs = [&](int u, int p)
        {
            visited[u] = 1;
            for (int v : adj[u])
            {
                if (v == p)
                    continue;
                if (visited[v] == 1)
                    return true;
                if (visited[v] == 0 && dfs(v, u))
                    return true;
            }
            visited[u] = 2;
            return false;
        };
        for (int i = 1; i <= n; i++)
        {
            if (visited[i] == 0 && dfs(i, 0))
            {
                if (ans1.empty())
                    return {parent[i], i};
                return ans1;
            }
        }
        return ans2;
    }
};
