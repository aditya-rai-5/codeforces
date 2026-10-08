#include <bits/stdc++.h>
using namespace std;

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        int n, h;
        cin >> n >> h;
        vector<int> a(n);
        for (int i = 0; i < n; i++)
            cin >> a[i];

        sort(a.begin(), a.end());
        long long ans = 0;
        vector<int> arr[] = {{2, 2, 3}, {2, 3, 2}, {3, 2, 2}};
        for (int j = 0; j < 3; j++)
        {
            int cnt = 0;
            auto temp = arr[j];
            long long cur = h;
            int k = 0;
            for (int i = 0; i < n; i++)
            {
                if (a[i] < cur)
                    cur += a[i] / 2;
                else
                {
                    while (k < 3 && cur <= a[i])
                    {
                        cur *= temp[k];
                        k++;
                    }
                    if (cur <= a[i])
                        break;
                    cur += a[i] / 2;
                }
                cnt++;
            }
            ans = max<long long>(ans, cnt);
        }
        cout << ans << '\n';
    }
    return 0;
}