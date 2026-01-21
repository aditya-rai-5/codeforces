
#include <bits/stdc++.h>
using namespace std;

class HashTableChaining
{
    int M;
    vector<vector<int>> table;

public:
    HashTableChaining(int m) : M(m)
    {
        table.resize(M);
    }

    int hashFunc(int key) { return key % M; }

    void insertKey(int key)
    {
        int idx = hashFunc(key);
        table[idx].push_back(key);
    }

    bool searchKey(int key)
    {
        int idx = hashFunc(key);
        for (int x : table[idx])
            if (x == key)
                return true;
        return false;
    }

    void deleteKey(int key)
    {
        int idx = hashFunc(key);
        auto &bucket = table[idx];
        bucket.erase(remove(bucket.begin(), bucket.end(), key), bucket.end());
    }
};