#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include "evaluate-tree.h"

using namespace std;

int main(int argc, char** argv) {
    if (argc > 1) {
        if (freopen(argv[1], "r", stdin) == nullptr) // cin redirects to file argv[1]
        {
            std::cerr << "Error: Could not open input file " << argv[1] << std::endl;
            return 1;
        }
    }
	vector<string> nodes;
	string line;

	while (getline(cin, line)) 
	{
		if (!line.empty())
		{
			nodes.push_back(line);
		}
	}

	bool isValid = true;
	
	Node* root = buildTree(nodes, isValid);

	if (!root || !isValid) 
	{
		cout << "Invalid Expression" << endl;
		return 0;
	}

	double result = evaluate(root, isValid);

	if (!isValid)
	{
		cout << "Invalid Expression" << endl;
	}
	else
	{
		cout << fixed << setprecision(4) << result << endl;
	}

	freeTree(root);
	return 0;
}

