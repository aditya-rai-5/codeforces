#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int lim = 2000;
vector<int> primes;
vector<char> is_composite(lim + 1, 0);
void jadu()
{
    for (int i = 2; i <= lim; ++i)
    {
        if (!is_composite[i])
        {
            primes.push_back(i);
            if ((ll)i * i <= lim)
                for (int j = i * i; j <= lim; j += i)
                    is_composite[j] = 1;
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    jadu();
    while (t--)
    {
        int n;
        cin >> n;
        ll g = 0;
        for (int i = 0; i < n; i++)
        {
            unsigned long long a;
            cin >> a;
            if (i == 0)
                g = (ll)a;
            else
                g = gcd(g, (ll)a);
        }

        if (g == 1)
        {
            cout << 2 << endl;
            continue;
        }

        bool ok = false;
        for (int x : primes)
        {
            if (g % x != 0)
            {
                cout << x << endl;
                ok = true;
                break;
            }
        }
        if (ok)
            continue;

        int cand = primes.back() + 1;
        if (cand % 2 == 0)
            cand++;
        while (true)
        {
            bool is_pri = true;
            for (int x : primes)
            {
                if ((ll)x * x > cand)
                    break;
                if (cand % x == 0)
                {
                    is_pri = false;
                    break;
                }
            }
            if (is_pri)
            {
                if (g % cand != 0)
                {
                    cout << cand << endl;
                    break;
                }
            }
            cand += 2;
        }
    }
    return 0;
}