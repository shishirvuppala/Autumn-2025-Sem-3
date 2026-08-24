#ifndef EVALUATETREE_H
#define EVALUATETREE_H

#include <string>
#include <vector>

struct Node 
{
	//Stores the operator or the number as a string
	std::string value;
	
	//Left Child
	Node* left;
	
	//Right Child
	Node* right;
	
	//Constrcutor
	Node(const std::string& val);
};


Node* buildTree(const std::vector<std::string>& nodes, bool &isValid);

double evaluate(Node* root, bool &isValid);

void freeTree(Node* root);

#endif
