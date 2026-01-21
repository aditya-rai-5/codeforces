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

int check(Node* root) {
    if (root == nullptr) return 0;

    int lh = check(root->left);
    if (lh == -1) return -1;

    int rh = check(root->right);
    if (rh == -1) return -1;

    if (abs(lh - rh) > 1) return -1;

    return 1 + max(lh, rh);
}

bool isBalanced(Node* root) {
    return check(root) != -1;
}

/*
Time: O(n)
Space: O(h), where h = tree height
*/