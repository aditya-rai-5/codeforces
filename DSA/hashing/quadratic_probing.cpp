#include <bits/stdc++.h>
using namespace std;

class HashTableQuadratic
{
    int M;
    vector<int> table;
    const int EMPTY = -1;

public:
    HashTableQuadratic(int m) : M(m), table(m, EMPTY) {}

    int hashFunc(int k) { return k % M; }

    void insertKey(int k)
    {
        int h = hashFunc(k);
        for (int i = 0; i < M; i++)
        {
            int probe = (h + i * i) % M;
            if (table[probe] == EMPTY)
            {
                table[probe] = k;
                return;
            }
        }
    }

    bool searchKey(int k)
    {
        int h = hashFunc(k);
        for (int i = 0; i < M; i++)
        {
            int probe = (h + i * i) % M;
            if (table[probe] == EMPTY)
                return false;
            if (table[probe] == k)
                return true;
        }
        return false;
    }
};