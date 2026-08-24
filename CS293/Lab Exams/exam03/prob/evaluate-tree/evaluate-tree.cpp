#include "evaluate-tree.h"

using namespace std;


/* ####################### TO-DO BEGINS ####################### */


//Constructor of the Node
Node::Node(const string& val)
{
}


//Takes a vector of nodes in level order and builds the tree
//Returns the root of the tree
//Incase of invalid tree (missing children for an operator node), set isValid as false and return a nullptr
Node* buildTree(const vector<string>& nodes, bool &isValid) 
{
	return nullptr; // dummy return
}


//Traverses through the tree and evaluates the expression
//Returns the calculated value
//Incase the expression is invalid (divide by zero error), set isValid as false and return any number
double evaluate(Node* root, bool &isValid) 
{
  return 0.0; //dummy return
}

/* ######################## TO-DO ENDS ######################## */




void freeTree(Node* root) 
{
	if (!root)
	{
		return;
	}
	
	freeTree(root->left);
	freeTree(root->right);
	
	delete root;
}
