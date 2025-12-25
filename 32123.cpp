#include <bits/stdc++.h>
using namespace std;

void solve() {
  int n;
  cin >> n;
  vector<int> a(n);
  for (int &x : a)
    cin >> x;
  sort(a.begin(), a.end());
  int ans = 0;
  int groupSize = 0;

  for (int i = 0; i < n; i++) {
    groupSize++;
    if (groupSize >= a[i]) {
      ans++;
      groupSize = 0;
    }
  }
  cout << ans << endl;
}
int main() {
  int t;
  cin >> t;
  while (t--)
    solve();
  return 0;
}