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
#define fr(a, b) for (int i = (a); i <= (b); ++i)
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
    int n, k;
    cin >> n >> k;
    vll a(n);
    read(a);
    // // mapi freq;
    // vll b(n+1,0),freq(n+1,0);
    // for (auto x : a)
    // {
    //     b[x]++;
    //     freq[x]++;
    // }

    // for(int i=1;i<=n;i++){
    //     b[i] += b[i-1];
    // }

    // // int st=0;
    // int j=n-1;
    // for(int i=0;i<n;i++){
    //     if(j<i){
    //         break;
    //     }

    // }

    // mapi freq;
    // vector<ll> freq(n + 1, 0);
    // fr(1, n)
    //     freq[a[i]]++;

    // vector<ll> prefix(n + 1, 0);
    // for (int i = 1; i <= n; i++)
    //     prefix[i] = prefix[i - 1] + freq[i];

    // int idx = -1;
    // int temp = 0;
    // for (int i = 1; i <= n; i++)
    // {
    //     if (prefix[i] >= k)
    //     {
    //         idx = i;
    //         // cnt = prefix[i] - k;
    //         break;
    //     }
    // }

    // int mid = (n + 1) / 2;
    // int l = mid, r = mid;
    // if (n % 2 == 0)
    //     r++;

    // while (l > 0 && r <= n)
    // {
    //     if (a[l] == a[r])
    //     {
    //         l--;
    //         r++;
    //         continue;
    //     }
    //     bool ok = false;
    //     if (a[l] >= idx)
    //     {
    //         int cnt = prefix[a[l]] - temp;
    //         if (cnt >= 0)
    //         {
    //             // cnt--;
    //             temp++;
    //             l--;
    //             ok = true;
    //         }
    //     }
    //     // else if (a[l] > idx)
    //     // {
    //     //     l--;
    //     //     ok = true;
    //     // }

    //     if (a[r] >= idx)
    //     {
    //         int cnt = prefix[a[r]] - temp;
    //         if (cnt >= 0)
    //         {
    //             // cnt--;
    //             temp++;
    //             r++;
    //             ok = true;
    //         }
    //     }
    //     // else if (a[r] > idx)
    //     // {
    //     //     r++;
    //     //     ok = true;
    //     // }

    //     if (!ok)
    //     {
    //         NO;
    //         return;
    //     }
    // }

    // while (l > 0)
    // {
    //     int cnt=prefix[a[l]]-temp;
    //     if (a[l] >= idx && cnt >= 0)
    //     {
    //         // cnt--;
    //         temp++;
    //         l--;
    //     }
    //     // else if (a[l] > idx)
    //     // {
    //     //     l--;
    //     // }
    //     else
    //     {
    //         NO;
    //         return;
    //     }
    // }

    // while (r <= n)
    // {
    //     int cnt=prefix[a[r]]-temp;
    //     if (a[r] >= idx && cnt >= 0)
    //     {
    //         r++;
    //         // cnt--;
    //         temp++;
    //     }
    //     // else if (a[r] > idx)
    //     // {
    //     //     r++;
    //     // }
    //     else
    //     {
    //         NO;
    //         return;
    //     }
    // }

    // print(a);
    // YES;
    if (k == 1)
    {
        YES;
        return;
    }
    vll b = a;
    sort(all(b));
    ll mid = b[k - 2];

    vll temp;
    fr(0, n - 1)
    {
        if (a[i] <= mid)
        {
            temp.pb(a[i]);
        }
    }

    // fr(0, temp.size() - 1)
    // {
    //     if (temp[i] != temp[temp.size() - 1 - i])
    //     {
    //         NO;
    //         return;
    //     }
    // }

    int rem = temp.size() - k + 1;
    int st = 0, end = temp.size() - 1;

    while (st < end)
    {
        if (temp[st] != temp[end])
        {
            if (rem == 0)
            {
                NO;
                return;
            }

            if (temp[st] == mid)
            {
                st++;
                rem--;
            }
            else if (temp[end] == mid)
            {
                end--;
                rem--;
            }
            else
            {
                NO;
                return;
            }
            continue;
        }
        end--, st++;
    }
    YES;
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