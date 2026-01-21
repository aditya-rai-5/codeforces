class HashTableDouble
{
    int M;
    vector<int> table;
    const int EMPTY = -1;

public:
    HashTableDouble(int m) : M(m), table(m, EMPTY) {}

    int h1(int k) { return k % M; }
    int h2(int k) { return 1 + (k % (M - 1)); }

    void insertKey(int k)
    {
        int a = h1(k);
        int b = h2(k);

        for (int i = 0; i < M; i++)
        {
            int probe = (a + i * b) % M;
            if (table[probe] == EMPTY)
            {
                table[probe] = k;
                return;
            }
        }
    }

    bool searchKey(int k)
    {
        int a = h1(k);
        int b = h2(k);
        for (int i = 0; i < M; i++)
        {
            int probe = (a + i * b) % M;
            if (table[probe] == EMPTY)
                return false;
            if (table[probe] == k)
                return true;
        }
        return false;
    }
};