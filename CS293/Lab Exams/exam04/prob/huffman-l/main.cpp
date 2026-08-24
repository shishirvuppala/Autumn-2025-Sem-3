#include "huffman-l.h"
#include <iostream>
#include <iomanip>

int main(int argc, char** argv) {
    if (argc > 1) {
        if (freopen(argv[1], "r", stdin) == nullptr) // cin redirects to file argv[1]
        {
            std::cerr << "Error: Could not open input file " << argv[1] << std::endl;
            return 1;
        }
    }

    int n, L;
    std::cin >> n;
    std::cin >> L;

    std::vector<long long> frequencies(n);
    for (int i = 0; i < n; ++i)
    {
        std::cin >> frequencies[i];
        if(frequencies[i] <= 0 ) {
          std::cout << "Bad Input!" << std::endl;
          return 0;
        }
    }

    // calling the function here
    std::vector<int> lengths = find_lengths(frequencies, n, L);

    double kraft_sum = 0;

    for (int i = 0; i < n; ++i)
    {
      if (lengths[i] < 0) {
        std::cout << "invalid" << std::endl;
        return 0;
      }
      kraft_sum += 1.0 / (1 << lengths[i]); // 2^(-h_i)
    }
    if (kraft_sum > 1.0000)
    {
        std::cout << "invalid" << std::endl;
        return 0;
    }

    long long weighted_sum = 0;
    for (int i = 0; i < n; ++i)
    {
      weighted_sum += lengths[i]*frequencies[i];
    }
    std::cout << weighted_sum << std::endl;

    // std::cout << std::fixed << std::setprecision(4);
    // for (int i = 0; i < n; ++i)
    // {
    //     std::cout << lengths[i] << std::endl;
    // }
    return 0;
}
