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

bool isLeaf(Node* node) {
    return node->left == nullptr && node->right == nullptr;
}

void addLeftBoundary(Node* root, vector<int>& ans) {
    Node* cur = root->left;
    while (cur) {
        if (!isLeaf(cur)) ans.push_back(cur->data);
        if (cur->left) cur = cur->left;
        else cur = cur->right;
    }
}

void addLeaves(Node* root, vector<int>& ans) {
    if (isLeaf(root)) {
        ans.push_back(root->data);
        return;
    }
    if (root->left) addLeaves(root->left, ans);
    if (root->right) addLeaves(root->right, ans);
}

void addRightBoundary(Node* root, vector<int>& ans) {
    Node* cur = root->right;
    vector<int> temp;

    while (cur) {
        if (!isLeaf(cur)) temp.push_back(cur->data);
        if (cur->right) cur = cur->right;
        else cur = cur->left;
    }

    for (int i = temp.size() - 1; i >= 0; i--)
        ans.push_back(temp[i]);
}

vector<int> boundaryTraversal(Node* root) {
    vector<int> ans;
    if (root == nullptr) return ans;

    if (!isLeaf(root)) ans.push_back(root->data);

    addLeftBoundary(root, ans);
    addLeaves(root, ans);
    addRightBoundary(root, ans);

    return ans;
}
