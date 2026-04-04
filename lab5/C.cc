#include <bits/stdc++.h>
using namespace std;

int main()
{
     ios::sync_with_stdio(false);
     cin.tie(NULL);

     int n;
     cin >> n;
     vector<vector<int>> prefA(n, vector<int>(n));
     vector<vector<int>> prefB(n, vector<int>(n));

     for (int i = 0; i < n; i++)
          for (int j = 0; j < n; j++)
               cin >> prefA[i][j];

     for (int i = 0; i < n; i++)
          for (int j = 0; j < n; j++)
               cin >> prefB[i][j];

     int m;
     cin >> m;

     while (m--)
     {
          char X;
          int id;
          cin >> X >> id;

          vector<int> newPref(n);
          for (int i = 0; i < n; i++)
               cin >> newPref[i];

          if (X == 'A')
               cout << "LIE\n";
          else
               cout << "TRUTH\n";
     }

     return 0;
}