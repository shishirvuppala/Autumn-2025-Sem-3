# Skip List

If you’ve ever used binary search trees, you know they give O(log n) search/insertion/deletion in the best case. But if the tree is unbalanced, it can collapse into a linked list → O(n) disaster.
Balanced trees like AVL trees or Red-Black trees solve this, but coding them is… painful.
Enter Skip Lists – a beautifully simple probabilistic data structure invented by William Pugh in 1989. Instead of complex rotations, skip lists rely on coin flips to decide how “tall” a node should be. Think of it as giving some elements an “express elevator” to skip over large chunks of the list.

This problem is about **implementing a Skip List** – a randomized data structure that allows efficient **insert, search, and delete** operations in expected `O(log n)` time.

**Read `skiplist-cmu.pdf` to understand what exactly is a skip-list**

You are only required to complete the **`skip-list.cpp`** file.

---

## Directory Structure

```
tests/
  ├─ test1/
  │   ├─ input.txt
  │   ├─ output.txt
  ├─ test2/
  │   ├─ input.txt
  │   ├─ output.txt
  ...
  ├─ test9/
      ├─ input.txt
      ├─ output.txt
  ├─ test00-1/
      ├─ input.txt
      ├─ output.txt
  ...
  ├─ test00-9/
      ├─ input.txt
      ├─ output.txt

skiplist-cmu.pdf      # Reference material on skip-lists
example-plot.png      # Time vs Number of Levels plot for Test-6
common.h              # ALLOWED IMPORTS (DO NOT MODIFY)
main.cpp              # Driver code (DO NOT MODIFY)
skip-list.h           # Class definition (DO NOT MODIFY)
utils.cpp             # Some utilitiy functions (DO NOT MODIFY) 
skip-list.cpp         # Implementation file (YOU WILL IMPLEMENT HERE)
Makefile              # Build + test automation
```

test00-* are for ploting

---

## Your Task

You must **implement the following functions** in `skip-list.cpp`:

- `bool skipList::insert(int data)`
- `bool skipList::remove(int data)`
- `bool skipList::search(int data)`

Helper function already provided:

- `coin_flip()` → used to decide levels of a node randomly.
- `display()` → used to display the skip-list on terminal for debugging (you can call it directly inside other functions or see use it in Interactive Mode as shown below)

---

## Expected Time Complexities

- **Insertion** → `O(log n)` expected time
- **Search** → `O(log n)` expected time
- **Deletion** → `O(log n)` expected time

Why?
Because at each level, you skip roughly half the elements on average due to randomization.

---

## Building and Running

The project uses a **Makefile** to automate compilation and testing.

### 1. Build the project

```bash
make build
```

This compiles the code and generates the executable `skip-list`.

### 2. Run all test cases

```bash
make runtests
```

- Runs all 10 test cases from the `tests/` folder.
- Prints **PASSED/FAILED** for each.
- You can debug using the shown diffs.

### 3. Run manually (interactive mode)

```bash
make manual
```

This opens an interactive session. You can then type commands such as:

```
20
INSERT 10
DISPLAY
INSERT 20
DISPLAY
SEARCH 15
DISPLAY
REMOVE 10
DISPLAY
QUIT
```
The first line in the input is the maximum levels allowed in the skip list.

Expected sample output:

```
Element 10 inserted successfully.
skip-list:
Level 2: 10	->nullptr
Level 1: 10	->nullptr
Level 0: 10	->nullptr
Number of accesses of Node data: 0
Element 20 inserted successfully.
skip-list:
Level 2: 10	->	->nullptr
Level 1: 10	->	->nullptr
Level 0: 10	->20	->nullptr
Number of accesses of Node data: 1
Element 15 not found.
skip-list:
Level 2: 10	->	->nullptr
Level 1: 10	->	->nullptr
Level 0: 10	->20	->nullptr
Number of accesses of Node data: 4
Element 10 deleted successfully.
skip-list:
Level 0: 20	->nullptr
Number of accesses of Node data: 8
Number of accesses of Node data: 8
MAX LEVEL: 20 Time taken: 0 ms,
```

PLEASE NOTE: We are counting the exact number of data accesses, which may differ from your implementation.
- If your numbers are close to ours on the large tests, there is no need to worry.
- If your numbers are smaller than ours, again, there is no cause for concern.

### 4. Clean build files

```bash
make clean
```

Removes object files, executables, and temporary outputs.

### 5. Plot runtime vs levels (Extra: This is just to play around)

```bash
make plot
```

- Runs `test00-*/input.txt` with different maximum skip list levels.
- Creates a file `plot.png` that shows **execution time vs max level**.
- Here's an example image of time decreasing with number of levels (Plotted for test-6).

  ![Example Plot for test-6](example-plot.png)

---

## Commands Supported

Inside the interactive program (manual mode or testcases):

- `INSERT x` → Insert element `x`.
- `REMOVE x` → Delete element `x` (if exists).
- `SEARCH x` → Check if element `x` exists.
- `DISPLAY` → Show skip list level-wise (not part of testcases, already implemented).
- `QUIT` → Exit program.

---

## Tips

1. **Insertion Logic**

   - Use `coin_flip()` to decide the level of the new node.
   - Maintain an `update[]` array to store predecessors at each level.
   - Adjust pointers for levels `0 → newLevel`.

2. **Deletion Logic**

   - Similar to insertion: first locate predecessors using traversal.
   - Remove references from all levels where node exists.
   - Update current maximum level if top levels become empty.

3. **Search Logic**

   - Traverse from top level down.
   - If a candidate node matches the key → return true.
   - Otherwise return false.

---

## Deliverables

- Your submission must only modify **`skip-list.cpp`**.
- All test cases in `tests/` should pass.
- Time complexity must remain `O(log n)` (expected).

---
