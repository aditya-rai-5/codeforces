#include<bits/stdc++.h>
using namespace std;

void heapify(vector<int>& a, int n, int i) {
    int largest = i;
    int l = 2 * i + 1, r = 2 * i + 2;

    if (l < n && a[l] > a[largest]) largest = l;

    if (r < n && a[r] > a[largest]) largest = r;

    if (largest != i) {
        swap(a[i], a[largest]);
        heapify(a, n, largest);
    }
}

void heapSort(vector<int>& a) {
    int n = a.size();

    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(a, n, i);


    for (int i = n - 1; i > 0; i--) {
        swap(a[0], a[i]);
        heapify(a, i, 0);
    }
}

int main()
{
    // int n;
    // cin >> n;
    vector<int> a={35,50,40,25,30,60,78,20,28};
    // for (int &x : a)
    //     cin >> x;
    heapSort(a);
    for (int &x : a)
        cout << x << ' ';
}
/*
Heap sort is:
    In-place
    Not stable
    Harder to modify for stability without extra memory
*/

/*
| Algorithm      | Best Case  | Avg Case   | Worst Case | Space    | Stable | Recursive |
| -------------- | ---------- | ---------- | ---------- | -------- | ------ | --------- |
| Bubble Sort    | O(n)       | O(n²)      | O(n²)      | O(1)     | Yes    | No        |
| Selection Sort | O(n²)      | O(n²)      | O(n²)      | O(1)     | No     | No        |
| Insertion Sort | O(n)       | O(n²)      | O(n²)      | O(1)     | Yes    | No        |
| Quick Sort     | O(n log n) | O(n log n) | O(n²)      | O(log n) | No     | Yes       |
| Merge Sort     | O(n log n) | O(n log n) | O(n log n) | O(n)     | Yes    | Yes       |
| Heap Sort      | O(n log n) | O(n log n) | O(n log n) | O(1)     | No     | Yes       |
*/