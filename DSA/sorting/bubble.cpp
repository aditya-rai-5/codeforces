#include <bits/stdc++.h>
using namespace std;

void bubbleSort(vector<int> &a)
{
    int n = a.size();
    bool swapped;

    int ans=0;
    for (int i = 0; i < n - 1; i++)
    {
        swapped = false;
        for (int j = 0; j < n - i - 1; j++)
        {
            if (a[j] > a[j + 1])
            {
                swap(a[j], a[j + 1]);
                swapped = true;
                ans++;
            }
        }
        if (!swapped)
            break;
    }
    cout << ans << endl;
}

// Stable? yes
// Efficient for large data? no
int main()
{
    // int n;
    // cin >> n;
    vector<int> a={35,50,40,25,30,60,78,20,28};
    // for (int &x : a)
    //     cin >> x;
    bubbleSort(a);
    for (int &x : a)
        cout << x << ' ';
}