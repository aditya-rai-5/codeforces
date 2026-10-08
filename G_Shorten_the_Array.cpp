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

class node
{
public:
    node *child[2];
    int cnt;
    node()
    {
        child[0] = nullptr;
        child[1] = nullptr;
        cnt = 0;
    }
};

class trie
{
    node *head;

public:
    trie() { head = new node(); }
    ~trie() { clear(head); }
    void clear(node *n)
    {
        if (!n)
            return;
        clear(n->child[0]);
        clear(n->child[1]);
        delete n;
    }
    void insert(int x)
    {
        node *temp = head;
        temp->cnt++;
        for (int i = 31; i >= 0; i--)
        {
            int bit = (x >> i) & 1;
            if (temp->child[bit] == nullptr)
                temp->child[bit] = new node();
            temp = temp->child[bit];
            temp->cnt++;
        }
    }

    void remove(int x)
    {
        node *temp = head;
        temp->cnt--;
        for (int i = 31; i >= 0; i--)
        {
            int bit = (x >> i) & 1;
            temp = temp->child[bit];
            temp->cnt--;
        }
    }

    int query(int x)
    {
        if (head->cnt == 0)
            return -1; // Empty trie

        node *temp = head;
        int res = 0;
        for (int i = 31; i >= 0; i--)
        {
            int bit = (x >> i) & 1;
            int target = 1 - bit;

            if (temp->child[target] != nullptr && temp->child[target]->cnt > 0)
            {
                res |= (1 << i);
                temp = temp->child[target];
            }
            else
            {
                temp = temp->child[bit];
            }
        }
        return res;
    }
};

// const int mx = 31 * (2e5 + 1);
// int trie[mx][2];
// int cnt[mx];
// int node_cnt = 0;

// void init()
// {
//     for (int i = 0; i <= node_cnt; i++)
//     {
//         trie[i][0] = trie[i][1] = 0;
//         cnt[i] = 0;
//     }
//     node_cnt = 0;
// }
// void insert(int x)
// {
//     int node = 0;
//     cnt[node]++;
//     for (int i = 31; i >= 0; i--)
//     {
//         int bit = (x >> i) & 1;
//         if (trie[node][bit] == 0)
//         {
//             trie[node][bit] = ++node_cnt;
//         }
//         node = trie[node][bit];
//         cnt[node]++;
//     }
// }

// void remove(int x)
// {
//     int node = 0;
//     cnt[node]--;
//     for (int i = 31; i >= 0; i--)
//     {
//         int bit = (x >> i) & 1;
//         node = trie[node][bit];
//         cnt[node]--;
//     }
// }

// int query(int x)
// {
//     if (cnt[0] == 0)
//         return -1;

//     int node = 0;
//     int ans = 0;
//     for (int i = 31; i >= 0; i--)
//     {
//         int bit = (x >> i) & 1;
//         int tar = 1 - bit;

//         if (trie[node][tar] && cnt[trie[node][tar]] > 0)
//             ans |= (1 << i),
//                 node = trie[node][tar];
//         else
//             node = trie[node][bit];
//     }
//     return ans;
// }

void solve()
{
    int n, k;
    cin >> n >> k;
    vi a(n);
    read(a);
    // int mx = *max_element(all(a));
    if (k == 0)
    {
        cout << 1 << endl;
        return;
    }

    // init();
    trie t;
    int ans = n + 1;
    int j = 0;

    fr(0,n)
    {
        while (t.query(a[i]) >= k)
        {
            ans = min(ans, i - j + 1);
            t.remove(a[j]);
            j++;
        }
        t.insert(a[i]);
    }

    if (ans == n + 1)
    {
        cout << "-1\n";
        return;
    }
    // int ans = -1;
    // int st = 2, end = n;
    // while (st <= end)
    // {
    //     int mid = (st + end) / 2;
    //     init();
    //     int j = 0;
    //     bool ok = false;
    //     for (int i = 0; i < mid; i++)
    //     {
    //         insert(a[i]);
    //         if ((query(a[i])) >= k)
    //         {
    //             ok = true;
    //             break;
    //         }
    //     }
    //     if (!ok)
    //         for (int i = mid; i < n; i++)
    //         {
    //             insert(a[i]);
    //             remove(a[i - mid]);
    //             if ((query(a[i])) >= k)
    //             {
    //                 ok = true;
    //                 break;
    //             }
    //         }

    //     if (ok)
    //         ans = mid,
    //         end = mid - 1;
    //     else
    //         st = mid + 1;
    // }

    // if (ans == n)
    // {
    //     trie t;
    //     for (int i = 0; i < n; i++)
    //         t.insert(a[i]);
    //     bool ok = false;
    //     for (int i = 0; i < n; i++)
    //     {
    //         if ((t.query(a[i])) >= k)
    //         {
    //             ok = true;
    //             break;
    //         }
    //     }
    //     if (!ok)
    //     {
    //         cout << -1 << endl;
    //         return;
    //     }
    // }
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