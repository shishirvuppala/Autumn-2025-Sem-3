# Length Limited Huffman Coding

In this lab exam, you are required to find the length-limited Huffman code lengths.

Given a set of n symbols, each with an associated frequency, and an integer L, the goal is to determine optimal prefix-free binary code lengths for these symbols. An optimal code length minimizes the total weighted cost, subject to the constraint that no code word for any symbol exceeds the binary length L. This problem generalizes standard Huffman coding when the length limit L is very large.

## File Structure

* huffman-l.h: The header file. It defines the function signature for the 'find_lengths` algorithm.

* huffman-l.cpp: You have to implement here in function 
```
    std::vector<int> find_lengths(const std::vector<long long> &frequencies, int n, int L);
```

* main.cpp: The driver file. It handles user input (reading n, L, and the frequencies) and user output (printing the final result).


## Input/Ouput

Input file:

- The first line contains two positive integers: the number of symbols (n) and 
  the maximum length constraint (L).
- The second line contains n frequencies for n symbols.

Return value of your function:
- If a limited Huffman code is feasible, return a vector of code lengths for each symbol.
- If not feasible, return an invalid sequence of code lengths.
  For example, [-1,...,-1] with n entries.

Output file:
- Sum of `frequency[0] * length[0] + ... + frequency[n-1] * length[n-1]`


## Example

Input example:
```
6 3
2 3 5 8 13 21
```

Output
```
122
```

Explanation:

Optimal solution will assign the following lengths

```
Symbol 0 (f=2): Length = 3
Symbol 1 (f=3): Length = 3
Symbol 2 (f=5): Length = 3
Symbol 3 (f=8): Length = 3
Symbol 4 (f=13): Length = 2
Symbol 5 (f=21): Length = 2
```

weighted sum is '2*3+3*3+ 5*3+ 8*3 + 13*2 + 21*2 = 122'

Note: Symbols are not provided in the input but assume each frequency corresponds to a unique symbol.

For invalid cases where a uniquely decodable prefix code cannot be assigned (checked in main), the output will be “invalid” based on the Kraft sum:
Kraft sum = Σ 2^(-hᵢ) ≤ 1 for valid prefix codes.

If your code produces, better valid encoding than ours. You will receive full marks.

## Ideal Time complexity : 'O(n*L + nlogn)'

## Test case validation

To run the testcases, simply run: make
