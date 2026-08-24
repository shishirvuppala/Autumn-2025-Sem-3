# Problem: reverse-linked-list until a value x is found

We have implemented reversal of `Linked List` in the lab sessions. This time your task is to implement a variation of it. Your goal is to implement `reverse_until()` method in `reverse_until.cpp` such that it reverses the linked list from the head node, up to and including the node that contains `x`, while leaving the rest of the list unchanged.  Both `head` and `tail` should pointers remain correct.


# Example:

If we have a linked list as : 1-2-3-4-5-6-7-8-9-10 and x = 6,
then the answer will be : 6-5-4-3-2-1-7-8-9-10

If we have a linked list as : 1-2-3-4-5-6-7-8-9-10 and x = 10,
then the answer will be : 10-9-8-7-6-5-4-3-2-1

If we have a linked list as : 1-2-3-4-5-6-7-8-9-10 and x = 1,
then the answer will be :  1-2-3-4-5-6-7-8-9-10

If we have a linked list as : 1-2-3-4-5-6-7-8-9-10 and x = 45,
then the answer will be :  1-2-3-4-5-6-7-8-9-10

X will be unique. If X is not present in the list, return the list as it is.

# Your Task
In **reverse_until.cpp**:
- Complete the body of `LinkedList::reverse_until(int x)` so that it reverses a part of the list specified by 'x' in O(n) time and O(1) extra space.

# Input/Output

The input and output are handled by the `main.cpp` (do not edit). 

It takes input as following:
First Line: x (the value that specifies which part of the list to be reversed)
Second Line: n (length of the linked list)
Next n lines: v (a number that will be saved in the list)


Output:
A line of numbers separated by space

Example Input:
2
3
1
2
3

Expected Output:
2 1 3


# Files to Edit [Do not edit any other files]

- **reverse_until.cpp**  
  Locate the `// TODO: Implement the linked list reverse_until function` marker and fill in the `reverse_until()` method there.
  
  You cannot allocate any memory on heap in reverse_until.cpp.

_All other files (`main.cpp`, `list-node.h`, `linked-list.cpp`, `linked-list.h`, etc.) are provided and should remain unchanged._  
