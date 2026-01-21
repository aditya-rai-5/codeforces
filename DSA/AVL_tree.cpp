#include <bits/stdc++.h>
using namespace std;

class AVL
{
private:
    struct Node
    {
        int key, height, size;
        Node *left;
        Node *right;
        Node(int k) : key(k), height(1), size(1), left(NULL), right(NULL) {}
    };
    Node *root = NULL;

    int h(Node *n) { return n ? n->height : 0; }
    int sz(Node *n) { return n ? n->size : 0; }

    void upd(Node *n)
    {
        if (!n)
            return;
        n->height = 1 + max(h(n->left), h(n->right));
        n->size = 1 + sz(n->left) + sz(n->right);
    }

    int bf(Node *n) { return h(n->left) - h(n->right); }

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

    Node *minNode(Node *n)
    {
        while (n->left)
            n = n->left;
        return n;
    }

    Node *deleteRec(Node *n, int x)
    {
        if (!n)
            return n;
        if (x < n->key)
            n->left = deleteRec(n->left, x);
        else if (x > n->key)
            n->right = deleteRec(n->right, x);
        else
        {
            if (!n->left || !n->right)
            {
                Node *t = n->left ? n->left : n->right;
                if (!t)
                {
                    delete n;
                    return NULL;
                }
                *n = *t;
                delete t;
            }
            else
            {
                Node *s = minNode(n->right);
                n->key = s->key;
                n->right = deleteRec(n->right, s->key);
            }
        }
        return balance(n);
    }

    bool findRec(Node *n, int x)
    {
        while (n)
        {
            if (x == n->key)
                return true;
            if (x < n->key)
                n = n->left;
            else
                n = n->right;
        }
        return false;
    }

    pair<bool, int> predecessor(Node *n, int x)
    {
        bool f = false;
        int b = 0;
        while (n)
        {
            if (n->key < x)
            {
                f = true;
                b = n->key;
                n = n->right;
            }
            else
                n = n->left;
        }
        return {f, b};
    }

    pair<bool, int> successor(Node *n, int x)
    {
        bool f = false;
        int b = 0;
        while (n)
        {
            if (n->key > x)
            {
                f = true;
                b = n->key;
                n = n->left;
            }
            else
                n = n->right;
        }
        return {f, b};
    }

    int countLE(Node *n, int x)
    {
        if (!n)
            return 0;
        if (n->key <= x)
            return sz(n->left) + 1 + countLE(n->right, x);
        return countLE(n->left, x);
    }

    void inRec(Node *n)
    {
        if (!n)
            return;
        inRec(n->left);
        cout << n->key << " ";
        inRec(n->right);
    }
    void preRec(Node *n)
    {
        if (!n)
            return;
        cout << n->key << " ";
        preRec(n->left);
        preRec(n->right);
    }
    void postRec(Node *n)
    {
        if (!n)
            return;
        postRec(n->left);
        postRec(n->right);
        cout << n->key << " ";
    }

public:
    void insert(int x)
    {
        root = insertRec(root, x);
    }
    void deleteNode(int x)
    {
        root = deleteRec(root, x);
    }
    void find(int x) { cout << (findRec(root, x) ? "FOUND" : "NOTFOUND") << "\n"; }

    void prev(int x)
    {
        auto p = predecessor(root, x);
        cout << (p.first ? to_string(p.second) : "NONE") << "\n";
    }
    void next(int x)
    {
        auto s = successor(root, x);
        cout << (s.first ? to_string(s.second) : "NONE") << "\n";
    }

    int rangeCount(int L, int R)
    {
        return countLE(root, R) - countLE(root, L - 1);
    }

    void print_in()
    {
        if (!root)
        {
            cout << "EMPTY\n";
            return;
        }
        inRec(root);
        cout << "\n";
    }
    void print_pre()
    {
        if (!root)
        {
            cout << "EMPTY\n";
            return;
        }
        preRec(root);
        cout << "\n";
    }
    void print_post()
    {
        if (!root)
        {
            cout << "EMPTY\n";
            return;
        }
        postRec(root);
        cout << "\n";
    }

    void print_level()
    {
        if (!root)
        {
            cout << "EMPTY\n";
            return;
        }
        queue<Node *> q;
        q.push(root);
        while (!q.empty())
        {
            Node *c = q.front();
            q.pop();
            cout << c->key << " ";
            if (c->left)
                q.push(c->left);
            if (c->right)
                q.push(c->right);
        }
        cout << "\n";
    }
};

int main() {
    AVL tree;
    string line;

    // while (getline(cin, line)) {
    //     if (line.empty()) continue;

    //     stringstream ss(line);
    //     string command;
    //     ss >> command;

    //     if (command == "INSERT") {
    //         int x; ss >> x;
    //         tree.insert(x);
    //     } else if (command == "DELETE") {
    //         int x; ss >> x;
    //         tree.deleteNode(x);
    //     } else if (command == "FIND") {
    //         int x; ss >> x;
    //         tree.find(x);
    //     } else if (command == "PREV") {
    //         int x; ss >> x;
    //         tree.prev(x);
    //     } else if (command == "NEXT") {
    //         int x; ss >> x;
    //         tree.next(x);
    //     } 
    //     else if (command == "RANGE_COUNT") {
    //         int L, R; ss >> L >> R;
    //         cout << tree.rangeCount(L, R) << "\n";
    //     } 
    //     else if (command == "PRINT") {
    //         string type;
    //         ss >> type;
    //         if (type == "IN") {
    //             tree.print_in();
    //         } else if (type == "PRE") {
    //             tree.print_pre();
    //         } else if (type == "POST") {
    //             tree.print_post();
    //         } else if (type == "LEVEL") {
    //             tree.print_level();
    //         }
    //     }
    // }

    vector<int> a={35,50,40,25,30,60,78,20,28};
    for (int &x : a)
        tree.insert(x);
    tree.print_in();
    tree.print_pre();
    tree.print_post();
    tree.print_level();
    return 0;
}