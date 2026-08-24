Read Readme Carefully

# Deleting k-th Smallest and k-th Largest Nodes in a BST

Problem Statement:
Given a Binary Search Tree (BST) storing unique keys
(assuming -1 won't be a key in any input case), your task is to:

Identify the k-th smallest node.
Identify the k-th largest node.
Delete both nodes from the BST.

Example:
Original BST
Consider the BST with elements:
6 8 10 12 15 17 19 20 25
The tree structure is:

```
        15
       /  \
     10    20
    /  \   /  \
   8   12 17   25
  /         \
 6           19
```

Step 1: Find Nodes
kSmall = 2, kLarge = 4
2nd smallest = 8
5th largest = 17 
kSmall and kLarge is the first line of the input

Step 2: Delete Nodes

After deleting the nodes with key 8 and 17, the BST becomes:

```
        15
       /   \
     10     20
    /  \   /  \
   6   12 19  25
```

Inorder Traversal After Deletion (You do not need to print inorder traversal, main.cpp already calls it)
6 10 12 15 19 20 25

You may assume all keys are distinct!

# Implement below functions in kth-delete.cpp

```
-findAndDeleteKth
-findKthSmallest (acts as helper to findAndDeleteKth)
-findKthLargest (acts as helper to findAndDeleteKth)
-deleteNode (Should be called in findAndDeleteKth)
```

Handle edge cases:
Empty BST (test case 2)
BST with 1 node (test case 4)

In case both kSmall and kLarge is out of bounds then no need to delete anything and BST 
will remain as it is but if one of them is valid then delete the corresponding node.


# Interactive mode

For interactive testing, you can read tree using interactive commands.
To create the tree, create file e.g. tree.txt and use the following commands:

```
$make interactive
>>> LOAD tree.txt
>>> DUMP
Dumped the tree in tree.dot
>>> DELETE 1 1
Dumped the tree in tree.dot
```

tree.txt contains the sequence of numbers that are inserted using our tool.

To view the trees, please use the following command.
```
$xdot tree.dot
```
