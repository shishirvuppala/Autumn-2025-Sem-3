#include "bst.h"

Node* deleteNode(Node* root, int key) {
    if (!root) return root;

    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    } else {
        if (!root->left) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            Node* temp = root->left;
            delete root;
            return temp;
        } else {
            Node* succ = root->right;
            while (succ->left) succ = succ->left;
            root->data = succ->data;
            root->right = deleteNode(root->right, succ->data);
        }
    }
    return root;
}


int findKthSmallest(Node* root, int& k) {
    if (!root) return -1;

    int left = findKthSmallest(root->left, k);
    if (k == 0) return left;

    k--;
    if (k == 0) return root->data;

    return findKthSmallest(root->right, k);
}

int findKthLargest(Node* root, int& k) {
    if (!root) return -1;

    int right = findKthLargest(root->right, k);
    if (k == 0) return right;

    k--;
    if (k == 0) return root->data;

    return findKthLargest(root->left, k);
}

void findAndDeleteKth(Node*& root, int kSmall, int kLarge) {
    int kthSmallestVal = -1;
    int kthLargestVal = -1;

    kthSmallestVal = findKthSmallest(root, kSmall);
    kthLargestVal  = findKthLargest(root, kLarge);

    if (kthSmallestVal != -1) root = deleteNode(root, kthSmallestVal);
    if (kthLargestVal != -1 && kthLargestVal != kthSmallestVal) root = deleteNode(root, kthLargestVal);
}
