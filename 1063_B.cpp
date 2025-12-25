#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T))
        return 0;
    while (T--)
    {
        int n;
        cin >> n;
        vector<int> a1(n), a2(n);
        for (int i = 0; i < n; i++)
            cin >> a1[i];
        for (int i = 0; i < n; i++)
            cin >> a2[i];
        int M = 2 * n;
        const int INF = 1e9;
        vector<int> prefMinTop(n), prefMaxTop(n), suffMinBot(n), suffMaxBot(n);
        for (int i = 0; i < n; i++)
        {
            if (i == 0)
            {
                prefMinTop[i] = a1[i];
                prefMaxTop[i] = a1[i];
            }
            else
            {
                prefMinTop[i] = min(prefMinTop[i - 1], a1[i]);
                prefMaxTop[i] = max(prefMaxTop[i - 1], a1[i]);
            }
        }
        for (int i = n - 1; i >= 0; i--)
        {
            if (i == n - 1)
            {
                suffMinBot[i] = a2[i];
                suffMaxBot[i] = a2[i];
            }
            else
            {
                suffMinBot[i] = min(suffMinBot[i + 1], a2[i]);
                suffMaxBot[i] = max(suffMaxBot[i + 1], a2[i]);
            }
        }
        vector<int> best(M + 3, INF);
        for (int c = 0; c < n; c++)
        {
            int mn = min(prefMinTop[c], suffMinBot[c]);
            int mx = max(prefMaxTop[c], suffMaxBot[c]);
            if (mn >= 1 && mn <= M)
                best[mn] = min(best[mn], mx);
        }
        for (int v = M; v >= 1; --v)
            best[v] = min(best[v], best[v + 1]);
        ll ans = 0;
        for (int l = 1; l <= M; l++)
        {
            if (best[l] == INF)
                continue;
            int minmx = best[l];
            if (minmx <= M)
                ans += (ll)(M - minmx + 1);
        }
        cout << ans << "\n";
    }
    return 0;
}
