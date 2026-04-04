#include <bits/stdc++.h>
using namespace std;

int main()
{
     int N;
     cin >> N;
     vector<tuple<long long, long long, int>> a(N);
     for (int i = 0; i < N; i++)
     {
          long long s, f;
          cin >> s >> f;
          a[i] = {f, s, i};
     }
     sort(a.begin(), a.end());
     vector<int> select;
     long long last = -1;
     for (auto &act : a)
     {
          long long f = get<0>(act);
          long long s = get<1>(act);
          int idx = get<2>(act);
          if (s >= last)
          {
               select.push_back(idx);
               last = f;
          }
     }
     cout << select.size() << "\n";
     for (int i = 0; i < (int)select.size(); i++)
     {
          if (i)
               cout << " ";
          cout << select[i];
     }
     cout << "\n";

     return 0;
}