# TRIE

In this part of the lab, you will be implementing the prefix trie as discussed in class. We will also be using trie to implement an autocomplete feature.

Auto-complete is used to complete the prefix of a word into a complete word. For instance, suppose our prefix is `ca'. One possible autocomplete is `cat'. There can be multiple possible auto-completions possible, in which case, you must print all of them. For instance, auto-complete for a null string is the entire dictionary. In this part of the lab, you will insert some words into a trie, which will be our set of possible words and will implement auto-complete on it.

Note that we will be using ONLY LOWERCASE characters in this part of the lab.

Your goal is to implement all the functions in trie.cpp. 
Do NOT modify the header file (trie.h)

Begin by completing the insert, search, isLastNode and getNode functions. These will form a basic implementation of a Trie. Next, implement the auto-completion functions.


# Input & Output

Input and Output will be handled by main.cpp. You can read the main.cpp to see how it calls the functions in the trie.cpp

Input Format:
First line: mode (contains 0 for implementation test or 1 for auto-complete test)
Second line: contains integer n
Next n lines: word to be inserted

Line n+3 : contains integer m
next m lines: word/prefix for query


Output Format:

If mode == 0:
line will have either "word-Yes" or "word-No" if word is in the trie or not respectively.

If mode == 1:
for a prefix, if the prefix is present it should print all possible words in dictionary order.
otherwise it will print "No word found with this prefix".

Check the tests folder for examples.

# Files to Modify (DO NOT CHANGE ANYTHING ELSE!!!!)
1. trie.cpp

