#include "pattern-trie.h"

Trie::Trie()
{
	root = new TrieNode();
}

void Trie::insert(const std::string& key)
{
    	TrieNode* node = root;

    	for (char c : key)
    	{
        	int index = CHAR_TO_INDEX(c);

        	if (node->children[index] == nullptr)
        	{
            		node->children[index] = new TrieNode();
        	}

        	node = node->children[index];
    	}

    	node->length = key.size(); // mark end of pattern with its length
}

// Match the longest pattern starting from index 'start'
int match(TrieNode* root, const std::string& s, int start, std::string& matchedPattern)
{
    	TrieNode* node = root;
    	int maxLen = 0;
    	std::string current = "", best = "";

    	for (int i = start; i < (int)s.size(); i++)
    	{
        	char c = s[i];
        	if (c < 'a' || c > 'z') 
        	{
        		break; // skip invalid chars
		}
        	
        	int idx = CHAR_TO_INDEX(c);

        	if (node->children[idx] == nullptr)
            	{
            		break;
		}
		
        	node = node->children[idx];
        	current.push_back(c);

        	if (node->length > 0)
        	{
            		best = current;
            		maxLen = node->length;
        	}
    	}

    	matchedPattern = best;
    	return maxLen;
}

std::vector<std::string> Trie::getPatternMatches(const std::string& s)
{
    	std::vector<std::string> matches;
    	int i = 0;
    	std::string matchStr;

    	while (i < (int)s.size())
    	{
        	int len = match(root, s, i, matchStr);

        	if (len > 0)
        	{
            		matches.push_back(matchStr);
            		i += len;
        	}
        	else
        	{
            		i++;
        	}
    	}

    	return matches;
}
