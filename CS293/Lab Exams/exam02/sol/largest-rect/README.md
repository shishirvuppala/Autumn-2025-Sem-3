
Lab Problem: Largest Rectangle in Histogram

---
Problem Description
---

You are given a series of non-negative integers representing the heights of adjacent bars in a histogram. The width of each bar is assumed to be 1. Your task is to find the area of the largest rectangle that can be inscribed within this histogram.

For example, given the heights [2, 1, 5, 6, 2, 3], the largest rectangle has an area of 10. This rectangle is formed using the 3rd and 4th bars, where the height is limited by the shorter bar (height 5) and the width is 2.

---
Input and Output Format
---

Input:
The input will be provided as an argument to the function. It will be a vector of integers, representing the heights of the histogram bars.
Example: h_1 h_2 h_3 ... h_n

Output:
Your function must return a single value which is the area of the largest possible rectangle.

---
Constraints
---

* The number of bars in the histogram (n) will be between 1 and 10^6.
* The height of each bar (heights[i]) will be between 0 and 10^6.
* Time Limit: 1 sec

---
Examples
---

Example 1:
Input:
2 1 5 6 2 3

Output:
10

Explanation: The largest rectangle is formed by bars of height 5 and 6. The limiting height is min(5, 6) = 5, and the width is 2. The area is 5 * 2 = 10.

Example 2:
Input:
2 4

Output:
4

Explanation: The largest rectangle can be the second bar alone (height 4, width 1, area 4) or a rectangle spanning both bars with the height of the shorter bar (height 2, width 2, area 4). The maximum area is 4.

---
Your Task
---

You must complete the implementation of the `largestRectangleArea` function inside the `largest-rect.cpp` file.

- largest-rect.cpp: MODIFY THIS FILE. This is where your solution logic goes.
- main.cpp: DO NOT MODIFY. This is the main driver file.
- largest-rect.h: DO NOT MODIFY. This is the function declaration header.
- common.h: DO NOT MODIFY. This file includes a set of common headers.

---
Compilation and Execution
---

To compile your code, run: make
