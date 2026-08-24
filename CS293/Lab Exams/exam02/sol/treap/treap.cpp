#include "treap.h"

void  Treap::split (Node* root, int val, Node* &left, Node* &right){
	/*
		Split the treap (rooted at root) where left nodes 
		have x <= val, right nodes have x > val.
	*/
	// Start you code
	if (!root)
		left = right = nullptr;
	else if (root->x <= val)
		split (root->right, val, root->right, right),  left = root;
	else
		split (root->left, val, left, root->left),  right = root;
}

void  Treap::merge (Node* &result, Node* left, Node* right){
	/*
		Merge two treaps (rooted at left, right resp.)
		all the key of left treap are <= keys from right treap
		return the root of the final treap in result.
	*/
	// Start you code

	if (!left || !right)
		result = left ? left : right;
	else if (left->y > right->y)
		merge (left->right, left->right, right),  result = left;
	else
		merge (right->left, left, right->left),  result = right;
}

void  Treap::insert (Node* &root, Node* node){
	/*
		Insert a node (which has x, y values) in the treap rooted
		at root. Modify the argument root to be the root of the new treap
	*/
	// Start you code
	if (!root)
		root = node;
	else if (node->y > root->y)
		split (root, node->x, node->left, node->right),  root = node;
	else
		insert (root->x <= node->x ? root->right : root->left, node);
}

Node* Treap::search (Node* root, int val){
	/*
		Search for the key 'val' in the treap rooted at
		root and return a pointer to this node.
	*/
	// Start you code
	if(!root) return nullptr;
	if(root->x == val) return root;
	if(root->x > val) return search(root->left, val);
	return search(root->right, val);
}

bool Treap::erase (Node* &root, int val){
	/*
		Erase the element with key = val from the treap rooted
		at root. Return true if succeded, else false.
	*/
	// Start you code
	if(!root) return false;
	if(root->x == val){
		Node* temp = root;
		merge(root, root->left, root->right);
		delete temp;
		return true;
	}
	else if(root->x > val)
		return erase(root->left, val);
	else 
		return erase(root->right, val);
}

Node* Treap::unite (Node* left, Node* right){
	/*
		Merge two treap that are not order w.r.t each other.
		I.e. unlike 'merge' where left keys <= right keys,
		There is no order between left and right.
	*/
	// Start you code
	if (!left || !right)  return left ? left : right;
	if (left->y < right->y){
		Node* tmp = left;
		left = right;
		right = tmp;
	}
	Node *lt, *rt;
	split (right, left->x, lt, rt);
	left->left = unite (left->left, lt);
	left->right = unite (left->right, rt);
	return left;
}

void connect(vector<Node *> sorted_nodes) {
    vector<Node*> st;
    for(auto it: sorted_nodes) {
        while(!st.empty() && st.back()->y < it->y) {
            st.pop_back();
        }
        if(!st.empty()) {
            if(!it->parent || it->parent->y > st.back()->y) {
                it->parent = st.back();
            }
        }
        st.push_back(it);
    }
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

    connect(sorted_nodes);
    reverse(sorted_nodes.begin(), sorted_nodes.end());
    connect(sorted_nodes);
    for(auto it : sorted_nodes) {
        if(it->parent) {
            if(it->parent->x < it->x) {
                it->parent->right = it;
            } else {
                it->parent->left = it;
            }
        }
    }
	auto highest = max_element(sorted_nodes.begin(), sorted_nodes.end(), [](Node* a, Node* b) {
		return a->y < b->y;
	});
	root = *highest;
}
