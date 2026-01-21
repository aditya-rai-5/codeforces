#include <bits/stdc++.h>
using namespace std;

struct TreeNode
{
    vector<int> keys;
    vector<int> vals;
    vector<TreeNode *> children;
    bool isLeaf;
    TreeNode(bool leaf) : isLeaf(leaf) {}
};

class Tree
{
private:
    TreeNode *root = nullptr;

    void splitChild(TreeNode *parent, int idx)
    {
        TreeNode *fullChild = parent->children[idx];
        TreeNode *newChild = new TreeNode(fullChild->isLeaf);

        parent->keys.insert(parent->keys.begin() + idx, fullChild->keys[1]);
        parent->children.insert(parent->children.begin() + idx + 1, newChild);

        newChild->keys.push_back(fullChild->keys[2]);
        fullChild->keys.resize(1);

        if (fullChild->isLeaf)
        {
            newChild->vals.push_back(fullChild->vals[2]);
            fullChild->vals.resize(1);
        }
        else
        {
            newChild->children.push_back(fullChild->children[2]);
            newChild->children.push_back(fullChild->children[3]);
            fullChild->children.resize(2);
        }
    }

    void insertNonFull(TreeNode *node, int key, int val)
    {
        int i = node->keys.size() - 1;
        if (node->isLeaf)
        {
            node->keys.push_back(0);
            node->vals.push_back(0);
            while (i >= 0 && node->keys[i] > key)
            {
                node->keys[i + 1] = node->keys[i];
                node->vals[i + 1] = node->vals[i];
                i--;
            }
            node->keys[i + 1] = key;
            node->vals[i + 1] = val;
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
            insertNonFull(node->children[i], key, val);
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

    void inorderRange(TreeNode *node, int L, int R, bool &found)
    {
        if (!node)
            return;
        if (node->isLeaf)
        {
            for (size_t i = 0; i < node->keys.size(); ++i)
            {
                if (node->keys[i] >= L && node->keys[i] <= R)
                {
                    cout << node->keys[i] << ":" << node->vals[i] << "\n";
                    found = true;
                }
            }
        }
        else
        {
            size_t n = node->keys.size();
            for (size_t i = 0; i < n; ++i)
            {
                if (i < node->children.size())
                    inorderRange(node->children[i], L, R, found);
                if (node->keys[i] >= L && node->keys[i] <= R)
                    cout << node->keys[i] << ":?" << "\n";
            }
            if (node->children.size() > n)
                inorderRange(node->children[n], L, R, found);
        }
    }

    void removeFromLeaf(TreeNode *node, int idx)
    {
        node->keys.erase(node->keys.begin() + idx);
        node->vals.erase(node->vals.begin() + idx);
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
        if (child->isLeaf)
            child->vals.insert(child->vals.begin(), sibling->vals.back());
        node->keys[idx - 1] = sibling->keys.back();
        sibling->keys.pop_back();
        if (sibling->isLeaf)
            sibling->vals.pop_back();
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
        if (child->isLeaf)
            child->vals.push_back(sibling->vals.front());
        node->keys[idx] = sibling->keys.front();
        sibling->keys.erase(sibling->keys.begin());
        if (sibling->isLeaf)
            sibling->vals.erase(sibling->vals.begin());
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
        if (child->isLeaf)
            for (int v : sibling->vals)
                child->vals.push_back(v);
        if (!child->isLeaf)
            for (TreeNode *c : sibling->children)
                child->children.push_back(c);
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
    void put(int key, int val)
    {
        TreeNode *exist = findNodeHelper(root, key);
        if (exist)
        {
            for (size_t i = 0; i < exist->keys.size(); ++i)
                if (exist->keys[i] == key)
                    exist->vals[i] = val;
            return;
        }
        if (!root)
        {
            root = new TreeNode(true);
            root->keys.push_back(key);
            root->vals.push_back(val);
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
            insertNonFull(s->children[i], key, val);
            root = s;
        }
        else
        {
            insertNonFull(root, key, val);
        }
    }

    void get(int key)
    {
        TreeNode *node = root;
        while (node)
        {
            int i = 0;
            while (i < node->keys.size() && key > node->keys[i])
                i++;
            if (i < node->keys.size() && node->keys[i] == key)
            {
                if (node->isLeaf)
                {
                    cout << node->vals[i] << "\n";
                    return;
                }
            }
            if (node->isLeaf)
                break;
            node = node->children[i];
        }
        cout << "NOTFOUND\n";
    }

    void rangeQuery(int L, int R)
    {
        bool found = false;
        inorderRange(root, L, R, found);
        if (!found)
            cout << "EMPTY\n";
    }

    void batchDelete(const vector<int> &keys)
    {
        for (int k : keys)
            remove(root, k);
        if (root && root->keys.empty())
        {
            if (root->isLeaf)
                root = nullptr;
            else
                root = root->children[0];
        }
    }
};

int main()
{
    Tree t;
    string cmd;
    while (cin >> cmd)
    {
        if (cmd == "PUT")
        {
            int k, v;
            cin >> k >> v;
            t.put(k, v);
        }
        else if (cmd == "GET")
        {
            int k;
            cin >> k;
            t.get(k);
        }
        else if (cmd == "RANGE")
        {
            int L, R;
            cin >> L >> R;
            t.rangeQuery(L, R);
        }
        else if (cmd == "BATCH_DELETE")
        {
            int m;
            cin >> m;
            vector<int> ks(m);
            for (int i = 0; i < m; i++)
                cin >> ks[i];
            t.batchDelete(ks);
        }
    }
    return 0;
}
