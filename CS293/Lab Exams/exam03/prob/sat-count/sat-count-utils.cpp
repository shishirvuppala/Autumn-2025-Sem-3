// DO NOT MODIFY THIS FILE

#include "sat-count.h"
#include <iostream>
#include <set>
#include <fstream>

using namespace std;


void emitDOT(OBDD* u, ostream& out, set<int>& visited) {
    if (!u) return;
    // Check if a node is visted again
    if( visited.contains(u->id) ) return;
    visited.insert(u->id);

    out << "  \"n" << u->id << "\" [label=\"n" << u->id << ": " << u->variable << "\"];\n";
    emitDOT(u->left, out, visited);
    emitDOT(u->right, out, visited);
    if (u->left) out << "  \"n" << u->id << "\" -> \"n" << u->left->id << "\" [label=\"False\"];\n";
    if (u->right) out << "  \"n" << u->id << "\" -> \"n" << u->right->id << "\" [label=\"True\"];\n";
}

void printDOT(OBDD* root) {
  ofstream ofile("tree.dot");

  ostream& out = ofile;
  out << "digraph G {\n  node [shape=circle];\n";
  // unordered_map<OBDD*, int> id; int nxt = 0;
  set<int> visited;
  emitDOT(root, out, visited);
  out << "}\n";

  ofile.close();
}
