#include <bits/stdc++.h>
using namespace std;

void merge(vector<int> &a, int l, int m, int r)
{
    vector<int> left(a.begin() + l, a.begin() + m + 1);
    vector<int> right(a.begin() + m + 1, a.begin() + r + 1);

    int i = 0, j = 0, k = l;
    while (i < left.size() && j < right.size())
    {
        if (left[i] <= right[j])
            a[k++] = left[i++];
        else
            a[k++] = right[j++];
    }

    while (i < left.size())
        a[k++] = left[i++];
    while (j < right.size())
        a[k++] = right[j++];
}

void mergeSort(vector<int> &a, int l, int r)
{
    if (l >= r)
        return;
    int m = (l + r) / 2;
    mergeSort(a, l, m);
    mergeSort(a, m + 1, r);
    merge(a, l, m, r);
}

int main()
{
    // int n;
    // cin >> n;
    vector<int> a={35,50,40,25,30,60,78,20,28};
    // for (int &x : a)
    //     cin >> x;
    mergeSort(a, 0, a.size() - 1);
    for (int &x : a)
        cout << x << ' ';
}