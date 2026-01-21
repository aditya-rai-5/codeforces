#include <bits/stdc++.h>
using namespace std;

void solve1()
{
     int n;
     cin >> n;
     vector<int> a(n);
     for (int &x : a)
          cin >> x;

     map<int, int> freq, occ;
     for (int i = 0; i < n; i++)
     {
          freq[a[i]]++;
          if (!occ.count(a[i]))
               occ[a[i]] = i;
     }

     vector<int> uni;
     for (auto p : freq)
          uni.push_back(p.first);

     sort(uni.begin(), uni.end(), [&](const int &x, const int &y)
          {
          if(freq[x]!=freq[y])
               return freq[x]>freq[y];
          return occ[x]<occ[y]; });

     vector<int> ans;
     for (int i = 0; i < uni.size(); i++)
          for (int j = 0; j < freq[uni[i]]; j++)
               ans.push_back(uni[i]);

     for (int x : ans)
          cout << x << ' ';
     cout << endl;
}

int main()
{
     int t = 1;
     // cin >> t;
     while (t--)
          solve1();
     return 0;
}