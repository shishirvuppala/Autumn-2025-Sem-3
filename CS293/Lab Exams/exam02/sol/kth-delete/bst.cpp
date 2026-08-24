#include "bst.h"
#include <iostream>

Node* insert(Node* root, int val) {
    if (root == nullptr) {
        return new Node(val);
    }
    if (val < root->data) {
        root->left = insert(root->left, val);
    } else if (val > root->data) {
        root->right = insert(root->right, val);
    }
    return root;
}

Node* createBST(const std::vector<int>& nums) {
    Node* root = nullptr;
    for (int num : nums) {
        root = insert(root, num);
    }
    return root;
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    std::cout << root->data << " ";
    inorder(root->right);
}


