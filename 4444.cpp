#include <algorithm>
#include <bits/stdc++.h>
#include <climits>
#include <string>
using namespace std;

void solve() {
  long long n, s;
  cin >> n >> s;
  string a = to_string(n);
  string b = to_string(s);
  int k = b.size() - 1;
  //   vector<int> ans;
  string ans;
  for (int i = a.size() - 1; i >= 0; i--) {
    if (b[k] < a[i]) {
      if (k <= 0) {
        cout << -1 << endl;
        return;
      }
      int num = (b[k - 1] - '0') * 10 + (b[k] - '0');
      //   cout<<num<<endl;
      int n_a = a[i] - '0';
      int n_b = num - n_a;
      if (n_b > 9||n_b<0) {
        cout << -1 << endl;
        return;
      }
      //   ans.push_back(n_b);
      ans = to_string(n_b) + ans;
      k -= 2;
    } else {
      if (k < 0) {
        cout << -1 << endl;
        return;
      }
      int num = b[k] - '0';
      int n_a = a[i] - '0';
      int n_b = num - n_a;
      //   ans.push_back(n_b);
      ans = to_string(n_b) + ans;

      k--;
    }
  }
  if(k>=0){
    ans=b.substr(0,k+1)+ans;
  }
  //   reverse(ans.begin(), ans.end());
  //   string
  cout << stoll(ans) << endl;
}

int main() {
  int t = 1;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}