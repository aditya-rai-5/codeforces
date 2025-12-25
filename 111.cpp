#include <bits/stdc++.h>
using namespace std;

void solve() {
  int n, x;
  cin >> n >> x;
  vector<int> a(n);
  for (int &x : a)
    cin >> x;

  sort(a.begin(), a.end());
  int st = 0;
  int end = n - 1;
  long long ans = 0;
  long long sum = 0;
  vector<int> num;
  while (end >= st) {
    // if (sum + a[st] >= x) {
    //   num.push_back(a[st]);
    //   ans += a[st];
    //   sum = (sum + a[st]) % x;
    //   st++;
    // } else if (sum + a[end] >= x) {
    //   ans += a[end];
    //   sum = (sum + a[end]) % x;
    //   num.push_back(a[end]);
    //   end--;
    // } else if (st < end && sum + a[st] + a[end] >= x) {
    //   ans += a[end];
    //   sum = (sum + a[end] + a[st]) % x;
    //   num.push_back(a[st]);
    //   num.push_back(a[end]);
    //   st++;
    //   end--;
    // } else {
    //   sum = (sum + a[st]) % x;
    //   num.push_back(a[st]);
    //   st++;
    // }
    if (sum + a[end] >= x) {
      sum = (sum + a[end]) % x;
	  ans+=a[end];
      num.push_back(a[end]);
      end--;
    } else {
      sum = (sum+a[st])%x;
      num.push_back(a[st]);
      st++;
    }
  }

  cout << ans << endl;
  for (int x : num)
    cout << x << " ";
  cout << endl;
}

int main() {
  int t = 1;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}