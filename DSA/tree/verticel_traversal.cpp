#include<bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};

vector<vector<int>> verticalOrder(Node* root) {
    vector<vector<int>> ans;
    if (root == nullptr) return ans;

    map<int, map<int, multiset<int>>> nodes;

    queue<pair<Node*, pair<int,int>>> q;
    q.push({root, {0,0}});

    while (!q.empty()) {
        auto it = q.front();
        q.pop();
        Node* node = it.first;
        int hd = it.second.first;
        int lvl = it.second.second;

        nodes[hd][lvl].insert(node->data);

        if (node->left)
            q.push({node->left, {hd - 1, lvl + 1}});
        if (node->right)
            q.push({node->right, {hd + 1, lvl + 1}});
    }

    for (auto &p : nodes) {
        vector<int> col;
        for (auto &q : p.second) {
            col.insert(col.end(), q.second.begin(), q.second.end());
        }
        ans.push_back(col);
    }

    return ans;
}

/*
Time Complexity: O(n log n)
*/