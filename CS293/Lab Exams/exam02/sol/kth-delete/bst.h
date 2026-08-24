#ifndef BST_H
#define BST_H

#include <vector>
#include <string>

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

// BST creation
Node* insert(Node* root, int val); //defined in bst.cpp
Node* createBST(const std::vector<int>& nums); //defined in bst.cpp
void inorder(Node* root); //defined in bst.cpp

//implement this one and others in kth-delete.cpp
void findAndDeleteKth(Node*& root, int kSmall, int kLarge);

#endif
