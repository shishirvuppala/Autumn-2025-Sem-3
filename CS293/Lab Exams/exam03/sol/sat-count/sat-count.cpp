#include "sat-count.h"
#include <iostream>

using namespace std;

//---------------------
// Graph over variables
// --------------------
// set<string> vars;
map<string,set<string>> var_edges;
set<OBDD*> visited;

//---------------------------
// toposort of over variables
// --------------------------
set<string> visited_vars;
vector<string> sorted;
map<string, int> order;


map<OBDD*,long long> count;
void sat_count_helper( OBDD* n  ) {

  if( count.contains(n) ) return;

  if( n->left == NULL ) {
    assert( n->right == NULL );
    if( n->id == 0  ) count[n] = 1;
    if( n->id == -1 ) count[n] = 0;
    return;
  }

  sat_count_helper( n->left );
  sat_count_helper( n->right);

  long long left_count  = count[n->left];
  long long right_count = count[n->right];
  long long left_gap  = order[n->variable] - order[n->left->variable];
  long long right_gap = order[n->variable] - order[n->right->variable];

  long long full_count = (left_count << (left_gap-1)) + (right_count << (right_gap-1));

  count[n] = full_count;
}


void order_graph( OBDD* n ) {

  if (!n) return;
  // Check if a node is visted again
  if( visited.contains(n) ) return;
  visited.insert(n);
  // vars.insert(n->variable);
  if( n->left == NULL ) {
    return;
  }
  var_edges[ n->variable ].insert( n->left->variable );
  var_edges[ n->variable ].insert( n->right->variable );

  order_graph( n->left );
  order_graph( n->right);

}

void order_vars( string v ) {

  if( visited_vars.contains(v) ) return;

  for( auto w : var_edges[v]) {
    order_vars(w);
  }

  visited_vars.insert(v);
  sorted.push_back(v);
}

long long sat_count(OBDD* root) {
  assert(root);
    // printDOT(root); // You may call this function to dump the OBDD in tree.dot

  // ---------------------------
  // Create graph over variables
  // ---------------------------
  visited.clear();
  var_edges.clear();
  order_graph( root );

  // ---------------------------
  // Topological sort
  // ---------------------------
  visited_vars.clear();
  sorted.clear();
  order.clear();
  order_vars(root->variable);
  for( unsigned i = 1; i < sorted.size(); i++ ){
    order[sorted[i]] = i;
  }
  order["T"] = 1;
  order["F"] = 1;
  
  // -------------------------
  // Count number of variables
  // -------------------------
  count.clear();
  sat_count_helper(root);
  
  return count[root]; // Dummy output

  // for( auto vsp: var_edges) {
  //   auto v = vsp.first;
  //   auto vs = vsp.second;
  //   cout << v << ":";
  //   for(auto w : vs ) cout << w << " ";
  //   cout << "\n";
  // }
  // for( auto v: sorted) cout << v << " ";


  // for( auto vsp: order) {
  //   auto v = vsp.first;
  //   auto vs = vsp.second;
  //   cout << v << ":" << vs << " ";
  //   cout << "\n";
  // }

}


