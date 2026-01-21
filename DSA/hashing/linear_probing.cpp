#include <bits/stdc++.h>
using namespace std;

class HashTableLinear
{
    int M;
    vector<int> table;
    const int EMPTY = -1, DELETED = -2;

public:
    HashTableLinear(int m) : M(m), table(m, EMPTY) {}

    int hashFunc(int k) { return k % M; }

    void insertKey(int k)
    {
        int idx = hashFunc(k);
        for (int i = 0; i < M; i++)
        {
            int probe = (idx + i) % M;
            if (table[probe] == EMPTY || table[probe] == DELETED)
            {
                table[probe] = k;
                return;
            }
        }
    }

    bool searchKey(int k)
    {
        int idx = hashFunc(k);
        for (int i = 0; i < M; i++)
        {
            int probe = (idx + i) % M;
            if (table[probe] == EMPTY)
                return false;
            if (table[probe] == k)
                return true;
        }
        return false;
    }

    void deleteKey(int k)
    {
        int idx = hashFunc(k);
        for (int i = 0; i < M; i++)
        {
            int probe = (idx + i) % M;
            if (table[probe] == EMPTY)
                return;
            if (table[probe] == k)
            {
                table[probe] = DELETED;
                return;
            }
        }
    }
};