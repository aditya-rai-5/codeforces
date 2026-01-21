#include<bits/stdc++.h>
using namespace std;

void insertionSort(vector<int>& a) {
    int n = a.size();
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}
// stable sorting
// on small arrays,
// on nearly sorted data,
// as a component of hybrid sorts.
int main()
{
    // int n;
    // cin >> n;
    vector<int> a={35,50,40,25,30,60,78,20,28};
    // for (int &x : a)
    //     cin >> x;
    insertionSort(a);
    for (int &x : a)
        cout << x << ' ';
}