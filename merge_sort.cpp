#include <bits/stdc++.h>
using namespace std;

void f(vector<int> &a, int st, int mid, int end)
{
    vector<int> temp(end - st + 1);
    int i = st, j = mid + 1, k = 0;
    while (i <= mid && j <= end)
    {
        if (a[i] < a[j])
            temp[k++] = a[i++];
        else
            temp[k++] = a[j++];
    }
    while (i <= mid)
        temp[k++] = a[i++];
    while (j <= end)
        temp[k++] = a[j++];
    for (int i = st; i <= end; ++i)
        a[i] = temp[i - st];
}
void partition(vector<int> &a, int st, int end)
{
    if (end <= st)
        return;
    int mid = st + (end - st) / 2;
    partition(a, st, mid);
    partition(a, mid + 1, end);

    f(a, st, mid, end);
}
void merge_sort(vector<int> &a)
{
    partition(a, 0, a.size() - 1);
}

void quick_sort(vector<int> &a, int st, int end)
{
    if (st >= end)
        return;
    int pivot = a[end];
    int i = st - 1;
    for (int j = st; j < end; ++j)
    {
        if (a[j] < pivot)
        {
            ++i;
            swap(a[i], a[j]);
        }
    }
    swap(a[i + 1], a[end]);
    quick_sort(a, st, i);
    quick_sort(a, i + 2, end);
}

int main()
{
    vector<int> a = {5, 4, 3, 2, 1};
    // merge_sort(a, 0, a.size() - 1);
    quick_sort(a, 0, a.size() - 1);
    for (int x : a)
        cout << x << ' ';
    return 0;
}