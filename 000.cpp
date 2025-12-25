#include<bits/stdc++.h>
using namespace std;
using ll=long long;

void solve(){
    int n;
    cin>>n;
    vector<int> a(n);
    for(int&x:a)cin>>x;

    long long ans=0;
    for(int i=0;i<n-1;i++)ans+=max(a[i+1],a[i]);
    ans+=max(a[0],a[n-1]);
    ans -= *max_element(a.begin(), a.end());    cout<<ans<<endl;
}

int main(){
    int t=1;
    cin>>t;
    while(t--){
        solve();
    }
    return 0;
}