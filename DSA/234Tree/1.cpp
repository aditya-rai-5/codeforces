#include <bits/stdc++.h>
using namespace std;

struct TreeNode
{
    vector<int> keys;
    vector<TreeNode *> children;
    bool isLeaf;

    TreeNode(bool leaf) : isLeaf(leaf) {}
};

class Tree
{
private:
    TreeNode *root;

    void splitChild(TreeNode *parent, int index)
    {
        TreeNode *fullChild = parent->children[index];
        TreeNode *newChild = new TreeNode(fullChild->isLeaf);

        parent->keys.insert(parent->keys.begin() + index, fullChild->keys[1]);
        parent->children.insert(parent->children.begin() + index + 1, newChild);

        newChild->keys.push_back(fullChild->keys[2]);
        fullChild->keys.resize(1);

        if (!fullChild->isLeaf)
        {
            newChild->children.push_back(fullChild->children[2]);
            newChild->children.push_back(fullChild->children[3]);
            fullChild->children.resize(2);
        }
    }

    void insertNonFull(TreeNode *node, int key)
    {
        int i = node->keys.size() - 1;

        if (node->isLeaf)
        {
            node->keys.push_back(0);
            while (i >= 0 && node->keys[i] > key)
            {
                node->keys[i + 1] = node->keys[i];
                i--;
            }
            node->keys[i + 1] = key;
        }
        else
        {
            while (i >= 0 && node->keys[i] > key)
                i--;
            i++;
            if (node->children[i]->keys.size() == 3)
            {
                splitChild(node, i);
                if (node->keys[i] < key)
                    i++;
            }
            insertNonFull(node->children[i], key);
        }
    }

    TreeNode *findNodeHelper(TreeNode *node, int key)
    {
        while (node)
        {
            int i = 0;
            while (i < node->keys.size() && key > node->keys[i])
                i++;
            if (i < node->keys.size() && node->keys[i] == key)
                return node;
            if (node->isLeaf)
                return nullptr;
            node = node->children[i];
        }
        return nullptr;
    }

    void inorderPrint(TreeNode *node)
    {
        if (!node)
            return;
        if (node->isLeaf)
        {
            for (size_t i = 0; i < node->keys.size(); ++i)
                cout << node->keys[i] << " ";
        }
        else
        {
            size_t n = node->keys.size();
            for (size_t i = 0; i < n; ++i)
            {
                if (i < node->children.size())
                    inorderPrint(node->children[i]);
                cout << node->keys[i] << " ";
            }
            if (node->children.size() > n)
                inorderPrint(node->children[n]);
        }
    }

    void removeFromLeaf(TreeNode *node, int idx)
    {
        node->keys.erase(node->keys.begin() + idx);
    }

    int getPredecessor(TreeNode *node, int idx)
    {
        TreeNode *cur = node->children[idx];
        while (!cur->isLeaf)
            cur = cur->children.back();
        return cur->keys.back();
    }

    int getSuccessor(TreeNode *node, int idx)
    {
        TreeNode *cur = node->children[idx + 1];
        while (!cur->isLeaf)
            cur = cur->children.front();
        return cur->keys.front();
    }

    void borrowFromPrev(TreeNode *node, int idx)
    {
        TreeNode *child = node->children[idx];
        TreeNode *sibling = node->children[idx - 1];

        child->keys.insert(child->keys.begin(), node->keys[idx - 1]);
        node->keys[idx - 1] = sibling->keys.back();
        sibling->keys.pop_back();

        if (!sibling->isLeaf)
        {
            child->children.insert(child->children.begin(), sibling->children.back());
            sibling->children.pop_back();
        }
    }

    void borrowFromNext(TreeNode *node, int idx)
    {
        TreeNode *child = node->children[idx];
        TreeNode *sibling = node->children[idx + 1];

        child->keys.push_back(node->keys[idx]);
        node->keys[idx] = sibling->keys.front();
        sibling->keys.erase(sibling->keys.begin());

        if (!sibling->isLeaf)
        {
            child->children.push_back(sibling->children.front());
            sibling->children.erase(sibling->children.begin());
        }
    }

    void mergeChildren(TreeNode *node, int idx)
    {
        TreeNode *child = node->children[idx];
        TreeNode *sibling = node->children[idx + 1];

        child->keys.push_back(node->keys[idx]);
        for (int k : sibling->keys)
            child->keys.push_back(k);

        if (!child->isLeaf)
        {
            for (TreeNode *c : sibling->children)
                child->children.push_back(c);
        }

        node->keys.erase(node->keys.begin() + idx);
        node->children.erase(node->children.begin() + idx + 1);
        delete sibling;
    }

