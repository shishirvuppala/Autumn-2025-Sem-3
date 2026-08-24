# Treap (Cartesian tree)

A treap is a data structure which combines binary tree and binary heap (hence the name: tree + heap $\Rightarrow$ Treap).

More specifically, treap is a data structure that stores pairs $(X, Y)$ in a binary tree in such a way that it is a binary search tree by $X$ and a binary heap by $Y$.
If some node of the tree contains values $(X_0, Y_0)$, all nodes in the left subtree have $X \leq X_0$, all nodes in the right subtree have $X_0 \leq X$, and all nodes in both left and right subtrees have $Y \lt Y_0$.

A treap is also often referred to as a "cartesian tree", as it is easy to embed it in a Cartesian plane:

<center>
<img src="https://upload.wikimedia.org/wikipedia/commons/e/e4/Treap.svg" width="350px" style="background-color: white; padding: 10px"/>
</center>

Treaps have been proposed by Raimund Siedel and Cecilia Aragon in 1989.

## Important Note

For this problem all the $X$ and $Y$ will be unique in the testcases.

## Advantages of such data organisation

In such implementation, $X$ values are the keys (and at same time the values stored in the treap), and $Y$ values are called _priorities_. Without priorities, the treap would be a regular binary search tree by $X$, and one set of $X$ values could correspond to a lot of different trees, some of them degenerate (for example, in the form of a linked list), and therefore extremely slow (the main operations would have $O(N)$ complexity).

At the same time, _priorities_ (when they're unique) allow to _uniquely_ specify the tree that will be constructed (of course, it does not depend on the order in which values are added), which can be proven using corresponding theorem. Obviously, if you _choose the priorities randomly, you will get non-degenerate trees on average, which will ensure $O(\log N)$ complexity for the main operations. Hence another name of this data structure - \*\*randomized binary search tree_.

## Operations

A treap provides the following operations:

- _Insert (X,Y)_ in $O(\log N)$.  
  Adds a new node to the tree. With key X and priority Y.
- _Search (X)_ in $O(\log N)$.  
  Looks for a node with the specified key value $X$. The implementation is the same as for an ordinary binary search tree.
- _Erase (X)_ in $O(\log N)$.  
  Looks for a node with the specified key value $X$ and removes it from the tree.
- _Build-sorted ($X_1$, ..., $X_N$, $Y_1$, ..., $Y_N$)_ in $O(N)$.  
  Builds a tree from a list of values. This can be done in linear time assuming that $X_1, ..., X_N$ are sorted ($Y_1, ..., Y_N$ are in any order).
- _Unite ($T_1$, $T_2$)_ in $O(M \log (N/M))$.  
  Merges two trees, assuming that all the elements are different. It is possible to achieve the same complexity if duplicate elements should be removed during merge.

## Implementation Description

In terms of implementation, each node contains $X$, $Y$ and pointers to the left ($L$) and right ($R$) children.

We will implement all the required operations using just two auxiliary operations: Split and Merge.

### Split

<center>
<img src="https://upload.wikimedia.org/wikipedia/commons/6/69/Treap_split.svg" width="450px" style="background-color: white; padding: 10px"/>
</center>

_Split ($T$, $X$)_ separates tree $T$ in 2 subtrees $L$ and $R$ trees (which are the return values of split) so that $L$ contains all elements with key $X_L \le X$, and $R$ contains all elements with key $X_R > X$. This operation has $O (\log N)$ complexity and is implemented using a clean recursion:

1. If the value of the root node (R) is $\le X$, then L would at least consist of R->L and R. We then call split on R->R, and note its split result as L' and R'. Finally, L would also contain L', whereas R = R'.
2. If the value of the root node (R) is $> X$, then R would at least consist of R and R->R. We then call split on R->L, and note its split result as L' and R'. Finally, L=L', whereas R would also contain R'.

Thus, the split algorithm is:

1. decide which subtree the root node would belong to (left or right)
2. recursively call split on one of its children
3. create the final result by reusing the recursive split call.

### Merge

<center>
<img src="https://upload.wikimedia.org/wikipedia/commons/a/a8/Treap_merge.svg" width="500px" style="background-color: white; padding: 10px"/>
</center>

_Merge ($T_1$, $T_2$)_ combines two subtrees $T_1$ and $T_2$ and returns the new tree. This operation also has $O (\log N)$ complexity. It works under the assumption that $T_1$ and $T_2$ are ordered (all keys $X$ in $T_1$ are smaller than keys in $T_2$). Thus, we need to combine these trees without violating the order of priorities $Y$. To do this, we choose as the root the tree which has higher priority $Y$ in the root node, and recursively call Merge for the other tree and the corresponding subtree of the selected root node.

### Insert

<center>
<img src="https://upload.wikimedia.org/wikipedia/commons/3/35/Treap_insert.svg" width="500px" style="background-color: white; padding: 10px"/>
</center>

Now implementation of _Insert ($X$, $Y$)_ becomes obvious. First we descend in the tree (as in a regular binary search tree by X), and stop at the first node in which the priority value is less than $Y$. We have found the place where we will insert the new element. Next, we call _Split (T, X)_ on the subtree starting at the found node, and use returned subtrees $L$ and $R$ as left and right children of the new node.

Alternatively, insert can be done by splitting the initial treap on $X$ and doing $2$ merges with the new node (see the picture).

### Erase

<center>
<img src="https://upload.wikimedia.org/wikipedia/commons/6/62/Treap_erase.svg" width="500px" style="background-color: white; padding: 10px"/>
</center>

Implementation of _Erase ($X$)_ is also clear. First we descend in the tree (as in a regular binary search tree by $X$), looking for the element we want to delete. Once the node is found, we call _Merge_ on its children and put the return value of the operation in the place of the element we're deleting.

Alternatively, we can factor out the subtree holding $X$ with $2$ split operations and merge the remaining treaps (see the picture).

### Search

Same as regular Binary Tree

### Unite

_Unite ($T_1$, $T_2$)_ has theoretical complexity $O (M \log (N / M))$, but in practice it works very well, probably with a very small hidden constant. Let's assume without loss of generality that $T_1 \rightarrow Y > T_2 \rightarrow Y$, i. e. root of $T_1$ will be the root of the result. To get the result, we need to merge trees $T_1 \rightarrow L$, $T_1 \rightarrow R$ and $T_2$ in two trees which could be children of $T_1$ root. To do this, we call Split ($T_2$, $T_1\rightarrow X$), thus splitting $T_2$ in two parts L and R, which we then recursively combine with children of $T_1$: Unite ($T_1 \rightarrow L$, $L$) and Unite ($T_1 \rightarrow R$, $R$), thus getting left and right subtrees of the result.

### Build-Sorted

We can implement _Build-sorted_ operation with $O (N \log N)$ average time complexity using $N$ _Insert_ calls. (But in worst case this can even go as high as to $O(N^2)$ if we give a decreasing sequence of keys, priorities rather than random priorities).

But this can also be done in $O(N)$ using the fact that $X_i$ are sorted, **Bonus Marks** for $O(N)$ implementation.

#### Hint:

For each element the closest elements to the left and to the right which have a higher priority than this element. Among these two elements, the one with the smaller priority must be the parent of the current element.

## Utils

```
Treap::display()
```

This displays the treap on the terminal for your visulalization and debugging.
