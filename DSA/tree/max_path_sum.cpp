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

int maxPathDown(Node* root, int &maxSum) {
    if (root == nullptr) return 0;

    int leftGain = max(0, maxPathDown(root->left, maxSum));
    int rightGain = max(0, maxPathDown(root->right, maxSum));

    int throughRoot = root->data + leftGain + rightGain;
    maxSum = max(maxSum, throughRoot);

    return root->data + max(leftGain, rightGain);
}

int maxPathSum(Node* root) {
    int maxSum = INT_MIN;
    maxPathDown(root, maxSum);
    return maxSum;
}
