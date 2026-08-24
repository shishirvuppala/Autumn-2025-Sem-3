# Evaluate Tree

## Objective

In this problem, we will evaluate an arithmetic expression using a tree.

## Tasks
- Implement the function evaluate() in evaluatetree.cpp to get the value of the expression.

- Handle cases where the expression is invalid (divide by zero, or there are no numbers for an operator). Look at the examples below.

- Apart from these, implement the other functions found in the TO-DO section of evaluatetree.cpp

**NOTE:** You can define your own helper functions.


## Input & Output

The main.cpp handles all input and output operations. You can view the file to see how it calls various functions.

Input Format:
n lines

A line can contain one of the following: an operator/ a number/or null.

Possible operator: +, - , *, /
Possible Numbers: 0, 1, 2, 3, 4, 5, 6, 7, 8, 9
null to indicate no node at that position


Output:
A number 'v' or the sentence Invalid Expression

v - Value of the expression if it is valid

Example - 1: 
Input:
*
+
5
3
2

Output: 
25

The tree for the above example is
            
                *
            /       \        
           +         5
        /     \
      3         2


You need to compute values from the bottom of the tree. First we perform the addition between 3 and 2 which will give us 5. This will then be sent to be multiplied by the other 5 to get 25.

So expression is evaluated as: (3+2) * 5 = 25


Example - 2: 
Input:
/
1
0

Output: 
Invalid Expression 

This is invalid due to the divide by zero error.


Example - 3: 
Input:
+
+
3
1


Output: 
Invalid Expression

The tree for the above example is
            
                +
              /   \        
            +       3
          /
         1

This is invalid because there is only one number for the "+" in the second level. But we need two numbers. An expression is only valid if every operator contains two children (other operators or numbers).



Example - 4: 
Input:
*
5
+
null
null
3
2

Output: 
25

The tree for the above example is
                            *
                        /       \
                    5              +
                  /    \         /    \
                Null  Null    3        2


We can see that this is the same as the one in Example -1, but the left and right children of "*" (root) are swapped. This contains null to indicate that there are no children for node "5". In example 1, we did not add null to node 5, as they will be at the end of the tree, and we can safely discard them.

**NOTE:** We do this because the input is the level-order representation of the tree, which means for a node on line "i", its children will be on the line "2i + 1" and "2i + 2" (line numbers start from 0). If null is not present, then because node "5" is in line 1, its children will be in lines 3 and 4 of the input. Thus, node "3" and node "2" will be treated as children of node 5. To avoid this, we add extra nulls to put every node in the correct line. Nulls at the end can be ignored.

**NOTE:** Except for the two invalid cases (divide by zero error, or children missing for an operator) mentioned, there will be no other invalid types.

## Files to Edit (DO NOT MODIFY ANYTHING ELSE !!!!!)
1. evaluatetree.cpp (ONLY IN TO-DO Section)
