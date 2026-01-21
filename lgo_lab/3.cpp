#include <bits/stdc++.h>
using namespace std;

void solve2()
{
     int n, k;
     cin >> n >> k;
     vector<int> a(n);
     for (int &x : a)
     {
          // int x;
          cin >> x;
          a.push_back(x);
     }

     int st = 0;
     int end = n - 1;
     // int ans
     while (end >= st)
     {
          int mid = st + (end - st) / 2;
          int rem = mid % k;
          if (a[mid] != a[mid - rem + k])
          {
               cout << mid << endl;
               return;
          }
          
     }

     cout << st << endl;
}

int main()
{
     int t = 1;
     // cin >> t;
     while (t--)
          solve2();
     return 0;
}