    void fill(TreeNode *node, int idx)
    {
        if (idx != 0 && node->children[idx - 1]->keys.size() >= 2)
            borrowFromPrev(node, idx);
        else if (idx != node->children.size() - 1 && node->children[idx + 1]->keys.size() >= 2)
            borrowFromNext(node, idx);
        else
        {
            if (idx != node->children.size() - 1)
                mergeChildren(node, idx);
            else
                mergeChildren(node, idx - 1);
        }
    }

    void remove(TreeNode *node, int key)
    {
        if (!node)
            return;

        int idx = 0;
        while (idx < node->keys.size() && node->keys[idx] < key)
            idx++;

        if (idx < node->keys.size() && node->keys[idx] == key)
        {
            if (node->isLeaf)
                removeFromLeaf(node, idx);
            else
            {
                if (node->children[idx]->keys.size() >= 2)
                {
                    int pred = getPredecessor(node, idx);
                    node->keys[idx] = pred;
                    remove(node->children[idx], pred);
                }
                else if (node->children[idx + 1]->keys.size() >= 2)
                {
                    int succ = getSuccessor(node, idx);
                    node->keys[idx] = succ;
                    remove(node->children[idx + 1], succ);
                }
                else
                {
                    mergeChildren(node, idx);
                    remove(node->children[idx], key);
                }
            }
        }
        else
        {
            if (node->isLeaf)
                return;
            bool flag = (idx == node->keys.size());
            if (node->children[idx]->keys.size() < 2)
                fill(node, idx);
            if (flag && idx > node->keys.size())
                remove(node->children[idx - 1], key);
            else
                remove(node->children[idx], key);
        }
    }

public:
    Tree() { root = nullptr; }

    void insertNode(int key)
    {
        if (!root)
        {
            root = new TreeNode(true);
            root->keys.push_back(key);
            return;
        }
        if (root->keys.size() == 3)
        {
            TreeNode *s = new TreeNode(false);
            s->children.push_back(root);
            splitChild(s, 0);
            int i = 0;
            if (s->keys[0] < key)
                i++;
            insertNonFull(s->children[i], key);
            root = s;
        }
        else
        {
            insertNonFull(root, key);
        }
    }

    void deleteNode(int key)
    {
        if (!root)
            return;
        remove(root, key);
        if (root->keys.empty())
        {
            TreeNode *oldRoot = root;
            if (root->isLeaf)
            {
                delete root;
                root = nullptr;
            }
            else
            {
                root = root->children[0];
                delete oldRoot;
            }
        }
    }

    void find(int key)
    {
        TreeNode *res = findNodeHelper(root, key);
        if (res)
            cout << "Found\n";
        else
            cout << "Not Found\n";
    }

    void levelOrder()
    {
        if (!root)
            return;
        queue<TreeNode *> q;
        q.push(root);
        while (!q.empty())
        {
            int size = q.size();
            while (size--)
            {
                TreeNode *cur = q.front();
                q.pop();
                for (int k : cur->keys)
                    cout << k << " ";
                cout << "| ";
                if (!cur->isLeaf)
                    for (auto c : cur->children)
                        q.push(c);
            }
            cout << "\n";
        }
    }

    void inorder()
    {
        inorderPrint(root);
        cout << "\n";
    }
};

int main()
{
    Tree t;
    string cmd;
    while (cin >> cmd)
    {
        if (cmd == "INSERT")
        {
            int x;
            if (!(cin >> x))
                break;
            t.insertNode(x);
        }
        else if (cmd == "FIND")
        {
            int x;
            if (!(cin >> x))
                break;
            t.find(x);
        }
        else if (cmd == "DELETE")
        {
            int x;
            if (!(cin >> x))
                break;
            t.deleteNode(x);
        }
        else if (cmd == "PRINT")
        {
            string sub;
            if (!(cin >> sub))
                break;
            if (sub == "LEVEL")
                t.levelOrder();
            else if (sub == "IN")
                t.inorder();
        }
        else if (cmd == "PRINT_LEVEL")
        {
            t.levelOrder();
        }
        else if (cmd == "PRINT_IN")
        {
            t.inorder();
        }
        else
        {
            string rest;
            getline(cin, rest);
        }
    }
    return 0;
}