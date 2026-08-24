#ifndef PATTERN_TRIE_H
#define PATTERN_TRIE_H

#include <string>
#include <vector>

#define ALPHABET_SIZE (26)
#define CHAR_TO_INDEX(c) ((int)c - (int)'a')

// Trie node definition
struct TrieNode
{
    	TrieNode* children[ALPHABET_SIZE] = {nullptr};
    	int length = 0;  // length of pattern if this node marks end of a pattern
};

class Trie
{
	private:
		TrieNode* root;
	
	public:
    		Trie();

    		void insert(const std::string& key);

    		std::vector<std::string> getPatternMatches(const std::string& s);
};

#endif

