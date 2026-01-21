#include <bits/stdc++.h>
using namespace std;

int partitionFirst(vector<int> &a, int l, int r)
{
    int pivot = a[l];
    int i = l, j = r;
    while (i <= j)
    {
        while (a[i] < pivot)
            i++;
        while (a[j] > pivot)
            j--;
        if (i <= j)
            swap(a[i++], a[j--]);
    }
    return i;
}

void quickSortFirst(vector<int> &a, int l, int r, int depth = 0)
{
    if (l >= r)
        return;
    int p = partitionFirst(a, l, r);
    quickSortFirst(a, l, p - 1, depth + 1);
    quickSortFirst(a, p, r, depth + 1);
}

int main()
{
    // int n;
    // cin >> n;
    vector<int> a={35,50,40,25,30,60,78,20,28};
    // for (int &x : a)
    //     cin >> x;
    quickSortFirst(a, 0, a.size() - 1);
    for (int &x : a)
        cout << x << ' ';
}