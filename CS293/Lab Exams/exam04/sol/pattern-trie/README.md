# TRIE

In this question, you will be using a trie to find/match patterns in a string.

You are given a text string s, and some pattern strings patterns[]. You must repeatedly find the longest pattern that matches a substring of s starting from the current position. Once you find a match, you move the starting index to the end (or next index after) that match and repeat. If you do not find any match skip that position. Finally print the patterns in matching order.

**Note:** We will be using ONLY LOWERCASE letters in this problem. The string s can contain lowercase letters (a-z) and numbers (0-9). The patterns however will only contain lowercase letters.


# Your Task

Your goal is to implement all the functions in pattern-trie.cpp.

Begin by completing the Trie constructor and the insert function. These will form a basic implementation of a Trie. Next, implement the countPatternMatches. 

You are free to complete them in any order, this is just a recommended order.

**Note:** Do not forget to handle cases where the trie is empty, string s is empty or both are empty.

**Note:** Your are free to add any helper functions you want.

**Note:** Take a look at #define CHAR_TO_INDEX(c) ((int)c - (int)'a') in pattern-trie.h. This is used to get the corresponding index of a letter. For example CHAR_TO_INDEX('a') gives 0. CHAR_TO_INDEX('n') gives 13. You can use this if you want.


# Input & Output

Input and Output will be handled by main.cpp. You can read the main.cpp to see how it calls the functions in the pattern-trie.cpp

Input Format:
First line: n (number of patterns to be inserted into trie)

Next n lines: one pattern each

Line n+2 : the string s


Output Format:
each line will contain one pattern that is matched

Order of the output should follow the order of matching


Example-1:
Input:
4
abc
ab
de
c
abcdeabc

Output:
abc
de
abc


In the above example as we start to look for patterns we can see that we matched abc first not ab. This is because as per our problem statement each time, we are looking for the longest match. So even if ab can be matched we go for the much longer abc.

- First we will match abc. Then we look for patterns in deabc
- Then we will match de. The we look for patterns in abc
- Finally we match abc again.

So order of matching will be: abc, de, abc


Example-2:
Input:
4
abc
ab
d
c
abcdeabc

Output:
abc
d
abc


- First we will match abc. Then we look for patterns in deabc
- Then we will match d. The we look for patterns in eabc
- We skip e as it is not part of any pattern. So we search now in abc
- Finally we match abc again.

So order of matching will be: abc, d, abc


Example-3:
Input:
4
abc
de
ab
c
1a2bc123de56abc

Output:
c
de
abc

- First we see a number '1'. We can skip it as patterns will only have letters in them. So we now search in a2bc123de56abc
- we can see that 'a' is part of patterns 'abc' and 'ab'. But since the next character is '2' and 'a2' is not part of any pattern we need to stop our search and start again. So we now search in 2bc123de56abc
- we skip '2' and start from 'b'. 'b' is not a valid pattern (we have 'ab' and 'abc', but no pattern starts with 'b') so we skip 'b'. So we now search in c123de56abc
- we match c
- we skip the characters 123
- we match de
- we skip 56
- Finally we match abc

So order of matching will be: c, de, abc

# Files to Modify (DO NOT CHANGE ANYTHING ELSE!!!!)
1. pattern-trie.cpp

