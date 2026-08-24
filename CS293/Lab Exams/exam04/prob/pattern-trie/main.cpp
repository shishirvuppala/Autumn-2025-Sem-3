#include <iostream>
#include <string>
#include <vector>
#include "pattern-trie.h"

int main(int argc, char** argv) {
    if (argc > 1) {
        if (freopen(argv[1], "r", stdin) == nullptr) // cin redirects to file argv[1]
        {
            std::cerr << "Error: Could not open input file " << argv[1] << std::endl;
            return 1;
        }
    }
    	int n;
    	std::cin >> n;

    	Trie trie;

    	for (int i = 0; i < n; i++)
    	{
        	std::string pattern;
        	std::cin >> pattern;
        	trie.insert(pattern);
    	}

    	std::string s;
    	std::cin >> s;

    	std::vector<std::string> matches = trie.getPatternMatches(s);

    	for (const auto& m : matches)
    	{
        	std::cout << m << std::endl;
    	}

    	return 0;
}

