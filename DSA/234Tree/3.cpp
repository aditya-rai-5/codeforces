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

public:
    TreeNode *buildBalanced(const vector<int> &arr, int start, int end, int maxKeys = 3)
    {
        vector<TreeNode *> currentLevel;
        for (int i = start; i <= end; i += maxKeys)
        {
            TreeNode *leaf = new TreeNode(true);
            for (int j = i; j < i + maxKeys && j <= end; ++j)
                leaf->keys.push_back(arr[j]);
            currentLevel.push_back(leaf);
        }

        while (currentLevel.size() > 1)
        {
            vector<TreeNode *> nextLevel;
            for (size_t i = 0; i < currentLevel.size(); i += 4)
            {
                TreeNode *parent = new TreeNode(false);
                size_t endGroup = min(i + 4, currentLevel.size());
                for (size_t j = i; j < endGroup; ++j)
                    parent->children.push_back(currentLevel[j]);
                for (size_t j = i + 1; j < endGroup; ++j)
                    parent->keys.push_back(currentLevel[j]->keys.front());
                nextLevel.push_back(parent);
            }
            currentLevel = move(nextLevel);
        }
        return currentLevel.front();
    }

    void bulkLoad(vector<int> sortedKeys)
    {
        if (sortedKeys.empty())
            return;

        sortedKeys.erase(unique(sortedKeys.begin(), sortedKeys.end()), sortedKeys.end());

        root = buildBalanced(sortedKeys, 0, (int)sortedKeys.size() - 1);
    }
};