#include <bits/stdc++.h>
using namespace std;

void solve() {
  int n;
  cin >> n;

  vector<vector<int>> g(n, vector<int>(n));
  vector<int> deg(n, 0);

  for (int i = 0; i < n; i++) {
    string s;
    cin >> s;
    for (int j = 0; j < n; j++) {
      g[i][j] = s[j] - '0';
      if (g[i][j] == 1)
        deg[i]++;
    }
  }

  vector<int> order(n);
  iota(order.begin(), order.end(), 0);

  sort(order.begin(), order.end(),
       [&](int a, int b) { return deg[a] > deg[b]; });

  for (int i = n - 1; i >= 0; i--)
    cout << order[i] << ' ';
  cout << endl;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--)
    solve();
  return 0;
}
