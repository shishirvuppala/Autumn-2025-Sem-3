# Problem count SAT

Let us suppose a Boolean formula is given to you in the form of an Ordered Binary Decision Diagram (OBDD). An OBDD is a directed acyclic graph that represents a Boolean function. Each non-terminal node in the OBDD is labeled with a Boolean variable and has two outgoing edges: one for the case when the variable is true and another for when it is false. The terminal nodes represent the Boolean constants true and false. There is only one root node from which all paths originate. All variables appear in the same order on every path from the root to a terminal node. A variable appears at most once on any path from the root to a terminal node.

The problem Count SAT is to compute the number of satisfying assignments for the Boolean formula represented by the OBDD. A satisfying assignment is an assignment of truth values to the variables such that the formula evaluates to true.

Example: Consider the following OBDD:

```
        [x1]
         | \
         | [x2]
         |/    \
         T      F
```

In the diagram above, the right edge from node x1 represents the case when x1 is true, leading to node x2. The left edge from node x1 represents the case when x1 is false, leading directly to the terminal node T (true). From node x2, the left edge leads to terminal node T when x2 is false, and the right edge leads to terminal node F (false) when x2 is true.

The number of satisfying assignments for this OBDD is 3, corresponding to the assignments (x1 = false, x2 = false), (x1 = false, x2 = true), and (x1 = true, x2 = false).

# Your task

In sat-count.cpp, implement the following function that takes an OBDD as input and returns the number of satisfying assignments for the Boolean formula it represents.

```
long long sat_count(OBDD* obdd);
```


# Input format
OBDD will be provided in the form of the following text format:
- The first line contains an integer N, the number of internal nodes in the OBDD.

- The next N lines each describe an internal node. Each line includes:

 -- A positive integer id, the unique identifier of the node.

 -- A string var, the variable label of the node (for non-terminal nodes).

 -- Two integers, low and high, representing the IDs of the low (false) and high (true) child nodes.
For terminal nodes "T" and "F", these values will be 0 and -1, respectively.

The nodes will occur in reverse topological order, i.e., a node will always appear after its children in the input. The root will always be the last node described.

All variable labels will be alphanumeric strings without spaces and occur somewhere in the OBDD.

You may assume that the input OBDD is valid and well-formed and that at least one internal node exists.

We have provided BDD visualisation function.

```
printDOT(root);
```

This function dumps the OBBD in tree.dot, which you can see using xdot tool.

```
$xdot tree.dot
```


# Output format

An integer representing the number of satisfying assignments for the Boolean formula represented by the OBDD.

# Example input

For the above OBDD, the input would be:

```
2
2 x2 0 -1
1 x1 0 2
```


Output:
```
3
```


