#ifndef HUFFMAN_L_H
#define HUFFMAN_L_H

#include <vector>
#include <string>
#include <list>
#include <algorithm>
#include <numeric>


std::vector<int> find_lengths(const std::vector<long long> &frequencies, int n, int L);
// The function will find the optimal length limited Huffman code lengths using the
// Argument frequencies: A vector of symbol frequencies.
// Argument n: The number of symbols (size of the frequencies vector).
// Argument L: The maximum allowed code word length.
/* return type std::vector<int> where index i holds the optimal length h_i
 * for the symbol that had the i-th frequency in the original
 * input vector.
 */
#endif
