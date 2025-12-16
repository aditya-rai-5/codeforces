#include <bits/stdc++.h>
using namespace std;

void solve() {
  int n, m;
  cin >> n >> m;
  vector<string> s(n);
  for (string &x : s)
    cin >> x;
  // vector<string> s2(n);
  for (int i = 0; i < m; i++) {
    int k = n - 1;
    for (int j = n - 1; j >= 0; j--) {
      if (s[j][i] == 'o') {
        k = j - 1;
      }
      if (s[j][i] == '*') {
        if (j != k)
          swap(s[j][i], s[k][i]);
        k--;
      }
    }
  }
  for (string x : s) {
    cout << x << endl;
  }
}

int main() {
  int t = 1;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}