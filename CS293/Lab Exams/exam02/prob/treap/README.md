# Treap
You are familiar with Binary Search Trees (BSTs) and Heaps—what if we combined their properties? A **Treap** is a randomized balanced BST that maintains both the BST property (on keys) and the heap property (on priorities). For a detailed explanation, see **`treap.md`**.

---

## Your Task

You must complete the implementation in **`treap.cpp`**.

All function declarations are already provided in **`treap.h`**.
Utility and checking functions are in **`utils.cpp`** (do not modify).

---

## Functions to Implement

### Task (a): Basic Treap Operations (Tests 1–8)

* `void split(Node* root, int val, Node*& left, Node*& right)`
* `void merge(Node*& result, Node* left, Node* right)`
* `void insert(Node*& root, Node* node)`
* `bool erase(Node*& root, int val)`
* `Node* search(Node* root, int val)`

### Task (b): Treap Union (Tests 9–12)

* `Node* unite(Node* t1, Node* t2)`

### Task (c): Build from Sorted Input (Tests 13–16)

* `void build_sorted(vector<Node*> sorted_nodes)`

---

## Directory Structure

```
tests/
  ├─ test1/
  │   ├─ input.txt
  │   ├─ output.txt
  ...
  ├─ test16/
      ├─ input.txt
      ├─ output.txt

common.h         # Allowed includes
utils.cpp        # Utility functions (DO NOT MODIFY)
main.cpp         # Driver code (DO NOT MODIFY)
treap.cpp        # Implementation file (YOU WILL IMPLEMENT HERE)
treap.h          # Treap class + declarations (DO NOT MODIFY)
Treap.md         # Reference material
Makefile         # Build + test automation
```

---

## Building & Running

### 1. Build

```bash
make build
```

### 2. Run all test cases

```bash
make runtests
```

### 3. Run task-specific subsets

```bash
make runtests_a   # Tests 1–8 (basic treap operations)
make runtests_b   # Tests 9–12 (unite)
make runtests_c   # Tests 13–16 (build_sorted)
```

### 4. Manual mode (interactive)

```bash
make manual
```

This lets you interactively run commands on your treap.

---

## Commands Supported in Manual Mode

When you run `make manual`, you can type commands as input.
The `main.cpp` driver supports the following commands:

* **`NEW`**
  Creates a new treap. Example:

  ```
  NEW
  ```

* **`INSERT x y`**
  Inserts key `x` with priority `y`. Example:

  ```
  INSERT 10 50
  INSERT 20 40
  ```

* **`ERASE x`**
  Removes key `x` from the treap. Example:

  ```
  ERASE 10
  ```

* **`SEARCH x`**
  Searches for key `x` in the treap. Example:

  ```
  SEARCH 20
  ```

* **`DISPLAY`**
  Prints the treap in a structured format (already implemented in `utils.cpp`). Example:

  ```
  DISPLAY
  ```

* **`IS_TREAP?`**
  Checks if the current structure satisfies both BST and heap properties:

  ```
  IS_TREAP?
  ```

* **`UNITE`**
  Unites all treaps created so far into one treap:

  ```
  UNITE
  ```

* **`BUILD_SORTED`**
  Builds a treap from sorted nodes. Input format:

  ```
  BUILD_SORTED n
  <n keys (sorted)>
  <n priorities>
  ```

  Example:

  ```
  BUILD_SORTED 3
  10 20 30
  100 90 95
  ```

* **`QUIT`**
  Ends the program:

  ```
  QUIT
  ```

---

## Notes

* Tests **1–8** will check correctness of split/merge/insert/search/erase.
* Tests **9–12** will check `unite`.
* Tests **13–16** will check `build_sorted`.
* Execution time is also logged (stderr).
* Do **not** modify `main.cpp`, `common.h`, `treap.h`, or `utils.cpp`.

---
