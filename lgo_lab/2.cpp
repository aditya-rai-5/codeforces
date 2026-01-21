#include <bits/stdc++.h>
using namespace std;

void solve2()
{
     int n;
     cin >> n;

     vector<int> a(n, 0);
     for (int i = 0; i < n; i++)
          cin >> a[i];

     // a[n + 1] = INT_MAX;
     int miss = 0;
     bool ok = false;

     for (int i = 1; i < n - 1; i++)
     {
          if (a[i] > a[i - 1] && a[i] > a[i + 1])
          {
               miss = i;
               if (i > 1 && a[i - 2] > a[i + 1])
                    miss++, ok = true;
               break;
          }
     }

     int st = 0;
     int end = n - 1;

     if (!ok)
     {
          while (end >= st)
          {
               int mid = (end - st) / 2 + st;

               if (a[mid] > a[miss])
               {
                    end = mid - 1;
               }
               else
               {
                    st = mid + 1;
               }
          }

          for (int i = miss; i + 1 < st; i++)
               swap(a[i], a[i + 1]);
     }

     else
     {
          while (end >= st)
          {
               int mid = (end - st) / 2 + st;

               if (a[mid] > a[miss])
               {
                    end = mid - 1;
               }
               else
               {
                    st = mid + 1;
               }
          }

          for (int i = miss - 1; i >= st; i--)
               swap(a[i], a[i + 1]);
     }

     cout << "Misplaced index: " << miss << endl;
     cout << "final array after correction: ";
     for (int x : a)
          cout
              << x << ' ';
     cout << endl;
}

int main()
{
     int t = 1;
     // cin >> t;
     while (t--)
          solve2();
     return 0;
}