#include "evaluate-tree.h"

using namespace std;

Node::Node(const string& val)
{
    value = val;
    left = nullptr;
    right = nullptr;
}

Node* buildTreeHelper(const vector<string>& nodes, int index, bool &isValid) 
{
	if (index >= (int)nodes.size() || nodes[index] == "null")
	{
		return nullptr;
	}

	Node* root = new Node(nodes[index]);
	
	root->left = buildTreeHelper(nodes, 2 * index + 1, isValid);
	root->right = buildTreeHelper(nodes, 2 * index + 2, isValid);

	// If current node is an operator, it must have both children
	string op = root->value;
	if ((op == "+" || op == "-" || op == "*" || op == "/") && (!root->left || !root->right))
	{
		isValid = false;
		delete root;
		return nullptr;
	}

	return root;
}

Node* buildTree(const vector<string>& nodes, bool &isValid) 
{
	isValid = true;

	if (nodes.empty() || nodes[0] == "null")
	{
		isValid = false;
		return nullptr;
	}
	
	return buildTreeHelper(nodes, 0, isValid);
}

double evaluate(Node* root, bool &isValid) 
{
	if (!root || !isValid)
	{
		return 0.0;
	}

	if (!root->left && !root->right)
	{
		return atof(root->value.c_str());
	}

	double leftVal = evaluate(root->left, isValid);
	double rightVal = evaluate(root->right, isValid);

	if (!isValid)
	{
		return 0.0;
	}

	string op = root->value;
	double result = 0.0;

	if (op == "+") 
	{
		result = leftVal + rightVal;
	}
	else if (op == "-") 
	{
		result = leftVal - rightVal;
	}
	else if (op == "*") 
	{
		result = leftVal * rightVal;
	}
	else if (op == "/") 
	{
		if (rightVal == 0.0) 
		{
			isValid = false;
			return 0.0;
		}
		result = leftVal / rightVal;
	}

	return result;
}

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
