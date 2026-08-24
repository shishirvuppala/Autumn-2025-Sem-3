#include "treap.h"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // For std::max
#include <cmath>     // For std::pow
#include <sstream>   // For std::stringstream

using namespace std;
void displayIndented(Node* node, const std::string& prefix, bool isLeft) {
    if (node == nullptr) {
        return;
    }
    std::cout << prefix;
    std::cout << (isLeft ? "├──" : "└──");

    std::stringstream ss;
    ss << (isLeft ? "L" : "R");
    ss << "(" << node->x << "," << node->y << ")";
    std::cout << ss.str() << std::endl;

    std::string childPrefix = prefix + (isLeft ? "│   " : "    ");
    
    displayIndented(node->left, childPrefix, true);
    displayIndented(node->right, childPrefix, false);
}

// The main wrapper function
void Treap::display() const{
    std::cout << "Treap Display:" << std::endl;

    if (root == nullptr) {
        std::cout << "Tree is empty." << std::endl;
    } else {
        // Print the root node first, as it has no prefix
        std::cout << "(" << root->x << "," << root->y << ")" << std::endl;
        // Start the recursion for its children
        displayIndented(root->left, "", true);
        displayIndented(root->right, "", false);
    }
}
void in_order (Node *n, bool &is, vector<int> &inorder){
    if(n==nullptr) return;
    if(n->left)
        is &= (n->y >= n->left->y);
    if(n->right)
        is &= (n->y >= n->right->y);
    in_order(n->left,is,inorder);
    inorder.push_back(n->x);
    in_order(n->right,is,inorder);
}

bool Treap::is_treap() const {
	bool is = true;
	vector<int> inorder;
	in_order(root, is, inorder);
	is &= is_sorted(inorder.begin(), inorder.end());
	return is;
}