// DO NOT MODIFY ANYTHING IN THIS FILE

#include "common.h"

struct Node{
  int x, y;
  Node* left, *right, *parent;
  Node (int x, int y) : x(x), y(y), left(nullptr), right(nullptr), parent(nullptr) {}
};

struct Treap{
  Node* root = nullptr;

  // To be implemented by you in treap.cpp

  // Task a) Implement the following functions
  void split (Node* root, int val, Node* &left, Node* &right);
  void merge (Node* &result, Node* left, Node* right);
  void insert (Node* &root, Node* node);
  bool erase (Node* &root, int val);
  Node* search (Node* root, int val);

  // Task b) Implement unite 
  Node* unite (Node* t1, Node* t2);

  // Task c) Implement build_sorted
  void build_sorted (vector<Node *> sorted_nodes);

  // Implemented in utils.cpp - DO NOT MODIFY
  void display() const;
  bool is_treap() const;
};
