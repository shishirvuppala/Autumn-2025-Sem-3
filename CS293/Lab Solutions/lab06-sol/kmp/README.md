# Knuth-Morris-Pratt (KMP) Algorithm Implementation

## Problem Statement

You are required to implement the **Knuth-Morris-Pratt (KMP) algorithm** for string pattern matching. The task involves completing two functions:

1. **`computeLPSArray`** – Preprocesses the pattern to generate the Longest Prefix Suffix (LPS) array.
2. **`KMPSearch`** – Finds all occurrences of the pattern in the text and returns the starting indices in a vector.

---

## Input Format

The program expects **two lines of input**:

1. **First line**: Pattern string to search for.
2. **Second line**: Text string where the pattern is searched.

**Note:** The strings do not contain whitespace or newline characters.

---

## Output Format

* The program returns a vector containing all starting indices of the matching pattern in the text.
* Each occurrence is printed on a **separate line** by the main function.
* Multiple occurrences are possible.

---

## Functions to Implement

### 1. `computeLPSArray`

```cpp
void computeLPSArray(const string &pat, vector<int> &lps);
```

* **Purpose:** Preprocess the pattern and fill the LPS array.
* **Parameters:**

  * `pat` – The pattern string.
  * `lps` – Vector to store the Longest Prefix Suffix values.

---

### 2. `KMPSearch`

```cpp
vector<int> KMPSearch(const string &pat, const string &txt);
```

* **Purpose:** Search for the pattern in the text using the KMP algorithm.
* **Parameters:**

  * `pat` – Pattern string.
  * `txt` – Text string.
* **Returns:** Vector of starting indices of all pattern occurrences in the text.

---

## Compilation & Running Instructions

1. Run the following command to compile and check on testcases:

```bash
make
```

## Example

### Input

```
abc
abcabcabc
```

### Output

```
0
3
6
```

---

## Notes

* The KMP algorithm allows **efficient pattern searching** with time complexity **O(N + M)**, where N is the length of the text and M is the length of the pattern.


