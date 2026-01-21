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

int diameterUtil(Node* root, int &diam) {
    if (root == nullptr) return 0;

    int lh = diameterUtil(root->left, diam);
    int rh = diameterUtil(root->right, diam);

    diam = max(diam, lh + rh);

    return 1 + max(lh, rh);
}

int diameter(Node* root) {
    int diam = 0;
    diameterUtil(root, diam);
    return diam;
}
