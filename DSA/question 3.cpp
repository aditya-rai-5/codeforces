#include <bits/stdc++.h>
using namespace std;

class AVL
{
private:
    struct Node
    {
        int key;
        int height, size;
        long long sum;
        Node *left, *right;
        Node(int k) : key(k), height(1), size(1), sum(k), left(NULL), right(NULL) {}
    };

    Node *root = NULL;

    int h(Node *n) { return n ? n->height : 0; }
    int sz(Node *n) { return n ? n->size : 0; }
    long long sm(Node *n) { return n ? n->sum : 0; }

    void upd(Node *n)
    {
        if (!n)
            return;
        n->height = 1 + max(h(n->left), h(n->right));
        n->size = 1 + sz(n->left) + sz(n->right);
        n->sum = n->key + sm(n->left) + sm(n->right);
    }

    int bf(Node *n) { return n ? h(n->left) - h(n->right) : 0; }

    Node *rotateRight(Node *y)
    {
        Node *x = y->left;
        y->left = x->right;
        x->right = y;
        upd(y);
        upd(x);
        return x;
    }
    Node *rotateLeft(Node *x)
    {
        Node *y = x->right;
        x->right = y->left;
        y->left = x;
        upd(x);
        upd(y);
        return y;
    }

    Node *balance(Node *n)
    {
        if (!n)
            return n;
        upd(n);
        if (bf(n) > 1)
        {
            if (bf(n->left) < 0)
                n->left = rotateLeft(n->left);
            return rotateRight(n);
        }
        if (bf(n) < -1)
        {
            if (bf(n->right) > 0)
                n->right = rotateRight(n->right);
            return rotateLeft(n);
        }
        return n;
    }

    Node *insertRec(Node *n, int x)
    {
        if (!n)
            return new Node(x);
        if (x < n->key)
            n->left = insertRec(n->left, x);
        else if (x > n->key)
            n->right = insertRec(n->right, x);
        return balance(n);
    }

    int rankRec(Node *n, int x)
    {
        if (!n)
            return 0;
        if (x <= n->key)
            return rankRec(n->left, x);
        return 1 + sz(n->left) + rankRec(n->right, x);
    }

    pair<bool, int> selectRec(Node *n, int k)
    {
        if (!n || k < 1 || k > sz(n))
            return {false, 0};
        int L = sz(n->left);
        if (k == L + 1)
            return {true, n->key};
        if (k <= L)
            return selectRec(n->left, k);
        return selectRec(n->right, k - L - 1);
    }

    long long prefix(Node *n, int x)
    {
        if (!n)
            return 0;
        if (x < n->key)
            return prefix(n->left, x);
        return sm(n->left) + n->key + prefix(n->right, x);
    }

    void inorder(Node *n)
    {
        if (!n)
            return;
        inorder(n->left);
        cout << n->key << " ";
        inorder(n->right);
    }

public:
    void insert(int x) { root = insertRec(root, x); }
    int rank(int x) { return rankRec(root, x); }
    int selectK(int k)
    {
        auto p = selectRec(root, k);
        return p.first ? p.second : -1;
    }
    long long rangeSum(int L, int R)
    {
        return prefix(root, R) - prefix(root, L - 1);
    }
    void print_in()
    {
        inorder(root);
        cout << "\n";
    }
};

int main()
{
    AVL tree;
    string line;

    while (getline(cin, line))
    {
        if (line.empty())
            continue;

        stringstream ss(line);
        string command;
        ss >> command;

        if (command == "INSERT")
        {
            int x;
            ss >> x;
            tree.insert(x);
        }
        else if (command == "RANK")
        {
            int x;
            ss >> x;
            cout << tree.rank(x) << endl;
        }
        else if (command == "SELECT")
        {
            int k;
            ss >> k;
            cout << tree.selectK(k) << endl;
        }
        else if (command == "RANGE_SUM")
        {
            int L, R;
            ss >> L >> R;
            cout << tree.rangeSum(L, R) << endl;
        }
    }

    return 0;
}