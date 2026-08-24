#include "treap.h"

void  Treap::split (Node* root, int val, Node* &left, Node* &right){
	/*
		Split the treap (rooted at root) where left nodes 
		have x <= val, right nodes have x > val.
	*/
	// TODO (Task a)
}

void  Treap::merge (Node* &result, Node* left, Node* right){
	/*
		Merge two treaps (rooted at left, right resp.)
		all the key of left treap are <= keys from right treap
		return the root of the final treap in result.
	*/
	// TODO (Task a)
}

void  Treap::insert (Node* &root, Node* node){
	/*
		Insert a node (which has x, y values) in the treap rooted
		at root. Modify the argument root to be the root of the new treap
	*/
	// TODO (Task a)
}

Node* Treap::search (Node* root, int val){
	/*
		Search for the key 'val' in the treap rooted at
		root and return a pointer to this node.
	*/
	// TODO (Task a)
}

bool Treap::erase (Node* &root, int val){
	/*
		Erase the element with key = val from the treap rooted
		at root. Return true if succeded, else false.
	*/
	// TODO (Task a)
}

Node* Treap::unite (Node* left, Node* right){
	/*
		Merge two treap that are not order w.r.t each other.
		I.e. unlike 'merge' where left keys <= right keys,
		There is no order between left and right.
	*/
	// TODO (Task b)
}

void Treap::build_sorted (vector<Node *> sorted_nodes){
/*
	Should build a *new* treap with n nodes where the keys 
	are x[i] and the priorities are y[i]. The root should be the Treap::root.

	x[i] given are sorted in increasing order

	The current implementation is O(n log n), can you do it in O(n)?

	Hint: For each element the closest elements to the left and to the right which have a higher priority than this element. Among these two elements, the one with the smaller priority must be the parent of the current element.
*/

	// root = nullptr;
	// for(auto node : sorted_nodes){
	// 	insert (root, node);
	// }

	// TODO (Task c)
}