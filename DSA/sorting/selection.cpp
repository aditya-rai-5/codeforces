#include<bits/stdc++.h>
using namespace std;

void selectionSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (a[j] < a[minIdx])
                minIdx = j;
        }
        if (minIdx != i)
            swap(a[i], a[minIdx]);
    }
}

int main()
{
    vector<int> a={35,50,40,25,30,60,78,20,28};
    selectionSort(a);
    for (int &x : a)
        cout << x << ' ';
}

// not stable
